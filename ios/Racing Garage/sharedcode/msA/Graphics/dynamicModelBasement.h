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





class dynamicModelBasement : public surface
{
	

public :


	
	dynamicModelBasement();
	
	virtual ~dynamicModelBasement();

	virtual void createGPUdatas(bool wrap = false);
	
	virtual void render(camera* cam);
	
	void setPoint(int index, vec3 point);

	void setBlendType(BlendType bt);

	void setFragmentShaderSource(const char *source);

	void setEffectColor(vec4 col);

	bool			mDisableDepth;
	bool			mVisible;
	

protected:

	float mPoints[16];


	GLuint muPointsHandle;
	GLuint uColor;

	vec4 mColor;

	BlendType mBlendType;

	std::string mFragmentEffect;


};
