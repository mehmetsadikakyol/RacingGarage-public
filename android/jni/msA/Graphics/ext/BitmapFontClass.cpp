#include "BitmapFontClass.h"



#include "../../Util/fileManager.h"
#include "../../Util/glUtil.h"
#include "../shaderDB.h"


using namespace std;

CBitmapFont::CBitmapFont()
 {
  CurX=CurY=0;
  Rd=Gr=Bl=1.0f;
  InvertYAxis=false;
   mVertices = new GLfloat[30];
   
   img = NULL;

   mScale = 1.0f;
 }

CBitmapFont::~CBitmapFont()
{

}

bool CBitmapFont::Load(const char *fname, bool deleteImageBuffer)
{
  unsigned char *dat;
 
  int fileSize;
  
  


	if(!fileManager::fileExists(fname))
	{
		//LOGE("There is no font with name: %s", fname );
		return false;
	}
	 	
	dat = fileManager::GetFileBuffer( fname, &fileSize);	
	if(dat == NULL)
	{
		//LOGE("Cant open font with name: %s", fname );
		return false;
	}	

   // Check ID is 'BFF2'
   if((unsigned char)dat[0]!=0xBF || (unsigned char)dat[1]!=0xF2)
    {
     free(dat);
     return false;
    }

  // Grab the rest of the header
  memcpy(&ImgX,&dat[2],sizeof(int));
  memcpy(&ImgY,&dat[6],sizeof(int));
  memcpy(&CellX,&dat[10],sizeof(int));
  memcpy(&CellY,&dat[14],sizeof(int));
  bpp=dat[18];
  Base=dat[19];
  

 

   // Check filesize
   if(fileSize!=((MAP_DATA_OFFSET)+((ImgX*ImgY)*(bpp/8))))
	   return false;

  // Calculate font params
  RowPitch=ImgX/CellX;
  ColFactor=(float)CellX/(float)ImgX;
  RowFactor=(float)CellY/(float)ImgY;
  YOffset=CellY;

  // Determine blending options based on BPP
   switch(bpp)
    {
     case 8: // Greyscale
      RenderStyle=BFG_RS_ALPHA;
      break;

     case 24: // RGB
      RenderStyle=BFG_RS_RGB;
      break;

     case 32: // RGBA
      RenderStyle=BFG_RS_RGBA;
      break;

     default: // Unsupported BPP
      free(dat);
      return false;
      break;
    }

  
  // Allocate space for image
  img = (unsigned char*) malloc((ImgX*ImgY)*(bpp/8));

   if(!img)
    {
     free(dat);
     return false;
    }

  // Grab char widths
  memcpy(Width,&dat[WIDTH_DATA_OFFSET],256);

  // Grab image data
  memcpy(img,&dat[MAP_DATA_OFFSET],(ImgX*ImgY)*(bpp/8));
  

  // Create Texture
  glGenTextures(1,&TexID);
  glBindTexture(GL_TEXTURE_2D,TexID);
  // Fonts should be rendered at native resolution so no need for texture filtering
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST); 
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
  // Stop chararcters from bleeding over edges
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_CLAMP_TO_EDGE);
  glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_CLAMP_TO_EDGE);

 
  // Tex creation params are dependent on BPP
   switch(RenderStyle)
    {
     case BFG_RS_ALPHA:
      glTexImage2D(GL_TEXTURE_2D,0,GL_LUMINANCE,ImgX,ImgY,0,GL_LUMINANCE,GL_UNSIGNED_BYTE,img);
      break;

     case BFG_RS_RGB:
      glTexImage2D(GL_TEXTURE_2D,0,GL_RGB,ImgX,ImgY,0,GL_RGB,GL_UNSIGNED_BYTE,img);
      break;

     case BFG_RS_RGBA:
      glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,ImgX,ImgY,0,GL_RGBA,GL_UNSIGNED_BYTE,img);
      break;
    }

   
	mProgram = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderColoredFont, 2)->mProgramId;

	if (mProgram == 0) 
	{    
		//LOGE("cant load shader:\n");
		return false;   
	}   

	mProgramObject = shaderDB::getProgramById(mProgram);

	uColor  = glGetUniformLocation(mProgram, "uColor");
	uReserved1 = glGetUniformLocation(mProgram, "reserved1");

 
 
  // Clean up
 if (deleteImageBuffer)
 {
  free(img);
 }

 fileManager::deleteFileBuffer();

  return true;
  
  
 }

