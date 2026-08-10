#include "button.h"
#include "../Util/glUtil.h"
#include "../Util/fileManager.h"
#include "../Graphics/shaderDB.h"	



	
button::button(float left, float top, float width, float height, float depth, std::string text)
:baseComponent(left, top, width, height, depth)
{		
	mDownTextureName = "";
	
	mText = text;

	mComponentType = Button;

	mDownUvSettled = false;

}

void button::createGPUdatas(bool wrap, bool pointsampling )
{
		
	baseComponent::createGPUdatas();	 
			
	if(mDownTextureName.compare("") != 0)
	{
		mDownTextureID = fileManager::loadTexture(mDownTextureName.c_str())->getTextureID();;
	}	
			
}

void button::setDownUV(float u1, float v1,float u2, float v2)
{
	mDownUv.x = u1;
	mDownUv.y = v1;
	mDownUv.z = u2;
	mDownUv.w = v2;

	mDownUvSettled = true;
}


void button::render(camera* cam, texture* extTexture)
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
			

	if (mStateChanged)
	{
		if (mDown)
		{
			if (mDownUvSettled)
			{
				updateUV(mDownUv.x, mDownUv.y, mDownUv.z, mDownUv.w);
			}
		}
		else
		{
			if (mDefaultUvSettled)
			{
				updateUV(mDefaultUv.x, mDefaultUv.y, mDefaultUv.z, mDefaultUv.w);
			}
		}

	}
		
	if(!mEnabled)
		glBindTexture(GL_TEXTURE_2D, mDisabledTextureID); 
	else if (mDown || mDownOverrided)
		glBindTexture(GL_TEXTURE_2D, mDownTextureID);
	else
		glBindTexture(GL_TEXTURE_2D,  getTexture(0)->getTextureID());

	if (mEnabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, 1.0f);

		
		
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
	
	if (mEnabledOnPause)
		glUniform1f(mProgramObject->mScreenFactorUniform, shaderDB::getScreenFactor());

}

void button::setDownTextureName(std::string name)
{
	mDownTextureName = name;
}
	
std::string button::getDownTextureName()
{
	return mDownTextureName;
}
