#pragma once

#include "mesh.h"
#include <string>




class skybox 
{
	
public:

	skybox();
	
	void createGPUdatas();
	
	void render(camera* cam);

	program* mProgramObject;


	GLuint mTextureID;

	GLuint mProgram;

	GLuint mInteriorTextureID;

	GLuint mOuterTextureID;

	GLint mTextureLocation;
	
	GLuint muMVPMatrixHandle;

	GLint mLightColorUniform;

};

