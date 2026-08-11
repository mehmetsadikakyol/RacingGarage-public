
#include "aiCar.h"
#include "carFactory.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include <sstream>

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
aiCar::aiCar()
{

	mReverseDirection = false;
	mDesicionPeriod = 0.0f;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void aiCar::calculateStear()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if ((app->mCurrentStatus == UltimateRaceApp::InitStatus || app->mCurrentStatus == UltimateRaceApp::InitForNetworkStatus) && app->mPhyPaused)
	{
		app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), mPreviousPos);
		mPreviousPos.set(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);
		return;
	}

	int index, lane;
	bool result = app->mTerrain->getCurrentTrackPointIndex(mPreviousTrackIndex, vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), &index, &lane );
	

	
	//getVehicle()->mOnPenaltyArea = true;
	bool log = false;
	
	if (result)
	{
		if (mPreviousTrackIndex != index || mPreviousLane != lane)
		{
			//log = true;
			updateLapInfo(index, mPreviousTrackIndex);

			if (log)
			{
				LOGE("New index : %i line : %i", index, lane);
				LOGE("Car pos : %f %f", mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[14]);
			}

			
			mPreviousTrackIndex = index;
			mPreviousLane = lane;


			mIndexNotFoundCounter = 0;

			if (mCarType == AI_TRAFFIC_CAR && (lane == -1 || lane == -2))
			{
				//if (app->mUserCar->mPreviousLane == 1 || app->mUserCar->mPreviousLane == -1 || app->mUserCar->mPreviousLane == -2)
					mSelectorEnable = true;
				//else
					//mSelectorEnable = false;
			}
			else
			{
				mSelectorEnable = false;
			}
		}

		//if (mPreviousLane == 1 || mPreviousLane == 2 || mPreviousLane == -1 || mPreviousLane == -2)
			//getVehicle()->mOnPenaltyArea = false;


#ifdef TEST_SIGNLE_AI
		if (mCarType == AI_RACE_CAR && mFakeUserCar)
			app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, USER_CAR, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]),mPreviousPos);			
		else
			app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(),vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]),mPreviousPos);
#else
		app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]),mPreviousPos);
		mPreviousPos.set(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);
