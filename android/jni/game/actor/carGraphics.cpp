
#include "carGraphics.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include <sstream>

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
carGraphics::carGraphics()
{

	mKasaMesh = NULL;
	mStopMesh = NULL;
	mPlakaMesh = NULL;

	mLeftWheelDustEmitter = NULL;
	mRightWheelDustEmitter = NULL;

	mLeftBackSparkEmitter = NULL;
	mRightBackSparkEmitter = NULL;
	mLeftFrontSparkEmitter = NULL;
	mRightFrontSparkEmitter = NULL;

	mColor.set(0,0,0,0.5);
	
	mNeonColor.set(0.1,0.1,1.0,0.6); // mavi

	
	
	uColor = new uniform;
	uNeonColor = new uniform;
	uNeonHeightEpsilon = new uniform;
	uOpenLamp = new uniform;
	gEyePosUniformMetalic = new uniform;
	uLightMapCoords = new uniform;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
carGraphics::~carGraphics()
{


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec4 carGraphics::getNeonColor()
{
	return mNeonColor;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carGraphics::setNeonColor(vec4 color)
{
	mNeonColor = color;
}


