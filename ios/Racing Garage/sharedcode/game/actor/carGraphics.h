#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/uniform.h"
#include "../../msA/Graphics/emitter.h"



class carGraphics
{
	
public:

	 
	carGraphics();
	
	virtual ~carGraphics();

	model* mCarModel;

	emitter* mLeftWheelDustEmitter;
	emitter* mRightWheelDustEmitter;

	emitter* mLeftBackSparkEmitter;
	emitter* mRightBackSparkEmitter;
	
	emitter* mLeftFrontSparkEmitter;
	emitter* mRightFrontSparkEmitter;

	model* mWheelModels[4];

	mesh* mKasaMesh;

	mesh* mStopMesh;

	mesh* mFarMesh;

	mesh* mPlakaMesh;

	vec4 mColor;

	uniform* uColor;

	uniform* uNeonColor;
	uniform* uNeonHeightEpsilon;


	uniform* uOpenLamp;

	uniform* gEyePosUniformMetalic;

	uniform* uLightMapCoords;

	vec4 getNeonColor();

	void setNeonColor(vec4 color);

protected:
	
	vec4 mNeonColor;
	

};