#endif

		mCantChangeLine = false;

		if (mCarType == AI_TRAFFIC_CAR)
		{
			mCriticalSlowDown = false;
			vec3 pos = vec3(mVehicle->mActorTransform.m[12], 0.0f, mVehicle->mActorTransform.m[14]);
			vec3 futurepos = vec3(mVehicle->mActorTransform.m[12] + mVehicle->getDirection().x * 10.0f, 0.0f, mVehicle->mActorTransform.m[14] + mVehicle->getDirection().z * 10.0f);

			vec3 d = futurepos - pos;
			vec3 norm(d.z, 0.0, -d.x);
			norm.normalize();

			float c = -(norm.x * pos.x + norm.z * pos.z);

			for (int i = 0; i < app->mNumberOfTrafficCars; i++)
			{
				if (app->mAITrafficCars[i]->mAddedToScene && app->mAITrafficCars[i] != this)
				{
					vec3 postr = vec3(app->mAITrafficCars[i]->getVehicle()->mActorTransform.m[12], 0.0f, app->mAITrafficCars[i]->getVehicle()->mActorTransform.m[14]);
					float dist = norm.x * postr.x + norm.z * postr.z + c;

					if (mathUtil::abs(dist) < 1.75f)
					{
						if (app->mGameModeManager->isFrontOf(app->mAITrafficCars[i], this))
						{
							if (mDesiredLane > 0)
							{
								vec3 len = pos - postr;
								if (len.length() < 10.0f)
								{
									mCriticalSlowDown = true;

								}
							}
						}
						else
						{
							if (mDesiredLane < 0)
							{
								vec3 len = pos - postr;
								if (len.length() < 10.0f)
								{
									mCriticalSlowDown = true;

								}
							}
						}
					}
				}
			}
		}

		mDesicionPeriod -= renderer::getInstance()->mDeltaTime;
		if (mCarType == AI_RACE_CAR && mDesicionPeriod < 0.0f)
		{
			mDesicionPeriod = 0.0f;

			int offset = (getVehicle()->getMaxSpeed() - 200.0f) / 50;
			if (offset < 0) offset = 0;
			if (offset > 5) offset = 5;
			
			offset += 2;
		
			bool forceChange = false;

			CarRegisterInfo cri = app->mTerrain->getNearestCarInPath(mPreviousTrackIndex, mDesiredLane, vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), offset, MAX_CAR_TYPE_NUMBER);
			
			bool wantsToChangeLine = false;
			if (cri.mValid)
			{
				vec3 dif = vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]) - cri.mPos;
				float len = dif.length();

				if (cri.mCarType == AI_TRAFFIC_CAR)
				{
					wantsToChangeLine = true;
				}
				if ((cri.mCarType == USER_CAR && mVehicle->getForwardSpeed() > cri.mCurrentSpeed + 5 || getVehicle()->getNitroOn()) && len < 20.0f)
				{
					wantsToChangeLine = true;
				}
				if ((cri.mCarType == AI_RACE_CAR && mVehicle->getForwardSpeed() > cri.mCurrentSpeed + 5 || getVehicle()->getNitroOn()) && len < 10.0f )
				{
					wantsToChangeLine = true;
				}
			}

			mCriticalSlowDown = false;

			CarRegisterInfo cri2 = app->mTerrain->getNearestCarInPath(mPreviousTrackIndex, mDesiredLane, vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), offset, AI_TRAFFIC_CAR);
			if (cri2.mValid)
			{
				vec3 dif = vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]) - cri2.mPos;
				float len = dif.length();
				if ( len < 100.0f)
				{
					mCriticalSlowDown = true;
					wantsToChangeLine = true;
					if (len < 75.0)
					{
						forceChange = true;
					}
				}
			}
			


			if (wantsToChangeLine)
			{
				
				if (mDesiredLane == -2)
				{
					if ( app->mTerrain->getCarCountInPath(mPreviousTrackIndex, -1) <= 0 || forceChange)
						mDesiredLane = -1;
					else
						mCantChangeLine = true;
				}
				else if (mDesiredLane == -1)
				{
					if ( app->mTerrain->getCarCountInPath(mPreviousTrackIndex, 1) <= 0 || forceChange)
						mDesiredLane = 1;
					else if ( app->mTerrain->getCarCountInPath(mPreviousTrackIndex, -2) <= 0 || forceChange)
						mDesiredLane = -2;
					else
						mCantChangeLine = true;
				}
				else if (mDesiredLane == 1)
				{
					if ( app->mTerrain->getCarCountInPath(mPreviousTrackIndex, -1) <= 0 || forceChange)
						mDesiredLane = -1;
					else if ( app->mTerrain->getCarCountInPath(mPreviousTrackIndex, 2) <= 0 || forceChange)
						mDesiredLane = 2;
					else
						mCantChangeLine = true;
				}
				else if (mDesiredLane == 2)
				{
					if ( app->mTerrain->getCarCountInPath(mPreviousTrackIndex, 1) <= 0 || forceChange)
						mDesiredLane = 1;
					else
						mCantChangeLine = true;
				}
			}
		}
		

		float desiredOffset = ((float)(mDesiredLane) - 0.5f);
		if (mDesiredLane < 0)
			desiredOffset = ((float)(mDesiredLane) + 0.5f);

		if (mReverseDirection)
		{
			vec3 side = app->mTerrain->getTrackPoint(mPreviousTrackIndex - 1).mSide;
			//side.reverse();
			if (log)
			LOGE("side : %f %f desired offset %f ", side.x, side.z, desiredOffset);

			mTargetTrackPoint = app->mTerrain->getTrackPoint(mPreviousTrackIndex - 1).mCoord + side * desiredOffset * app->mTerrain->mLaneWidth;
			mTargetTrackPoint.y = 0.0f;
		}
		else
		{
			vec3 side = app->mTerrain->getTrackPoint(mPreviousTrackIndex + 1).mSide;
			mTargetTrackPoint = app->mTerrain->getTrackPoint(mPreviousTrackIndex + 1).mCoord + side * desiredOffset * app->mTerrain->mLaneWidth;
			mTargetTrackPoint.y = 0.0f;
		}

		if (log)
		LOGE("mTargetTrackPoint : %f %f ", mTargetTrackPoint.x, mTargetTrackPoint.z);
	}
	else
	{
		mIndexNotFoundCounter ++;
		LOGE("Bulamadýk pre stear: %f, index : %i", mSteer, mIndexNotFoundCounter);
		LOGE("xyz: %f %f %f", mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);

	}

	vec3 p = vec3(mVehicle->mActorTransform.m[12], 0.0, mVehicle->mActorTransform.m[14]);
	vec3 d = mTargetTrackPoint - p;

	d.y = 0.0f;

	vec3 cd = mVehicle->getDirection();

	int yanalfactor = 0;
	if (d.length() > 0.0 && cd.length() > 0.0)
	{
		d.normalize();
		cd.normalize();

		vec3 side, direction;
		side = app->mTerrain->getTrackPoint(mPreviousTrackIndex).mSide;
		direction = app->mTerrain->getTrackPoint(mPreviousTrackIndex).mDirection;
		if (mReverseDirection)
		{	
			side.reverse();
			direction.reverse();
		}
	
		if (log)
			LOGE("direction : %f %f car direction : %f %f", direction.x, direction.z, cd.x, cd.z);

		float c = -(side.x * mTargetTrackPoint.x + side.z * mTargetTrackPoint.z);
		float yanalDistance = side.x * mVehicle->mActorTransform.m[12] + side.z * mVehicle->mActorTransform.m[14] + c;

		float cosVal = 0.0;

		float distanceFactor = 0.25;

		if (log)
		LOGE("yanalDistance : %f ", yanalDistance);

		if (mathUtil::abs(yanalDistance) > 10)
		{
			yanalfactor = 2;
		}
		else if (mathUtil::abs(yanalDistance) > 5)
		{
			yanalfactor = 1;
		}
		cosVal = direction * cd;

		//getVehicle()->mRoadVsAngle = cosVal;

		if (cosVal >= 0.999999f)
			mSteer = 0.0f;
		else if (cosVal <= -0.999999f)
			mSteer = -1.0f;
		else
			mSteer = -acos(cosVal);

		if (side.x * (cd.x + mTargetTrackPoint.x) + side.z * (cd.z + mTargetTrackPoint.z) + c < 0.0)
			mSteer = -mSteer;
		
		if (mathUtil::abs(yanalDistance) > distanceFactor)
		{

			float add = mathUtil::abs(yanalDistance) - distanceFactor;
			add /= 20.0f;

			if (yanalDistance < 0.0)
				mSteer += add;
			else
				mSteer -= add;
		}

		if (log)
		LOGE("mStear : %f ",mSteer);

	}
	else
	{
		mSteer = 0.0;
	}


	if (yanalfactor == 2)
		getVehicle()->setSteer(mSteer * 0.5);
	else if (yanalfactor == 1)
		getVehicle()->setSteer(mSteer * 0.25);
	else
		getVehicle()->setSteer(mSteer * 0.1);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void aiCar::calculateSpeed()
{

	if (getVehicle()->mTouchingVehicle)
	{		
		getVehicle()->setThrottle(0.0);		
		return;
	}

	
#ifndef TEST_SIGNLE_AI
	if (mCarType == AI_RACE_CAR) // calculate dynamic agresiveness by distance to user car
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		float trackDif = mPreviousTrackIndex - app->mUserCar->mPreviousTrackIndex;

		bool isFrontCar = true;
		if (getVehicle()->mDynamicAggresiveness > 0.0f)
		{
			isFrontCar = false;
		}

		if (isFrontCar)
		{
			if (trackDif > 15.0)
				getVehicle()->mDynamicAggresiveness = -0.035f;
			else if (trackDif > -3.0)
				getVehicle()->mDynamicAggresiveness = -0.025f;
			else
				getVehicle()->mDynamicAggresiveness = 0.01f;
		}
		else
		{
			if (trackDif < -15.0)
				getVehicle()->mDynamicAggresiveness = 0.04f;
			else if (trackDif < 3.0)
				getVehicle()->mDynamicAggresiveness = 0.02f;
			else
				getVehicle()->mDynamicAggresiveness = -0.01f;
		}


	}
	else
	{
		getVehicle()->mDynamicAggresiveness = 0.0f;
	}
#endif

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int speed = mVehicle->getForwardSpeed();

	float speedLimit = mVehicle->getMaxSpeed() /** (1.0 - mathUtil::abs(mSteer) * 2.0f)*/;
	


	if (getVehicle()->getNitroOn())
	{
		speedLimit += 30.0f;
	}

	if (speedLimit < 210)
	{
		speedLimit = 210;
	}

	


	if (mCriticalSlowDown)
		getVehicle()->setThrottle(0.0);
	else
		getVehicle()->setThrottle(1.0);


#ifdef TEST_SIGNLE_AI
	if (mFakeUserCar)
		updateCamera();
#endif

}


