
#include "trafficCar.h"
#include "carFactory.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include <sstream>

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
trafficCar::trafficCar()
{
	mCanChangeLine = false;
	mReverseDirection = false;
	mAddedToScene = false;
	mCarType = AI_TRAFFIC_CAR;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void trafficCar::poolerUpdate(float dt)
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void trafficCar::update(float dt)
{
	calculateStear();

	int speed = mathUtil::abs(mVehicle->getForwardSpeed());
	int speedlimit = (int)getVehicle()->getMaxSpeed();

	if	(mCriticalSlowDown)
		speedlimit = 30;

	if (getVehicle()->mTouchingVehicle && (mDesiredLane == -1 || mDesiredLane == -2 || (mDesiredLane == 1 && speed < 10) || (mDesiredLane == 2 && speed < 10)))
	{
		getVehicle()->setBrake(1.0);
		getVehicle()->setThrottle(0.0);
	}
	else if (mCriticalSlowDown && speed > 35)
	{
		getVehicle()->setBrake(1.0);
		getVehicle()->setThrottle(0.0);
	}
	else
	{
		getVehicle()->setBrake(0.0);
		if (speed < speedlimit)
		{
			getVehicle()->setThrottle(1.0);
		}
		else
		{
			getVehicle()->setThrottle(0.0);
		}
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void trafficCar::load(int carIndex, vec4 color)
{

	int type = (int)MAX_MODEL_NUMBER + 1 + carIndex;

	carFactory::createCar((CAR_MODEL)type, this);

	mCarGraphics->mColor.set(color.x, color.y, color.z, color.w);

	matrix mat;
	mat.rotateY(mathUtil::degreesToRadians(180.0));
	mat.m[12] = 6.0;
	mat.m[13] = 3.0;
	mat.m[14] = 150.0;
	mVehicle->setTransform(mat);

	mDesiredLane = -1;

	mReverseDirection = true;

	getVehicle()->mTrafficCar = true;
}
