#pragma once

#include <fstream>
#include <string>
#include <vector>

#include "../../util/definitions.h"
#include "../../util/BitmapInterface.h"


#ifdef IS_OSX
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif


#include "../program.h"







#define BFG_RS_NONE  0x0      // Blend flags
#define BFG_RS_ALPHA 0x1
#define BFG_RS_RGB   0x2
#define BFG_RS_RGBA  0x4

#define BFG_MAXSTRING 255     // Maximum string length

#define WIDTH_DATA_OFFSET  20 // Offset to width data with BFF file
#define MAP_DATA_OFFSET   276 // Offset to texture image data with BFF file

// This definition is missing from some GL libs
#ifndef GL_CLAMP_TO_EDGE 
#define GL_CLAMP_TO_EDGE 0x812F 
#endif

typedef struct
 {
  unsigned char ID1,ID2;
  unsigned char BPP;
  int ImageWidth,ImageHeight,CellWidth,CellHeight;
  unsigned char StartPoint;
 }FontFileHeader;

class CBitmapFont
 {
  public:
   CBitmapFont();
   ~CBitmapFont();
   bool Load(const char *fname, bool deleteImageBuffer = true);

   void SetCursor(int x, int y);
   void SetScreen(int x, int y); 
   void SetColor(float Red, float Green, float Blue);
   void ReverseYAxis(bool State);
               
   void Bind();                  
             
   void Print(std::string Text, int x, int y, float red, float green, float blue, float alpha, bool singlesource = true, float cullMinX = 0.0, float cullMaxX = 0.0, bool cull = false, bool enabledOnPause = false);

   void PrintToBitmapInterface(std::string Text, int x, int y, float red, float green, float blue, float alpha, bitmapInterface* bm);

   void Print(std::vector<std::string> Texts, int x, int y, float red, float green, float blue, float alpha);

   void getTextSize(std::string Text, float* w, float* h);
   
   void getTextSize(std::vector<std::string> Texts, float* w, float* h);

   float mScale;

	GLint uColor;
	GLint uReserved1;

 
	
  private:
   int CellX,CellY,YOffset,RowPitch;
   char Base;
   char Width[256];   
  
   int CurX,CurY;
   int ScreenX,ScreenY;
   float RowFactor,ColFactor;
   int RenderStyle;
   float Rd,Gr,Bl;
   bool InvertYAxis;
   int ImgX,ImgY;


   GLfloat* mVertices;

   GLuint TexID;
	
   GLuint mProgram;  

   program* mProgramObject;

   unsigned char *img;

   int getPixelColor(int x, int y);

   char bpp;
 };