// Set the position for text output, this will be updated as text is printed
void CBitmapFont::SetCursor(int x, int y)
 { 
  CurX=x;
  CurY=y;
 }
 
 void CBitmapFont::SetScreen(int x, int y)
 {
 	ScreenX = x;
 	ScreenY = y;
 }

// The texture ID is a private member, so this function performs the texture bind
void CBitmapFont::Bind()
{
  glBindTexture(GL_TEXTURE_2D,TexID);
}




// Set the font color NOTE this only sets the polygon color, the texture colors are fixed
void CBitmapFont::SetColor(float Red, float Green, float Blue)
 {
  Rd=Red;
  Gr=Green;
  Bl=Blue;
 }

//
void CBitmapFont::ReverseYAxis(bool State)
{
   if(State)
    YOffset=-CellY;
   else
    YOffset=CellY;

  InvertYAxis=State;
}

void CBitmapFont::Print(std::vector<std::string> Texts, int x, int y, float red, float green, float blue, float alpha)
{
	for (int i = 0; i < Texts.size(); i++)
	{
		Print(Texts[i], x, y, red, green, blue, alpha);
		y += (float)CellY * mScale;
	}
}

// Prints text at a specifed position, again cursor is updated
void CBitmapFont::Print(std::string Text, int x, int y, float red, float green, float blue, float alpha, bool singlesource, float cullMinX, float cullMaxX, bool cull, bool enabledOnPause)
 {

  int sLen,Loop;
  int Row,Col;
  float U,V,U1,V1;

  CurX=x;
  CurY=y;
    
  sLen=(int)strnlen(Text.c_str(),BFG_MAXSTRING);

 
  glUseProgram(mProgram);     
  glUtil::checkGlError("glUseProgram"); 

  if (enabledOnPause)
	glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);

  	if (singlesource)
		glUniform1f(uReserved1, 1.0f);
	else
		glUniform1f(uReserved1, 0.0f);

  glUniform4f(uColor, red, green, blue, alpha);

  glDisable( GL_DEPTH_TEST );

  glActiveTexture(GL_TEXTURE0); 
  glBindTexture(GL_TEXTURE_2D, TexID); 

  glEnable(GL_BLEND);  
  glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

   for(Loop=0;Loop!=sLen;++Loop)
    {
	int glyph = Text.c_str()[Loop];


	if (glyph < 0)
		glyph += 256;

	 Row=(glyph-Base)/RowPitch;
     Col=(glyph-Base)-Row*RowPitch;

     U=Col*ColFactor;
     V=Row*RowFactor;
     U1=U+ColFactor;
     V1=V+RowFactor;

 
	 ////////////////////////////////////////////////////////////////////////////////////
	 float left = (float)CurX / (float)ScreenX;
	 float top = (float)CurY / (float)ScreenY;
	 float mWidth = (float)CellX * mScale / (float)ScreenX;
	 float mHeight = (float)CellY * mScale / (float)ScreenY;
	 float depth = 1.0f;
	 mVertices[0] =  left + mWidth;
	 mVertices[1] =  top;
	 mVertices[2] =  depth;
	 mVertices[3] =  U1;
	 mVertices[4] =  V;

	 mVertices[5] =  left;
	 mVertices[6] =  top;
	 mVertices[7] =  depth;
	 mVertices[8] =  U;
	 mVertices[9] =  V;

	 mVertices[10] =  left;
	 mVertices[11] =  top + mHeight;
	 mVertices[12] =  depth;
	 mVertices[13] =  U;
	 mVertices[14] =  V1;

	 mVertices[15] =  left;
	 mVertices[16] =  top + mHeight;
	 mVertices[17] =  depth;
	 mVertices[18] =  U;
	 mVertices[19] =  V1;

	 mVertices[20] =  left + mWidth;
	 mVertices[21] =  top + mHeight;
	 mVertices[22] =  depth;
	 mVertices[23] =  U1;
	 mVertices[24] =  V1;

	 mVertices[25] =  left + mWidth;
	 mVertices[26] =  top;
	 mVertices[27] =  depth;
	 mVertices[28] =  U1;
	 mVertices[29] =  V;


	 glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, &(mVertices[0]));
	 glUtil::checkGlError("glVertexAttribPointer");
	 glEnableVertexAttribArray(mProgramObject->maPositionHandle);
	 glUtil::checkGlError("glEnableVertexAttribArray");


	 glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));
	 glUtil::checkGlError("glVertexAttribPointer");
	 glEnableVertexAttribArray(mProgramObject->maTextureHandle);
	 glUtil::checkGlError("glEnableVertexAttribArray");


	 glDrawArrays(GL_TRIANGLES, 0, 6);   
	 glUtil::checkGlError("glDrawArrays");

	 

     CurX += (float)Width[glyph] * mScale;
    }

   glEnable(GL_DEPTH_TEST);

   if (enabledOnPause)
	   glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());

   //glDisable( GL_BLEND );

 
 }

