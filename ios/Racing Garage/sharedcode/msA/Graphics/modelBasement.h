#pragma once

#include "../util/definitions.h"

#ifdef IS_OSX
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif

 
#include "../graphics/surface.h"
#include "../graphics/camera.h"
#include "../Graphics/ext/BitmapFontClass.h"
#include "../Graphics/billboard.h"
#include "../graphics/uniform.h"






class modelBasement : public surface
{
	

public :


	
	modelBasement(float width, float height, bool inverseV = false);
	
	virtual ~modelBasement();

	virtual void createGPUdatas(bool wrap = false);
	
	virtual void render(camera* cam, float tecnique);
	
	void setTransform(matrix trans);

	void addTexture(std::string fname);

	void setActiveTextureIndex(int index);

	void setEffectType(int val);

	bool			mDisableDepth;
	bool			mVisible;
	
	float			mWidth;
	float			mHeight;
	

	int mActiveTextureIndex;

	int mEffectType;

	std::vector<std::string> mTextureNameList;

	std::vector<GLuint> mTextureIDList;


protected:
	matrix mTransform;

	uniform* uTecnique;

};
