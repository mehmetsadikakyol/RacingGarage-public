#include "tapButton.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "../Graphics/shaderDB.h"	



	
tapButton::tapButton(float left, float top, float width, float height, float depth, std::string text)
:baseComponent(left, top, width, height, depth)
{		
	mDownTextureName = "";
	
	mText = text;

	mComponentType = TapButton;

	mTapped = false;

}

void tapButton::createGPUdatas(bool wrap, bool pointsampling)
{
		
	baseComponent::createGPUdatas();	 
			
	if(mDownTextureName.compare("") != 0)
	{
		mDownTextureID = fileManager::loadTexture(mDownTextureName.c_str())->getTextureID();
	}	
			
}


void tapButton::render(camera* cam, texture* extTexture)
{

	if(mProgramObject == NULL)
	{
		LOGE("not valid program");
		return;
	}
	if(!mEnabled && mDisabledTextureName.compare("") == 0)
	{
		return;
	}

	glUseProgram(mProgram);     
	glUtil::checkGlError("glUseProgram"); 
		
	glActiveTexture(GL_TEXTURE0); 
		
	if(mDisableDepth)
		glDisable( GL_DEPTH_TEST );
			
		
	if(!mEnabled)
		glBindTexture(GL_TEXTURE_2D, mDisabledTextureID); 
	else if (mDown || mDownOverrided || mTapped)
		glBindTexture(GL_TEXTURE_2D, mDownTextureID);
	else
		glBindTexture(GL_TEXTURE_2D,  getTexture(0)->getTextureID());
		
		
	glVertexAttribPointer(mProgramObject->maPositionHandle, 3, GL_FLOAT, GL_FALSE, 20, mVertices);
   	glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maPositionHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
    
		 
	glVertexAttribPointer(mProgramObject->maTextureHandle, 2, GL_FLOAT, GL_FALSE, 20, &(mVertices[3]));
   	glUtil::checkGlError("glVertexAttribPointer");
    glEnableVertexAttribArray(mProgramObject->maTextureHandle);
    glUtil::checkGlError("glEnableVertexAttribArray");
	
			
	glDrawArrays(GL_TRIANGLES, 0, 6);   
	glUtil::checkGlError("glDrawArrays");
		
	glEnable(GL_DEPTH_TEST);
	
}

void tapButton::setDownTextureName(std::string name)
{
	mDownTextureName = name;
}
	
std::string tapButton::getDownTextureName()
{
	return mDownTextureName;
}
