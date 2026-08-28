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


#ifdef IS_PC
#define GL_GLEXT_PROTOTYPES 1
#include <windows.h>

#include <gl/glew.h>
#include <gl/gl.h>
#include <gl/GLU.h>

#endif

#include <vector>
#include "program.h"
#include "../Util/glUtil.h"




namespace shaders
{


	// General vertex shaders
	// OK
	static const char mVertexShader[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"   
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 


	static const char mVertexShaderNoLight[] =
		"uniform mat4 uMVPMatrix;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";

	static const char mVertexShaderLightMapCoords[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec4 uLightMapCoords;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n"
		"varying float vAmbient;\n"
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0));\n"
		"  vAmbient = uAmbient;\n"
		"  vLightMapCoord.x = (aPosition.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (aPosition.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 





	static const char mVertexShaderDynamicVertex[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform vec4 uPoints[4];\n"
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * uPoints[int(aPosition.x)];\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";


	static const char mVertexShaderBillboard[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uIVRMatrix;\n"
		"uniform vec3 uPos;\n"
		"uniform vec2 uScale;\n"
		"uniform float uRot;\n"
		"attribute vec4 aPosition;\n"
		//"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  vec4 pos = vec4(uPos.xyz, 1.0);\n"
		"  vec4 spos = aPosition;\n"
		"  spos.xy *= uScale.xy;\n"
		"  vec4 rpos = spos;\n"
		"  rpos.x = cos(uRot) * spos.x + sin(uRot) * spos.y;\n"
		"  rpos.y = cos(uRot) * spos.y - sin(uRot) * spos.x;\n"
		"  pos += uIVRMatrix * rpos;\n"
		"  gl_Position = uMVPMatrix * vec4(pos.xyz, 1.0);\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";

	static const char mVertexShaderReceiveShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"uniform mat4 uLVPMatrix;\n"
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"varying vec4 vShadowTexCoord;\n"
        "varying float vAmbient;\n"
		"void main() {\n"
		"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
		"	0.0, 0.5, 0.0, 0.0,\n"
		"	0.0, 0.0, 1.0, 0.0,\n"
		"	0.5, 0.5, 0.0, 1.0);\n"
		"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
		"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
        "  vAmbient = uAmbient;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n";

	static const char mVertexShaderCastShadow[] =
		"uniform mat4 uMVPMatrix;\n"
		"attribute vec4 aPosition;\n"
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"
		"}\n";
		
	static const char mVertexShaderSkyBox[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"attribute vec4 aPosition;\n"   
		"varying vec3 vTextureCoord;\n"   
		"void main() {\n"
		"  vec4 pos = uMVPMatrix * aPosition;\n"
		"  vTextureCoord = aPosition.xyz;\n"
		"  gl_Position = pos;\n"
		"}\n"; 

	static const char mVertexShaderMetalic[] =
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec4 uLightMapCoords;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform vec3 uEyePos;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   		
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vTextureCoordCube;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n" 
		"varying float vAmbient;\n" 
		"varying vec4 vCoord;\n"
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0));\n"
		"  vAmbient = uAmbient;\n"
		"  vCoord = aPosition;\n"		
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vec3 u = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
		"  vec3 n = normalize( vec3(normal.x, normal.y, normal.z) );\n"
	    "  vec3 r = reflect( u, n );\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoordCube = r;\n"
		"  vLightMapCoord.x = (pos.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (pos.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 



	// OK
	static const char mVertexShaderSurface[] =       
		"attribute vec4 aPosition;\n" 
		"attribute vec2 aTextureCoord;\n" 
		"varying vec2 vTextureCoord;\n"   
		"void main() {\n"     
		"  gl_Position =  aPosition;\n"  
		"  gl_Position.x =  (gl_Position.x - 0.5) * 2.0;\n" 
		"  gl_Position.y =  (gl_Position.y - 0.5) * -2.0;\n" 
		"  vTextureCoord = aTextureCoord;\n"  
		"}\n"; 


	static const char mVertexShaderSkinned[] =
		"precision mediump float;\n"   
		"uniform mat4 uMVPMatrix;\n" 		
		"uniform mat3 uQuats[38];\n" //38 sigdi
		"uniform vec3 uPoses[38];\n"
		"uniform mat4 uMMatrix;\n" 
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"    
		"attribute vec3 aNormal;\n" 
		"attribute vec2 aTextureCoord;\n"  
		"attribute vec4 aBoneIndices;\n"    
		"attribute vec4 aBoneWeights;\n"    
		"varying vec2 vTextureCoord;\n"     
		"varying float vDiffuse;\n"
		"void main() {\n"     
		" mat3 tt = ( (aBoneWeights.x * uQuats[int(aBoneIndices.x + 0.5)]) + \n" 
		"  (aBoneWeights.y * uQuats[int(aBoneIndices.y + 0.5)]) + \n"  
		"  (aBoneWeights.z * uQuats[int(aBoneIndices.z + 0.5)]) +  \n"  
		"  (aBoneWeights.w * uQuats[int(aBoneIndices.w + 0.5)]) );\n" 		
		" vec3 tt2 = ( (aBoneWeights.x * uPoses[int(aBoneIndices.x + 0.5)]) + \n" 
		"  (aBoneWeights.y * uPoses[int(aBoneIndices.y + 0.5)]) + \n"  
		"  (aBoneWeights.z * uPoses[int(aBoneIndices.z + 0.5)]) +  \n"  
		"  (aBoneWeights.w * uPoses[int(aBoneIndices.w + 0.5)]) );\n" 		
		"  vec4 pos = aPosition;\n"			
		"  pos.xyz = tt * pos.xyz + tt2;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n" 
		"  normal.xyz = normalize(tt * normal.xyz);\n"
		"  normal = normalize(uMMatrix * normal);\n"  
		"  gl_Position = uMVPMatrix * pos;\n"
		"  vTextureCoord = aTextureCoord;\n"  
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 


	// General Pixel Shaders
	// OK
	static const char mFragmentShader[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"}\n";

	
		static const char mFragmentShaderAsphaltRoad[] =
#ifndef IS_PC
		"precision mediump float;\n"
		"varying highp vec4 vCoord;\n"
#else
		"varying vec4 vCoord;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying vec2 vLightMapCoord;\n"
		
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"uniform vec3 uEyePos;\n"
		"varying float vAmbient;\n"
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n" 
		"  vec4 sc = texture2D(sTexture3, vTextureCoord2);\n"
		"  vec3 u = normalize( vec3(vCoord.x - uEyePos.x, vCoord.y - uEyePos.y, vCoord.z - uEyePos.z) );\n"			
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"	
		"  vec3 rs = vec3(0.6, 0.8, 0.0);\n"
		"  float specular = max(dot(rs, -u), 0.0);\n"
		"  rs.x = -0.6;\n"
		"  specular += max(dot(rs, -u), 0.0);\n"
		"  specular *= (lm.x * 1.24);\n"		
		"  specular *= specular;\n"
		"  specular *= specular;\n"
		"  specular = min(specular, 1.0);\n"
		"  gl_FragColor.xyz *= (diffuse + (1.0 - gl_FragColor.w) * 0.8 * uOpenLamp) * uLightColor.xyz;\n"
		"  gl_FragColor.xyz += ( 0.65 * (sc.x * 0.7 + 0.3) * specular * vec3(1.0, 0.96, 0.6));\n"
		"  gl_FragColor.xyz = min(gl_FragColor.xyz, vec3(0.85, 0.85, 0.85));\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w = 1.0;\n" 		
		"}\n";

		static const char mFragmentShaderAsphaltRoadNight[] =   
#ifndef IS_PC
			"precision mediump float;\n"
			"varying highp vec4 vCoord;\n"
#else
			"varying vec4 vCoord;\n"
#endif   
			"varying vec2 vTextureCoord;\n" 
			"varying vec2 vTextureCoord2;\n"
			"varying vec2 vLightMapCoord;\n"
			"varying float vDiffuse;\n"  
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform sampler2D sTexture3;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform float uOpenLamp;\n"
			"uniform vec3 uEyePos;\n"
			"varying float vAmbient;\n"
			"void main() {\n"     
			"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n" 
			"  vec4 sc = texture2D(sTexture3, vTextureCoord2);\n"
			"  vec3 u = normalize( vec3(vCoord.x - uEyePos.x, vCoord.y - uEyePos.y, vCoord.z - uEyePos.z) );\n"			
			"  float ambFactor = min(1.0, lm.x + 0.6);\n"
			"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
			//"  gl_FragColor = texture2D(sTexture, vec2(vTextureCoord.x,vTextureCoord.y + 0.19));\n"	
			//"  gl_FragColor.w = texture2D(sTexture, vTextureCoord).w;\n"	
			"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"	
			"  vec3 rs = vec3(0.6, 0.8, 0.0);\n"
			"  float specular = max(dot(rs, -u), 0.0);\n"
			"  rs.x = -0.6;\n"
			"  specular += max(dot(rs, -u), 0.0);\n"
			"  specular *= (lm.x * 1.24);\n"		
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular = min(specular, 1.0);\n"
			"  gl_FragColor.xyz *= (diffuse + (1.0 - gl_FragColor.w) * 0.8 * uOpenLamp) * uLightColor.xyz;\n"
			"  gl_FragColor.xyz += ( 0.4 * (sc.x * 0.7 + 0.3 + (1.0 - gl_FragColor.w) * 1.4 ) * specular * vec3(1.0, 0.8, 0.6));\n"
			"  gl_FragColor.xyz = min(gl_FragColor.xyz, vec3(0.8, 0.8, 0.8));\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
			"  gl_FragColor.w = 1.0;\n" 		
			"}\n";

		static const char mFragmentShaderLightMapCoords[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"varying float vAmbient;\n"
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n" 
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= (diffuse + (1.0 - gl_FragColor.w) * 0.8 * uOpenLamp) * uScreenFactor * uLightColor.xyz;\n"
		"  gl_FragColor.w = 1.0;\n" 
		"}\n";

	static const char mFragmentShaderLightMap[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform float uOpenLamp;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * (uLightColor.xyz + vec3(1,1,1) * gl_FragColor.w * uOpenLamp);\n"
		"}\n";

	/*static const char mFragmentShaderObs[] =
		"precision mediump float;\n"      
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpen;\n"   		
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  float lamp = gl_FragColor.y;\n"
		"  float closedlamp = gl_FragColor.z;\n"
		"  gl_FragColor.y = gl_FragColor.x;\n"
		"  gl_FragColor.z = gl_FragColor.x;\n"
		"  gl_FragColor.x += closedlamp * 0.65;\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"  gl_FragColor.x += uOpen * lamp;\n" 
		"  gl_FragColor.y += uOpen * lamp * 0.25;\n" 
		"}\n";*/

	static const char mFragmentShaderObs[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpen;\n"
		"void main() {\n"
		"  vec4 tcolor = texture2D(sTexture, vTextureCoord);\n"
		"  float lamp = tcolor.y;\n"
		"  float closedlamp = tcolor.z;\n"
		"  gl_FragColor.y = tcolor.x;\n"
		"  gl_FragColor.z = tcolor.x;\n"
		"  gl_FragColor.x = tcolor.x;\n"
		"  gl_FragColor.w = 1.0;\n"
		"  gl_FragColor.x += (closedlamp * 0.65);\n"
		"  gl_FragColor.xyz *= vDiffuse * uScreenFactor * uLightColor.xyz;\n"
		"  gl_FragColor.x += uOpen * lamp;\n"
		"  gl_FragColor.y += uOpen * lamp * 0.25;\n"
		"}\n";

	static const char mFragmentShaderReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uOpenLamp;\n"
        "varying float vAmbient;\n"
		"varying vec4 vShadowTexCoord;\n"
		"void main() {\n"
		"  vec2 stc = vShadowTexCoord.xy / vec2(vShadowTexCoord.w, vShadowTexCoord.w);\n"
		"  float vfDepth = texture2D(sTexture2, stc.xy).x;\n"
		"  float dif = vDiffuse * vfDepth + (1.0 - vfDepth) * vAmbient;\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= dif * uScreenFactor * (uLightColor.xyz + vec3(1,1,1) * gl_FragColor.w * uOpenLamp);\n"
		"}\n";

	static const char mFragmentShaderCastShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"void main() {\n"
			"  gl_FragColor = vec4(0.0, 0.0, 0.0, 1.0);\n"
			"}\n";

	static const char mFragmentShaderLowDiffuse[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying float vDiffuse;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"void main() {\n"
			"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
			"  gl_FragColor.xyz *= vDiffuse * 0.85 * uScreenFactor * uLightColor.xyz;\n"
			"}\n";


		
	static const char mFragmentShaderSkyBox[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec3 vTextureCoord;\n" 
		"uniform samplerCube sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"void main() {\n"     
		"  gl_FragColor = textureCube(sTexture, vTextureCoord);\n"
		"  gl_FragColor.xyz *= uScreenFactor * uLightColor.xyz;\n"
		"}\n";

	static const char mFragmentShaderLamp[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  float lig = (1.0 - uOpenLamp) * vDiffuse + 1.5 * uOpenLamp;\n"
		"  vec3 ligC = (1.0 - uOpenLamp) * uLightColor.xyz + uLightColor.xyz * uOpenLamp;\n"
		"  gl_FragColor.xyz *= lig * uScreenFactor * ligC.xyz;\n"		
		//"  gl_FragColor.w = 0.0009;\n"		
		"}\n";

	static const char mFragmentShaderAlphaLamp[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"varying float vDiffuse;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform float uOpenLamp;\n"
		"void main() {\n"
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"
		"  float lig = min(1.0, vDiffuse + 1.0 * uOpenLamp * (1.0 - gl_FragColor.w));\n"
		"  vec3 ligC = uLightColor.xyz + uOpenLamp * (1.0 - gl_FragColor.w) * 1.25;\n"
		/*"  float avg = (gl_FragColor.x + gl_FragColor.y + gl_FragColor.z) / 2.25;\n"
		"  avg = max(0.0, (1.0 - avg));\n"
		"  gl_FragColor.xyz += vec3(0.6,0.6,0.6) * uOpenLamp * (1.0 - gl_FragColor.w) * avg;\n"
		"  gl_FragColor.x = min(gl_FragColor.x, 0.95 + (1.0 - uOpenLamp) + gl_FragColor.w * 0.05);\n"
		"  gl_FragColor.y = min(gl_FragColor.y, 0.95 + (1.0 - uOpenLamp) + gl_FragColor.w * 0.05);\n"
		"  gl_FragColor.z = min(gl_FragColor.z, 0.95 + (1.0 - uOpenLamp) + gl_FragColor.w * 0.05);\n"*/
		"  gl_FragColor.xyz *= lig * uScreenFactor * ligC.xyz;\n"
		"  gl_FragColor.w += (1.0 - uOpenLamp);\n"
		"}\n";
		
	
	static const char mFragmentShaderMetalic[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec3 vTextureCoordCube;\n"
		"varying vec4 vCoord;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vAmbient;\n"
		"varying float vDiffuse;\n"  
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform samplerCube sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec4 uColor;\n"       
		"uniform float uNeonHeightEpsilon;\n"     
		"uniform vec4 uNeonColor;\n"   
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n"
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuse = min(1.0, vDiffuse * lm.x + vAmbient * ambFactor);\n"
		"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 reflectColor = textureCube(sTexture3, vTextureCoordCube);\n"
		"  vec3 cuscol = tColor.x * uColor.xyz;\n"
		"  vec3 col = cuscol.xyz * tColor.w + tColor.xyz * (1.0 - tColor.w);\n"
		"  float reflectFactor =  min(1.0, (tColor.w * 1.0) + (1.0 - tColor.w) * 0.2);\n"
		"  gl_FragColor.xyz = vec3(reflectColor.x, reflectColor.y, reflectColor.z) * reflectFactor + col;\n"
		"  gl_FragColor.w = 1.0;\n" 
		"  diffuse = diffuse * (0.9 - uColor.w) + ((reflectColor.x + reflectColor.y + reflectColor.z) / 3.0) * (0.1 + uColor.w);\n" 
		"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
		"  float neonFactor = (uNeonHeightEpsilon - min(vCoord.y, uNeonHeightEpsilon)) * (1.0 / uNeonHeightEpsilon);\n"		
		"  neonFactor *= neonFactor;\n"		
		"  neonFactor = min(uNeonColor.w, neonFactor);\n"	
		"  gl_FragColor.xyz += neonFactor * uNeonColor.xyz;\n"
		"  gl_FragColor.xyz = min (vec3(1.0 - uColor.w, 1.0 - uColor.w, 1.0 - uColor.w), gl_FragColor.xyz);\n"
		"}\n";


	static const char mVertexShaderSigns[] =	
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform float uAmbient;\n"
		"uniform float uTime;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"   
		"varying float vDiffuse;\n"  
		"void main() {\n" 
		"  vec4 ppos = aPosition;\n"  
		"  ppos.x = ppos.x * 1.25;\n"  
		"  ppos.z = ppos.z * 1.5 + 0.5;\n"  
		"  gl_Position = uMVPMatrix * ppos;\n"  
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoord.x = aTextureCoord.x - uTime;\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0) + uAmbient);\n"
		"}\n"; 

	static const char mVertexShaderRiver[] =
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec4 uLightMapCoords;\n"			
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   		
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vLightMapCoord;\n" 
		"varying vec4 vCoord;\n"
		"varying vec3 vNormal;\n"
		"void main() {\n" 
		"  gl_Position = uMVPMatrix * aPosition;\n"  		
		"  vCoord = aPosition;\n"
		"  vNormal = aNormal;\n"
		"  vec4 pos = uMMatrix * aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vLightMapCoord.x = (pos.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (pos.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 

	static const char mVertexShaderAsphaltRoad[] =
		"uniform mat4 uMVPMatrix;\n"   
		"uniform mat4 uMMatrix;\n"
		"uniform vec3 uLightDir;\n"
		"uniform vec4 uLightMapCoords;\n"
		"uniform float uAmbient;\n"
		"attribute vec4 aPosition;\n"   
		"attribute vec3 aNormal;\n"
		"attribute vec2 aTextureCoord;\n"   
		"varying vec2 vTextureCoord;\n"
		"varying vec2 vTextureCoord2;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying float vDiffuse;\n"
		"varying float vAmbient;\n"
#ifndef IS_PC		
		"varying highp vec4 vCoord;\n"
#else
		"varying vec4 vCoord;\n"
#endif 
		"void main() {\n"
		"  gl_Position = uMVPMatrix * aPosition;\n"  
		"  vCoord = aPosition;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"  vTextureCoord2 = aTextureCoord * vec2(2.0, 2.0);\n"
		"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
		"  normal = normalize(uMMatrix * normal);\n"
		"  vDiffuse = min(1.0, max(dot(normal.xyz, -uLightDir), 0.0));\n"
		"  vAmbient = uAmbient;\n"
		"  vLightMapCoord.x = (aPosition.x - uLightMapCoords.x) / uLightMapCoords.z;\n"
		"  vLightMapCoord.y = 1.0 - (aPosition.z - uLightMapCoords.y) / uLightMapCoords.w;\n"
		"}\n"; 



	static const char mFragmentShaderRiver[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"
		"varying vec4 vCoord;\n"
		"varying vec2 vLightMapCoord;\n"
		"varying vec3 vNormal;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform samplerCube sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"uniform vec3 uLightColor;\n"
		"uniform vec3 uEyePos;\n"
		"uniform float uAmbient;\n"
		"uniform vec3 uLightDir;\n"	
		"void main() {\n"     
		"  vec4 lm = texture2D(sTexture2, vLightMapCoord);\n"
		"  vec4 normalColor = texture2D(sTexture, vTextureCoord);\n"
		"  normalColor = normalColor - vec4(0.5,0.35,0.5,0.4);\n"
		//"  normalColor.y = normalColor.y * vNormal.y;\n" // this is fake
	//	"  normalColor = normalColor * vec4(2.0,2.0,2.0,2.0);\n"
		"  normalColor.xyz = normalize(normalColor.xyz );\n"
		"  float ambFactor = min(1.0, lm.x + 0.6);\n"
		"  float diffuseC = min(1.0, max(dot(normalColor.xyz, -uLightDir), 0.0));\n"
		"  float diffuse = min(1.0, diffuseC * lm.x + uAmbient * ambFactor);\n"

		"  vec3 u = normalize( vec3(vCoord.x - uEyePos.x, vCoord.y - uEyePos.y, vCoord.z - uEyePos.z) );\n"
		"  vec3 n = normalize( vec3(normalColor.x, normalColor.y, normalColor.z) );\n"
		"  vec3 r = reflect( u, n );\n"	

		//if you choose better texture you dont need to swap
		"  r.y = max(r.y, -r.y);\n"	
		"  r.z = max(r.z, -r.z);\n"	
		
		"  vec4 reflectColor = textureCube(sTexture3, r);\n"
		"  vec3 col = vec3(0.1,0.2,0.3);\n"
		"  gl_FragColor.xyz = vec3(reflectColor.x, reflectColor.y, reflectColor.z) * 0.8 + col ;\n"
		"  gl_FragColor.w = 1.0;\n" 
		"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
			"}\n";

    

	// OK
	static const char mFragmentShaderSurface[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

		// OK
	static const char mFragmentShaderColorBlendSurface[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w = gl_FragColor.x;\n"
		"}\n"; 

	// OK
	static const char mFragmentShaderColoredSurface[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform vec4 uColor;\n"     
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uColor.xyz;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"			
		"}\n"; 

	static const char mFragmentShaderDefaultAvatarSurface[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform vec3 uColor;\n"     
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz *= uColor.xyz;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"			
		"}\n"; 

	static const char mFragmentShaderDust[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"uniform float uLife;\n"
		"uniform vec3 uColor;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  
		"  gl_FragColor.xyz = uColor;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w *= uLife;\n"
		"}\n"; 

	static const char mFragmentShaderSpark[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"uniform float uLife;\n"
		"uniform vec3 uColor;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.w = gl_FragColor.x;\n"
		"  gl_FragColor.xyz = uColor;\n"		
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"  gl_FragColor.w *= uLife;\n"
		"}\n"; 


	//OK
	static const char mFragmentShaderFont[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"  
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n"         
		"void main() {\n"      
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"   
		"  gl_FragColor = vec4(color.x, color.x, color.x, color.x);\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderColoredFont[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform vec4 uColor;\n"
			"uniform float uScreenFactor;\n"
			"uniform float reserved1;\n"
			"void main() {\n"
			"  vec4 color = texture2D(sTexture, vTextureCoord);\n"
			"  color.y = reserved1 + (1.0 - reserved1) * color.y;\n"
			"  color.z = reserved1 + (1.0 - reserved1) * color.z;\n"
			"  gl_FragColor = vec4(color.x * uColor.x, color.y * uColor.y, color.z * uColor.z, color.x * uColor.w);\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
			"}\n";

	//OK
	static const char mFragmentShaderNoLight[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"  
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n"       
		"void main() {\n"      
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";    

	static const char mFragmentShaderSign[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"varying float vDiffuse;\n" 
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n" 
		"uniform vec3 uSignColor;\n" 		
		"void main() {\n"      
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n" 
		"  gl_FragColor.xyz *= uSignColor;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderNeon[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"  
		"uniform sampler2D sTexture;\n" 
		"uniform float uScreenFactor;\n"       
		"uniform vec4 uColor;\n"    
		"void main() {\n"      
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"	
		"  float center = gl_FragColor.z;\n"
		"  vec3 invC = vec3(1,1,1) - uColor.xyz;\n"
		"  gl_FragColor.xyz = center * invC + gl_FragColor.x * uColor.xyz;\n"	
		"  gl_FragColor.xyz *= uScreenFactor;\n"		
		"  gl_FragColor.w = gl_FragColor.w * uColor.w + center * 0.2;\n"
		"}\n";  

	static const char mFragmentShaderFlame[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float uScreenFactor;\n"
		"uniform float uTecnique;\n"
		"void main() {\n"
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"
		"  gl_FragColor.x = color.x ;\n"
		"  gl_FragColor.y = color.y;\n"
		"  gl_FragColor.z = color.z + color.y * 0.25;\n"
		"  gl_FragColor.w = color.x;\n"
		"  if (uTecnique > 0.5)\n"
		"  {\n"
		//"  gl_FragColor.x = color.y;\n"
		//"  gl_FragColor.y = color.z + color.y * 0.25;\n"
		//"  gl_FragColor.z = color.x;\n"
		"  gl_FragColor.x = color.z + color.y * 0.25;\n"
		"  gl_FragColor.y = color.y;\n"
		"  gl_FragColor.z = color.x;\n"
		"  }\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";



		
	// Game Specific Shader
	static const char mVertexShaderGarageSurface[] =
				"uniform mat4 uMVPMatrix;\n"
				"uniform mat4 uMMatrix;\n"
				"uniform vec3 uEyePos;\n"
				"attribute vec4 aPosition;\n"
				"attribute vec3 aNormal;\n"
				"attribute vec2 aTextureCoord;\n"
				"varying vec2 vTextureCoord;\n"
				"varying vec3 vEyeVector;\n"
                "varying mat4 vMMatrix;\n"
				"void main() {\n"
				"  gl_Position = uMVPMatrix * aPosition;\n"
				"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
				"  normal = normalize(uMMatrix * normal);\n"
				"  vec4 pos = uMMatrix * aPosition;\n"
				"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
				"  vTextureCoord = aTextureCoord;\n"
                "  vMMatrix = uMMatrix;\n"
				"}\n";


	static const char mFragmentShaderGarageSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uSpecularLightDir;\n"
			"uniform float uAmbient;\n"
			"varying mat4 vMMatrix;\n"
			"void main() {\n"
			"  vec3 normalMap = texture2D(sTexture2, vTextureCoord).xyz;\n"
			"  vec4 normal = vec4((normalMap.x - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, (normalMap.y - 0.5) * -2.0, 0.0); \n"
			"  normal = normalize( vMMatrix * normal);\n"
			"  float diffuse = max(dot(normal.xyz, -uSpecularLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
			"  vec3 r = reflect( uSpecularLightDir, normal.xyz );\n"
			"  float specular = max(dot(r, -vEyeVector), 0.0);\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  tColor.xyz *= vec3(0.5, 0.65, 0.8);\n"
			"  gl_FragColor.xyz = vec3(tColor.x + specular, tColor.y + specular, tColor.z + specular * 0.9);\n"
			"  gl_FragColor.w = 1.0;\n"
			"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
            "}\n";

	// Game Specific Shader
	static const char mVertexShaderGarageMetal[] =
				"uniform mat4 uMVPMatrix;\n"
				"uniform mat4 uMMatrix;\n"
				"uniform vec3 uEyePos;\n"
				"attribute vec4 aPosition;\n"
				"attribute vec3 aNormal;\n"
				"attribute vec2 aTextureCoord;\n"
				"varying vec2 vTextureCoord;\n"
				"varying vec3 vEyeVector;\n"
				"varying vec3 vNormal;\n"
				"void main() {\n"
				"  gl_Position = uMVPMatrix * aPosition;\n"
				"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
				"  normal = normalize(uMMatrix * normal);\n"
				"  vNormal = vec3(normal.x, normal.y, normal.z);\n"
				"  vec4 pos = uMMatrix * aPosition;\n"
				"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
				"  vTextureCoord = aTextureCoord;\n"
				"}\n";


	static const char mFragmentShaderGarageMetal[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"varying vec3 vNormal;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uLightDir;\n"
			"uniform float uAmbient;\n"
			"uniform float uSpecular;\n"
			"void main() {\n"
			"  float diffuse = max(dot(vNormal.xyz, -uLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
			"  vec3 r = reflect( uLightDir, vNormal.xyz );\n"
			"  float specular = max(dot(r, -vEyeVector), 0.0);\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular = min(specular, uSpecular);\n"
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  tColor.xyz *= vec3(0.85, 0.95, 1.0);\n"
			"  gl_FragColor.xyz = vec3(tColor.x + specular, tColor.y + specular, tColor.z + specular * 0.9);\n"
			"  gl_FragColor.w = 1.0;\n"
			"  gl_FragColor.xyz *= diffuse * uScreenFactor * uLightColor.xyz;\n"
			"}\n";

	static const char mVertexShaderGarageSurfaceReceiveShadow[] =
				"uniform mat4 uMMatrix;\n"
				"uniform mat4 uMVPMatrix;\n"
				"uniform mat4 uLVPMatrix;\n"
				"uniform vec3 uEyePos;\n"
				"attribute vec4 aPosition;\n"
				"attribute vec3 aNormal;\n"
				"attribute vec2 aTextureCoord;\n"
				"varying vec2 vTextureCoord;\n"
				"varying vec3 vEyeVector;\n"
				"varying vec4 vShadowTexCoord;\n"
                "varying mat4 vMMatrix;\n"
				"void main() {\n"
				"	const mat4 biasMat = mat4(0.5, 0.0, 0.0, 0.0,\n"
				"	0.0, 0.5, 0.0, 0.0,\n"
				"	0.0, 0.0, 1.0, 0.0,\n"
				"	0.5, 0.5, 0.0, 1.0);\n"
				"	vShadowTexCoord = uLVPMatrix * uMMatrix * aPosition;\n"
				"	vShadowTexCoord = biasMat * vShadowTexCoord;\n"
				"  gl_Position = uMVPMatrix * aPosition;\n"
				"  vec4 normal = vec4(aNormal.x, aNormal.y, aNormal.z, 0.0); \n"
				"  normal = normalize(uMMatrix * normal);\n"
				"  vec4 pos = uMMatrix * aPosition;\n"
				"  vEyeVector = normalize( vec3(pos.x - uEyePos.x, pos.y - uEyePos.y, pos.z - uEyePos.z) );\n"
				"  vTextureCoord = aTextureCoord;\n"
                "  vMMatrix = uMMatrix;\n"
				"}\n";


	static const char mFragmentShaderGarageSurfaceReceiveShadow[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
			"varying vec2 vTextureCoord;\n"
			"varying vec3 vEyeVector;\n"
			"varying vec4 vShadowTexCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform sampler2D sTexture2;\n"
			"uniform sampler2D sTexture3;\n"
			"uniform float uScreenFactor;\n"
			"uniform vec3 uLightColor;\n"
			"uniform vec3 uSpecularLightDir;\n"
			"uniform float uAmbient;\n"
			"varying mat4 vMMatrix;\n"
			"void main() {\n"
			"  vec3 normalMap = texture2D(sTexture2, vTextureCoord).xyz;\n"
			"  float vfDepth = texture2DProj(sTexture3, vShadowTexCoord).x;\n"
			"  vec4 normal = vec4((normalMap.x - 0.5) * 2.0, (normalMap.z - 0.5) * 2.0, (normalMap.y - 0.5) * -2.0, 0.0); \n"
			"  normal = normalize(vMMatrix * normal);\n"
			"  float diffuse = max(dot(normal.xyz, -uSpecularLightDir), 0.0) * (1.0 - uAmbient) + uAmbient;\n"
			"  vec3 r = reflect( uSpecularLightDir, normal.xyz );\n"
			"  float specular = max(dot(r, -vEyeVector), 0.0);\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= specular;\n"
			"  specular *= 0.625;\n"
			"  specular *= vfDepth;\n"
			"  float dif = diffuse * vfDepth + (1.0 - vfDepth) * uAmbient;\n"
			"  vec4 tColor = texture2D(sTexture, vTextureCoord);\n"
			"  tColor.xyz *= vec3(0.25, 0.325, 0.4);\n"
			"  gl_FragColor.xyz = vec3(tColor.x + specular, tColor.y + specular, tColor.z + specular * 0.9);\n"
			"  gl_FragColor.w = 1.0;\n"
			"  gl_FragColor.xyz *= dif * uScreenFactor * uLightColor.xyz;\n"
			"}\n";

// ancient battle shaderrs

	static const char mVertexShaderMapSurface[] =
		"attribute vec4 aPosition;\n"
		"attribute vec2 aTextureCoord;\n"
		"uniform vec3 uCamTransform;\n"
		"varying vec2 vTextureCoord;\n"
		"void main() {\n"
		"  gl_Position =  aPosition;\n"
		"  gl_Position.x =  (gl_Position.x - 0.5) * 2.0 - uCamTransform.x;\n"
		"  gl_Position.y =  (gl_Position.y - 0.5) * -2.0 - - uCamTransform.y;\n"
		"  vTextureCoord = aTextureCoord;\n"
		"}\n";


	static const char mFragmentShaderMultiMapSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
		"  vec4 color1 = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 color2 = texture2D(sTexture2, vTextureCoord);\n"
		"  vec4 color3 = texture2D(sTexture3, vTextureCoord);\n"
		"  gl_FragColor = color1 * color3.y + (1.0 - color3.y) * color2;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

	static const char mFragmentShaderMapRoadSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
			"  vec4 color1 = texture2D(sTexture, vTextureCoord);\n"
			"  vec4 color2 = texture2D(sTexture2, vTextureCoord);\n"
			"  gl_FragColor = color1 * (1.0 - color2.w) + color2.w * color2;\n"
			"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";


	static const char mFragmentShaderMultiMapRoadSurface[] =
#ifndef IS_PC
			"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform sampler2D sTexture2;\n"
		"uniform sampler2D sTexture3;\n"
		"uniform sampler2D sTexture4;\n"
		"uniform float uScreenFactor;\n"
		"void main() {\n"
		"  vec4 color1 = texture2D(sTexture, vTextureCoord);\n"
		"  vec4 color2 = texture2D(sTexture2, vTextureCoord);\n"
		"  vec4 color3 = texture2D(sTexture3, vTextureCoord);\n"
		"  vec4 color4 = texture2D(sTexture4, vTextureCoord);\n"
		"  vec4 colorTerr = color1 * color3.y + (1.0 - color3.y) * color2;\n"
		"  gl_FragColor = colorTerr * (1.0 - color4.w) + color4.w * color4;\n"
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n";

	static const char mFragmentShaderMapObj[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"  
		"  if (color.x * color.w > 0.95 && color.y * color.w < 0.6 && color.z * color.w > 0.95)\n"  
		"  {\n"  
		"  color = vec4(0.05, 0.05, 0.05, 0.5 * (1.0 - color.y * 0.5));\n"  
		"  }\n"  
		"  gl_FragColor = color;\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 

	static const char mFragmentShaderMapWithOwnerObj[] =   
#ifndef IS_PC
			"precision mediump float;\n"
#endif      
		"varying vec2 vTextureCoord;\n" 
		"uniform vec4 uColor;\n"  
		"uniform sampler2D sTexture;\n"  
		"uniform float uScreenFactor;\n"      
		"void main() {\n"     
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"  
		"  if (color.x * color.w > 0.95 && color.y * color.w < 0.6 && color.z * color.w > 0.95)\n"  
		"  {\n"  
		"  color = vec4(0.05, 0.05, 0.05, 0.5 * (1.0 - color.y * 0.5));\n"  
		"  }\n"  
		"  else if (color.x * color.w > 0.999 && color.y * color.w > 0.999  && color.z * color.w < 0.001)\n"  
		"  {\n"  
		"  color.xyz = uColor.xyz;\n"  
		"  }\n" 
		"  gl_FragColor = color;\n"  
		"  gl_FragColor.xyz *= uScreenFactor;\n"
		"}\n"; 


	// hdr shaders

	static const char passv[] =       
		"attribute vec4 aPosition;\n" 
		"attribute vec2 aTextureCoord;\n" 
		"varying vec2 vTextureCoord;\n"   
		"void main() {\n"     
		"  gl_Position =  aPosition;\n"  
		"  gl_Position.x =  (gl_Position.x - 0.5) * 2.0;\n" 
		"  gl_Position.y =  (gl_Position.y - 0.5) * -2.0;\n" 
		"  vTextureCoord = aTextureCoord;\n"  
		"}\n"; 


	static const char blitf[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  		
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture, vTextureCoord);\n"  		
		"}\n"; 

	static const char hipassf[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  
		"void main() {\n"     
		"  vec4 color = texture2D(sTexture, vTextureCoord);\n"  
		/*"  if (color.w < 0.001)\n"
		"  {\n"*/
		"  color.x = max( 0.0, color.x - 0.6) * 2.5 * (1.0 - color.w ) + max( 0.0, color.x - 0.8) * 1.0 * color.w;\n"  
		"  color.y = max( 0.0, color.y - 0.6) * 2.5 * (1.0 - color.w ) + max( 0.0, color.y - 0.8) * 1.0 * color.w ;\n"  
		"  color.z = max( 0.0, color.z - 0.6) * 2.5 * (1.0 - color.w ) + max( 0.0, color.z - 0.8) * 1.0 * color.w;\n"  
		/*"  }\n"
		"  else\n"
		"  {\n"
		"  color.x = max( 0.0, color.x - 0.8) * 1.0;\n"  
		"  color.y = max( 0.0, color.y - 0.8) * 1.0;\n"  
		"  color.z = max( 0.0, color.z - 0.8) * 1.0;\n"   
		"  }\n"*/
		"  gl_FragColor = color;\n"
		"}\n"; 

	
	
	static const char combine5f[] =   
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n"				  
		"uniform sampler2D sScene;\n"
		"uniform sampler2D sTexture1;\n"  
		"uniform sampler2D sTexture2;\n"		
		"uniform float uDofFactor;\n"
		"uniform vec2 uDofCenter;\n"
		"void main() {\n"     
		"  gl_FragColor = texture2D(sTexture1, vTextureCoord);\n"  
		"  gl_FragColor += 1.5 * texture2D(sTexture2, vTextureCoord);\n"  
		"  if (uDofFactor > 0.5)\n"  
		"  {\n"
		"		float factorx = (vTextureCoord.x - uDofCenter.x) * 3.0;\n"
		"		float factory = (vTextureCoord.y - uDofCenter.y) * 3.0;\n"
		"		float factor = (factorx * factorx + factory * factory) * (2.0 * uDofFactor);\n"
		"		factor = min(2.0, factor);\n"
		"		gl_FragColor += 1.25 * texture2D(sScene, vTextureCoord, factor);\n" 
		"  }\n"  
		"  else\n"		
		"  gl_FragColor += 1.25 * texture2D(sScene, vTextureCoord);\n"		
		"}\n"; 

	static const char row5f[] =
	#ifndef IS_PC
			"precision mediump float;\n"
	#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float offsetx;\n"
			"uniform float offsety;\n"
			"void main() {\n"
			"  vec4 c;\n"
			"  vec2 tc = vTextureCoord.xy;\n"
			"  vec2 offset = vec2(offsetx, offsety);\n"
			// hardware accelerated gaussian filter - 5 pixels
			"  gl_FragColor  = 0.242543 * texture2D(sTexture, tc - offset * 1.07393);\n"
			"  gl_FragColor += 0.514916 * texture2D(sTexture, tc);\n"
			"  gl_FragColor += 0.242543 * texture2D(sTexture, tc + offset * 1.07393);\n"
			"  gl_FragColor *= 1.8;\n"
			"}\n";

	static const char row9f[] =
	#ifndef IS_PC
			"precision mediump float;\n"
	#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float offsetx;\n"
			"uniform float offsety;\n"
			"void main() {\n"
			"  vec4 c;\n"
			"  vec2 tc = vTextureCoord.xy;\n"
			"  vec2 offset = vec2(offsetx, offsety);\n"
			// hardware accelerated gaussian filter - 9 pixels
			"  gl_FragColor = 0.0702702703 * texture2D(sTexture, tc - offset * 3.2307692308);\n"
			"  gl_FragColor += 0.3162162162 * texture2D(sTexture, tc - offset * 1.3846153846);\n"
			"  gl_FragColor += 0.2270270270 * texture2D(sTexture, tc);\n"
			"  gl_FragColor += 0.3162162162 * texture2D(sTexture, tc + offset * 1.3846153846);\n"
			"  gl_FragColor += 0.0702702703 * texture2D(sTexture, tc + offset * 3.2307692308);\n"
			"  gl_FragColor *= 1.8;\n"
			"}\n";

	static const char row13f[] =
	#ifndef IS_PC
			"precision mediump float;\n"
	#endif
			"varying vec2 vTextureCoord;\n"
			"uniform sampler2D sTexture;\n"
			"uniform float offsetx;\n"
			"uniform float offsety;\n"
			"void main() {\n"
			"  vec4 c;\n"
			"  vec2 tc = vTextureCoord.xy;\n"
			"  vec2 offset = vec2(offsetx, offsety);\n"
			// hardware accelerated gaussian filter - 13 pixels
			"  gl_FragColor  = 0.051397 * texture2D(sTexture, tc - offset * 5.34885);\n"
			"  gl_FragColor += 0.138723 * texture2D(sTexture, tc - offset * 3.402);\n"
			"  gl_FragColor += 0.240767 * texture2D(sTexture, tc - offset * 1.45755);\n"
			"  gl_FragColor += 0.138226 * texture2D(sTexture, tc);\n"
			"  gl_FragColor += 0.240767 * texture2D(sTexture, tc + offset * 1.45755);\n"
			"  gl_FragColor += 0.138723 * texture2D(sTexture, tc + offset * 3.402);\n"
			"  gl_FragColor += 0.051397 * texture2D(sTexture, tc + offset * 5.34885);\n"
			"  gl_FragColor *= 1.8;\n"
			"}\n";


	static const char row17f[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif     
		"varying vec2 vTextureCoord;\n" 
		"uniform sampler2D sTexture;\n"  		
		"uniform float offsetx;\n"
		"uniform float offsety;\n"
		"void main() {\n"     
		"  vec4 c;\n"  
		"  vec2 tc = vTextureCoord.xy;\n"  
		"  vec2 offset = vec2(offsetx, offsety);\n"
		// hardware accelerated gaussian filter - 17 pixels
		"  gl_FragColor  = 0.044521 * texture2D(sTexture, tc - offset * 7.40273);\n"
		"  gl_FragColor += 0.087373 * texture2D(sTexture, tc - offset * 5.42824);\n"
		"  gl_FragColor += 0.139342 * texture2D(sTexture, tc - offset * 3.45415);\n"
		"  gl_FragColor += 0.180589 * texture2D(sTexture, tc - offset * 1.48031);\n"
		"  gl_FragColor += 0.09635 * texture2D(sTexture, tc);\n"
		"  gl_FragColor += 0.180589 * texture2D(sTexture, tc + offset * 1.48031);\n"
		"  gl_FragColor += 0.139342 * texture2D(sTexture, tc + offset * 3.45415);\n"
		"  gl_FragColor += 0.087373 * texture2D(sTexture, tc + offset * 5.42824);\n"
		"  gl_FragColor += 0.044521 * texture2D(sTexture, tc + offset * 7.40273);\n"
		"  gl_FragColor *= 1.8;\n" 
		"}\n"; 

	static const char row21f[] =
#ifndef IS_PC
		"precision mediump float;\n"
#endif
		"varying vec2 vTextureCoord;\n"
		"uniform sampler2D sTexture;\n"
		"uniform float offsetx;\n"
		"uniform float offsety;\n"
		"void main() {\n"
		"  vec4 c;\n"
		"  vec2 tc = vTextureCoord.xy;\n"
		"  vec2 offset = vec2(offsetx, offsety);\n"
		// hardware accelerated gaussian filter - 21 pixels
		"  gl_FragColor  = 0.041303 * texture2D(sTexture, tc - offset * 9.43411);\n"
		"  gl_FragColor += 0.066157 * texture2D(sTexture, tc - offset * 7.44787);\n"
		"  gl_FragColor += 0.094846 * texture2D(sTexture, tc - offset * 5.46171);\n"
		"  gl_FragColor += 0.121711 * texture2D(sTexture, tc - offset * 3.4756);\n"
		"  gl_FragColor += 0.139799 * texture2D(sTexture, tc - offset * 1.48954);\n"
		"  gl_FragColor += 0.072365 * texture2D(sTexture, tc);\n"
		"  gl_FragColor += 0.139799 * texture2D(sTexture, tc + offset * 1.48954);\n"
		"  gl_FragColor += 0.121711 * texture2D(sTexture, tc + offset * 3.4756);\n"
		"  gl_FragColor += 0.094846 * texture2D(sTexture, tc + offset * 5.46171);\n"
		"  gl_FragColor += 0.066157 * texture2D(sTexture, tc + offset * 7.44787);\n"
		"  gl_FragColor += 0.041303 * texture2D(sTexture, tc + offset * 9.43411);\n"
		"  gl_FragColor *= 1.8;\n"
		"}\n";


}


class shaderDB 
{

public:
	static void clearCash() ;
	
	static void setScreenFactor(float factor, bool applyBloomThreshold = true);

	static float getScreenFactor();

	static void clearProgramUsage();

	static program* getLastUsedProgram();

	static void setLastUsedProgram(program* prg);

	static GLuint loadShader(int shaderType, const char* source); 
	
	static program* createProgram(const char* vertexSource, const char* fragmentSource, int attrCount, bool useGenericUniforms = true);

	static program* getProgramById(GLuint programId);

	static void refreshScreenFactor(program* pr);

	
};
