
#include "raceCar.h"
#include "carFactory.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include "../../msA/Graphics/shaderDB.h"
#include <sstream>
 
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
raceCar::raceCar()
{
	mCarType = AI_RACE_CAR;
	mCanChangeLine = true;

	mCarGraphics->mLeftWheelDustEmitter = createDustEmitter();
	mCarGraphics->mRightWheelDustEmitter = createDustEmitter();

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void raceCar::poolerUpdate(float dt)
{
	if(mWillBePooled)
		return;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	vec3 cd = mVehicle->getDirection();
	vec3 direction = app->mTerrain->getTrackPoint(mPreviousTrackIndex).mDirection;


	direction.normalize();
	cd.normalize();

	float cosVal = direction * cd;

	if (cosVal < - 0.3)
	{		
		mReverseDirectionTimer += dt;
	}
	else
	{		
		mReverseDirectionTimer = 0.0f;
	}

	if (getVehicle()->getForwardSpeed() < 5.0)
	{
		mNotMovingTimer += dt;
	}
	else
	{
		mNotMovingTimer = 0.0f;
	}

	bool repool = false;
	std::string poolReason;
	int poolTrackIndex;	
	int poolLane;
	float poolTime = 0.0f;

	if (detectCrash())
	{
		poolReason = "RaceCar : Crush";
		poolTime = 1.0f;
		repool = true;
	
	}
	else if (mIndexNotFoundCounter > 30)
	{
		poolReason = "RaceCar : index not found";
		repool = true;
		
	}
	else if (mNotMovingTimer > 0.75f)
	{
		poolReason = "RaceCar : not moving";
		repool = true;
		
	}
	else if (mReverseDirectionTimer > 2.5)
	{
		poolReason = "Reverse Direction";
		repool = true;
	}

	if (repool)
	{
		poolLane = rand() % 4;
		if (poolLane == 0)
			poolLane = -1;
		if (poolLane == 3)
			poolLane = -2;

		poolTrackIndex = mPreviousTrackIndex;

		poolMessage mes;
		mes.mTime = poolTime;
		mes.mCar = this;
		mes.mTrackIndex = poolTrackIndex;		
		mes.mLane = poolLane;
		mes.mReason = poolReason;

		app->mGameModeManager->addPoolMessage(mes);
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void raceCar::update(float dt)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (!app->mPaused && !app->mPhyPaused)
	{
#ifndef	SCREEN_SHOT_MODE
		poolerUpdate(dt);
#endif
	}
	if (getVehicle()->getDirty())
		return;

	calculateStear();
	calculateSpeed();



#ifdef TEST_SIGNLE_AI
	if (mFakeUserCar)
		updateCamera();
#endif
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void raceCar::load(int carIndex, vec4 color)
{
	carFactory::createCar((CAR_MODEL)carIndex, this);
	mCarGraphics->mColor.set(color.x, color.y, color.z, color.w);



	if (getCarGraphics()->mLeftWheelDustEmitter != NULL)
	{
		float radius = getCarGraphics()->mWheelModels[2]->mBoundingBox.mHeight * 0.25f;

		getCarGraphics()->mLeftWheelDustEmitter->setParent(getCarGraphics()->mWheelModels[2]);
		getCarGraphics()->mLeftWheelDustEmitter->setOffsetPos(vec3(0,-radius,0));
		getCarGraphics()->mLeftWheelDustEmitter->createGPUdatas();

		getCarGraphics()->mRightWheelDustEmitter->setParent(getCarGraphics()->mWheelModels[3]);
		getCarGraphics()->mRightWheelDustEmitter->setOffsetPos(vec3(0,-radius,0));
		getCarGraphics()->mRightWheelDustEmitter->createGPUdatas();
	}

	if (getCarGraphics()->mLeftBackSparkEmitter != NULL) // todo if you add it to race cars too
	{

	}
}



