#include "shadowMap.h"
#include "renderer.h"
#include "../Util/fileManager.h"
#include "shaderDB.h"
#ifdef IS_OSX
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif
#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
shadowMap::shadowMap(scene* scn)
{
	mShadowDistance = 30.0f;
	mShadowMapSize = 1024;
	mScene = scn;

	float pixelsize = (1.0f / 1024.0f);

	mLineImages[0] = new drawableSurface(0.0f, 0.0f, 1.0f, pixelsize, 0.1f);
	mLineImages[1] = new drawableSurface(0.0f, 0.0f, pixelsize, 1.0f, 0.1f);
	mLineImages[2] = new drawableSurface(0.0f, 1.0f - pixelsize, 1.0f, pixelsize, 0.1f);
	mLineImages[3] = new drawableSurface(1.0f - pixelsize, 0.0, pixelsize, 1.0, 0.1f);

	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->setTextureName(0,"assets/textures/white.jpg");
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::createGPUdatas()
{


	//Create the shadow map texture
	glGenTextures(1, &mShadowMapTextureID);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, mShadowMapTextureID);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, mShadowMapSize, mShadowMapSize, 0, GL_RGBA, GL_UNSIGNED_BYTE, NULL);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

	glGenFramebuffers(1, &mFBO);
	glGenRenderbuffers(1, &theNameRenderBuffer);

	glBindRenderbuffer(GL_RENDERBUFFER, theNameRenderBuffer);
	glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, mShadowMapSize, mShadowMapSize);

	glBindFramebuffer(GL_FRAMEBUFFER, mFBO);
	glBindTexture(GL_TEXTURE_2D, mShadowMapTextureID);
	glFramebufferRenderbuffer(GL_FRAMEBUFFER,
	                          GL_DEPTH_ATTACHMENT,
	                          GL_RENDERBUFFER,
	                          theNameRenderBuffer);
	glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, mShadowMapTextureID, 0);


	if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
	{
		LOGE("Error: FrameBufferObject is not complete!");
	}



	mProgram = shaderDB::createProgram(shaders::mVertexShaderCastShadow, shaders::mFragmentShaderCastShadow, 1, false)->mProgramId;

	mProgramObject = shaderDB::getProgramById(mProgram);

	muMVPMatrixHandle = glGetUniformLocation(mProgram, "uMVPMatrix");
	glUtil::checkGlError("glGetUniformLocation uMVPMatrix");

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
    
	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->createGPUdatas();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::endRender()
{
	for (int i = 0; i < 4; i++)
	{
		mLineImages[i]->render(renderer::getInstance()->mScene->getCamera());
	}

	glBindFramebuffer(GL_FRAMEBUFFER, mDefaultFBO);
   
	glBindTexture(GL_TEXTURE_2D, mShadowMapTextureID);

	//glGenerateMipmap(GL_TEXTURE_2D);

	//glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, shadowMapSize, shadowMapSize);

	glBindTexture(GL_TEXTURE_2D, 0);

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::calculateFrustum()
{


	float mRatio = mScene->getCamera()->mAspect;
	float mAngle = mScene->getCamera()->mFov;
 	float mNearD = 1.0;
 	float mFarD = mShadowDistance;


 	float a = mAngle * 0.5f;
 	a = mathUtil::degreesToRadians(a);
 	float mTang = tan(a) ;
 	float nh = mNearD * mTang;
 	float nw = nh * mRatio;
 	float fh = mFarD  * mTang;
 	float fw = fh * mRatio;


	vec3 nc, fc, X, Y, Z;

	// compute the Z axis of camera
	// this axis points in the opposite direction from
	// the looking direction
	Z = mScene->getCamera()->mPosition - mScene->getCamera()->mLook;
	Z.normalize();

	// X axis of camera with given "up" vector and Z axis
	X = mScene->getCamera()->mUp ^ Z;
	X.normalize();

	// the real "up" vector is the cross product of Z and X
	Y = Z ^ X;


	// compute the centers of the near and far planes
	nc = mScene->getCamera()->mPosition - Z * mNearD;

	fc = mScene->getCamera()->mPosition - Z * mFarD;


	vec3 ntl = nc + Y * nh - X * nw;
	vec3 ntr = nc + Y * nh + X * nw;
	vec3 nbl = nc - Y * nh - X * nw;
	vec3 nbr = nc - Y * nh + X * nw;

	vec3 ftl = fc + Y * fh - X * fw;
	vec3 ftr = fc + Y * fh + X * fw;
	vec3 fbl = fc - Y * fh - X * fw;
	vec3 fbr = fc - Y * fh + X * fw;

	vec3 mCenter = ntl;
	mCenter = mCenter + ntr;
	mCenter = mCenter + nbl;
	mCenter = mCenter + nbr;
	mCenter = mCenter + ftl;
	mCenter = mCenter + ftr;
	mCenter = mCenter + fbl;
	mCenter = mCenter + fbr;

	mCenter = mCenter / 8.0;

	float mLightDistance = 500.0f;
	float zFar = mLightDistance * 2.0f;


	vec3 mLightCameraTarget = mCenter + mScene->mLightDirection * (mLightDistance);
	vec3 mLightCameraSource = mCenter - mScene->mLightDirection * (mLightDistance);
	mLightNear = 0.1;//zNear;
	mLightFar  = zFar;

	mLightView.lookAt(mLightCameraSource, mLightCameraTarget, vec3(0,1,0));

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void shadowMap::startRender()
{
	calculateFrustum();
	
	mLightProj.makeOrtho(20.0f, 20.0f, mLightNear, mLightFar);
	
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &mDefaultFBO);

	glBindFramebuffer(GL_FRAMEBUFFER, mFBO);

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	//First pass - from light's point of view
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);//

	glViewport(0, 0, mShadowMapSize, mShadowMapSize);

}