void CBitmapFont::getTextSize(std::vector<std::string> Texts, float* w, float* h)
{
	int Size = 0;
	float lw, lh;
	for (int i = 0; i < Texts.size(); i++)
	{
		getTextSize(Texts[i], &lw, &lh);

		if (lw > Size)
		{
			Size = lw;
		}

	}

	(*w) = Size;
	(*h) = CellY * mScale * Texts.size();
}


// Returns the width in pixels of the specified text
void CBitmapFont::getTextSize(std::string Text, float* w, float* h)
 {
  int Loop,sLen,Size;

  // How many chars in string?
  sLen=(int)strnlen(Text.c_str(),BFG_MAXSTRING);

  // Add up all width values
   for(Loop=0,Size=0;Loop!=sLen;++Loop)
    {
	int glyph = Text.c_str()[Loop];

	if (glyph < 0)
		glyph += 256;

     Size += (float)Width[glyph] * mScale;
    }

  (*w) = Size;
  (*h) = CellY;
 }


int CBitmapFont::getPixelColor(int x, int y)
{
	if (img != NULL)
	{
		return img[(y * ImgX + x) * 4 + 0];
	}
	return 0;
 
}

// Prints text at a specifed position, again cursor is updated
void CBitmapFont::PrintToBitmapInterface(std::string Text, int x, int y, float red, float green, float blue, float alpha, bitmapInterface* bm)
{
	//TODO if scalable
	int sLen,Loop;
	int Row,Col;
	int U,V,U1,V1;

	CurX=x;
	CurY=y;
    
	sLen=(int)strnlen(Text.c_str(),BFG_MAXSTRING);

    for(Loop=0;Loop!=sLen;++Loop)
    {
		int glyph = Text.c_str()[Loop];

		if (glyph < 0)
			glyph += 256;
	
		Row=(glyph-Base)/RowPitch;
		Col=(glyph-Base)-Row*RowPitch;

		U=Col*ColFactor * (float)ImgX;
		V=Row*RowFactor * (float)ImgY;
		U1=U+ColFactor * (float)ImgX;
		V1=V+RowFactor * (float)ImgY;

		for (int xp = U; xp < U1; xp++)
		{
			for (int yp = V; yp < V1; yp++)
			{
				int pixColor = getPixelColor(xp, yp);
				if (pixColor > 0)
				{
					bm->setPixelColor(CurX + (xp - U), CurY + (yp - V), red, green, blue, alpha);
				}
				else
				{
					pixColor = pixColor;
				}
			}
		}

		CurX+=Width[glyph];
	}
}
