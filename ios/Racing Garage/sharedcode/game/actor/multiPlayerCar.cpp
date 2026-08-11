
#include "multiPlayerCar.h"
#include "carFactory.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include <sstream>

extern float gTerrainScale;
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
multiPlayerCar::multiPlayerCar()
{
	mDeadReckonningType = DEAD_RECKONNIG_TYPE_EXTRAPOLATION;

	dirty = true;
	mAddedToScene = false;
	mStatusInfoApplied = false;
	mCarType = MULTI_PLAYER_CAR;

	mAspEffects[0].mWheelIndex = 2;
	mAspEffects[1].mWheelIndex = 3;

	mBrakeTimer = 0.0f;

	mCarGraphics->mLeftWheelDustEmitter = createDustEmitter();
	mCarGraphics->mRightWheelDustEmitter = createDustEmitter();

	mCarGraphics->mLeftBackSparkEmitter = createSparkEmitter();
	mCarGraphics->mRightBackSparkEmitter = createSparkEmitter();
	mCarGraphics->mLeftFrontSparkEmitter = createSparkEmitter();
	mCarGraphics->mRightFrontSparkEmitter = createSparkEmitter();

	mNetworkId = "null";
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::poolerUpdate(float dt)
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::renderAsphaltEffect()
{
	if (mVehicle->getBrake() > 0.5 && mVehicle->getForwardSpeed() > mVehicle->getMaxSpeed() * SKID_SPEED_PERCENT)
		mBrakeTimer += engine::getInstance()->mRenderer->mDeltaTime;
	else
		mBrakeTimer = 0.0f;

	for (int i = 0; i < 4; i++)
	{
		mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mVehicle->mWheelTransforms[i]);
	}

	for (int w = 0; w < 2; w++)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		vec3 wheelpos;
		wheelpos.x = mVehicle->getWheelModel((Vehicle::WheelIndexEnum)mAspEffects[w].mWheelIndex)->getTransform().m[12];
		wheelpos.y = app->mTerrain->getRoadHeight() + 0.0075; // upper from shadow
		wheelpos.z = mVehicle->getWheelModel((Vehicle::WheelIndexEnum)mAspEffects[w].mWheelIndex)->getTransform().m[14];

		int pointCount = mAspEffects[w].mWheelPoints.size();

		if ((mathUtil::abs(mVehicle->getSideSpeed()) > SKID_THREASHOLD || mBrakeTimer > 0.05) && !mVehicle->mIsInAir)
		{
			if (pointCount == 0)
			{
				mAspEffects[w].mWheelPoints.push_back(wheelpos);
				mAspEffects[w].mEnded.push_back(false);
				pointCount ++;
			}
			else
			{
				vec3 prePos = mAspEffects[w].mWheelPoints[mAspEffects[w].mWheelPoints.size() - 1];
				vec3 dif = prePos - wheelpos;
				if (dif.length() > 0.5 || mAspEffects[w].mEnded[pointCount -1] == true)
				{
					mAspEffects[w].mWheelPoints.push_back(wheelpos);
					mAspEffects[w].mEnded.push_back(false);

					pointCount ++;

					if (pointCount > 15)
					{
						mAspEffects[w].mWheelPoints.erase(mAspEffects[w].mWheelPoints.begin(), mAspEffects[w].mWheelPoints.begin() + 1);
						mAspEffects[w].mEnded.erase(mAspEffects[w].mEnded.begin(), mAspEffects[w].mEnded.begin() + 1);
						pointCount--;
					}
				}
			}
		}
		else
		{
			if (pointCount > 0 && mAspEffects[w].mEnded[pointCount - 1] == false)
			{
				if (!mVehicle->mIsInAir)
				{
					mAspEffects[w].mWheelPoints.push_back(wheelpos);
					mAspEffects[w].mEnded.push_back(true);
					pointCount ++;
				}
				else
				{
					mAspEffects[w].mEnded[pointCount - 1] = true;
				}
			}
		}


		if (mAspEffects[w].mWheelPoints.size() >= 1)
		{
			vec3 nexPoint;
			if (mAspEffects[w].mWheelPoints.size() == 1)
				nexPoint = wheelpos;
			else
				nexPoint = mAspEffects[w].mWheelPoints[1];

			vec3 dir = nexPoint - mAspEffects[w].mWheelPoints[0];

			if (dir.length() > 0.05)
			{
				dir.normalize();
				vec3 side;
				side.x = dir.z;
				side.y = 0.0f;
				side.z = -dir.x;

				vec3 prePoint1 = mAspEffects[w].mWheelPoints[0] + side * 0.125;
				vec3 prePoint2 = mAspEffects[w].mWheelPoints[0] - side * 0.125;

				for (int i = 1; i <= mAspEffects[w].mWheelPoints.size(); i++)
				{


					if (i == mAspEffects[w].mWheelPoints.size())
						nexPoint = wheelpos;
					else
						nexPoint = mAspEffects[w].mWheelPoints[i];

					dir = nexPoint - mAspEffects[w].mWheelPoints[i - 1];

					if (dir.length() < 0.05)
						continue;

					app->mUserCar->mWheelAsphaltEffect->setPoint(0, prePoint1);
					app->mUserCar->mWheelAsphaltEffect->setPoint(1, prePoint2);


					dir.normalize();
					side;
					side.x = dir.z;
					side.y = 0.0f;
					side.z = -dir.x;

					prePoint1 = nexPoint + side * 0.125;
					prePoint2 = nexPoint - side * 0.125;

					app->mUserCar->mWheelAsphaltEffect->setPoint(2, prePoint2);
					app->mUserCar->mWheelAsphaltEffect->setPoint(3, prePoint1);

					if (mAspEffects[w].mEnded[i - 1] == false)
						app->mUserCar->mWheelAsphaltEffect->render(renderer::getInstance()->mScene->getCamera());
				}
			}
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::reloadAvatarTexture()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::update(float dt)
{	
	

	getVehicle()->setThrottle(0.0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if ((app->mCurrentStatus == UltimateRaceApp::InitStatus || app->mCurrentStatus == UltimateRaceApp::InitForNetworkStatus )&& app->mPhyPaused)
	{
		app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]),mPreviousPos);
		mPreviousPos.set(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);
	}

	else if (app->mCurrentStatus == UltimateRaceApp::GamePlayStatus && !app->mPhyPaused && !app->mPaused)
	{


		app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), mPreviousPos);
		mPreviousPos.set(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);

		int index, lane;

		bool result = app->mTerrain->getCurrentTrackPointIndex(mPreviousTrackIndex, vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), &index, &lane );

		if (result)
		{
			if (mPreviousTrackIndex != index || mPreviousLane != lane)
			{
				updateLapInfo(index, mPreviousTrackIndex);

				mPreviousTrackIndex = index;
				mPreviousLane = lane;

			}
		}

	}

	// 10 saniyedir data gelmiyor
	if (mStatusInfo.mRaceTime + 10.0 < app->mGameModeManager->mRaceTimer && mStatusInfoApplied)
	{
		stopCar();
	}
	
	if (!mStatusInfoApplied)
	{		

		matrix preTrans = getVehicle()->getTransform();

		matrix newTrans = mStatusInfo.mTransform;

		for (int i = 0;i < 16; i++)
		{
			mDeltaTransform.m[i] = newTrans.m[i] - preTrans.m[i];
			mRemaningTransform.m[i] = newTrans.m[i] - preTrans.m[i];
		}
		
		mStatusInfoApplied = true;

	}
	//else 
	{
	
		if (mStatusInfo.mNitroOpened == 0)
		{
			mVehicle->setNitroOn(false);
			mVehicle->setNitroExtOn(false);
		}
		else if (mStatusInfo.mNitroOpened == 1)
		{
			mVehicle->setNitroOn(true);
		}
		if (mStatusInfo.mNitroOpened == 0)
		{
			mVehicle->setNitroExtOn(true);
		}

		mVehicle->setBrake(mStatusInfo.mBrake);
		mVehicle->setSideSpeed(mStatusInfo.mSideSpeed);

		if (mDeadReckonningType == DEAD_RECKONNIG_TYPE_EXTRAPOLATION)
		{
			matrix tr = getVehicle()->getTransform();
			if (mRaceDeltaTime < 0.016f)
				mRaceDeltaTime = 0.016f;

			float alphaAngle = dt * 2.0f / mRaceDeltaTime;
			float alphaPos = dt * 1.0f / mRaceDeltaTime;


			if (mathUtil::abs(mDeltaTransform.m[0] * alphaAngle) > mathUtil::abs(mRemaningTransform.m[0]))
			{
				for (int i = 0; i < 12; i ++)
				{
					tr.m[i] += mRemaningTransform.m[i];
					mRemaningTransform.m[i] = 0.0f;
				}
			}
			else
			{
				for (int i = 0; i < 12; i ++)
				{
					tr.m[i] += mDeltaTransform.m[i] * alphaAngle;
					mRemaningTransform.m[i] -= mDeltaTransform.m[i] * alphaAngle;
				}
			}

			if (mathUtil::abs(mDeltaTransform.m[12] * alphaPos) > mathUtil::abs(mRemaningTransform.m[12]) &&
				mathUtil::abs(mDeltaTransform.m[14] * alphaPos) > mathUtil::abs(mRemaningTransform.m[14]))
			{
				for (int i = 12; i < 16; i ++)
				{
					tr.m[i] += mRemaningTransform.m[i];
					mRemaningTransform.m[i] = 0.0f;
				}
			}
			else
			{
				for (int i = 12; i < 16; i ++)
				{
					tr.m[i] += mDeltaTransform.m[i] * alphaPos;
					mRemaningTransform.m[i] -= mDeltaTransform.m[i] * alphaPos;
				}
			}


			tr.m[12] += mStatusInfo.mLinearVelocity.x * dt + 0.5 * mStatusInfo.mLinearAcceleration.x * dt * dt;
			//tr.m[13] += mStatusInfo.mLinearVelocity.y * dt + 0.5 * mStatusInfo.mLinearAcceleration.y * dt * dt;
			tr.m[14] += mStatusInfo.mLinearVelocity.z * dt + 0.5 * mStatusInfo.mLinearAcceleration.z * dt * dt;

		

			float yanalDistance;
			int newTrackIndex;
			app->mTerrain->getYanalDistance(mPreviousTrackIndex, vec3(tr.m[12], tr.m[13], tr.m[14]), &newTrackIndex, &yanalDistance);
		

			float endroad = 12.2f * gTerrainScale;
			if (app->mGameModeManager->mCurrentTrackIndex == 0)
				 endroad = 11.0f * gTerrainScale;
			if (app->mGameModeManager->mCurrentTrackIndex == 2)
				 endroad = 12.5f * gTerrainScale;
			if (app->mGameModeManager->mCurrentTrackIndex == 3)
				 endroad = 12.3f * gTerrainScale;

			if (mathUtil::abs(yanalDistance) > endroad)
			{
				vec3 intersectionPoint = vec3(tr.m[12], tr.m[13], tr.m[14]) - app->mTerrain->getTrackPoint(newTrackIndex).mSide * yanalDistance;
				vec3 newPoint = intersectionPoint + app->mTerrain->getTrackPoint(newTrackIndex).mSide * endroad;

				if (yanalDistance < 0.0f)
					newPoint = intersectionPoint + app->mTerrain->getTrackPoint(newTrackIndex).mSide * -endroad;
			

				tr.m[12] = newPoint.x;
				tr.m[13] = newPoint.y;
				tr.m[14] = newPoint.z;
			}
		

			getVehicle()->setTransform(tr);
		}
		else if (mDeadReckonningType == DEAD_RECKONNIG_TYPE_INTERPOLATION)
		{		

			matrix tr = getVehicle()->getTransform();
			if (mRaceDeltaTime < 0.016f)
				mRaceDeltaTime = 0.016f;

			float alpha = dt / mRaceDeltaTime;

			if (mathUtil::abs(mDeltaTransform.m[12] * alpha) > mathUtil::abs(mRemaningTransform.m[12]) &&
				mathUtil::abs(mDeltaTransform.m[14] * alpha) > mathUtil::abs(mRemaningTransform.m[14]))
			{
				for (int i = 0; i < 16; i ++)
				{
					tr.m[i] += mRemaningTransform.m[i];
					mRemaningTransform.m[i] = 0.0f;
				}
			}
			else
			{
				for (int i = 0; i < 16; i ++)
				{
					tr.m[i] += mDeltaTransform.m[i] * alpha;
					mRemaningTransform.m[i] -= mDeltaTransform.m[i] * alpha;
				}
			}

			getVehicle()->setTransform(tr);
		}

	}
	
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::load(int carIndex, vec4 color)
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::string multiPlayerCar::getNetworkId()
{
	return mNetworkId;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::setNetworkId(std::string id)
{
	mNetworkId = id;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool multiPlayerCar::getReadyForRace()
{
	return mReadyForRace;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::setReadyForRace(bool val)
{
	mReadyForRace = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::stopCar()
{
	mStatusInfo.mBrake = 0.0f;
	mStatusInfo.mSideSpeed = 0.0f;
	mStatusInfo.mLinearVelocity = vec3(0,0,0);
	mStatusInfo.mLinearAcceleration = vec3(0,0,0);
	mStatusInfo.mNitroOpened = 0;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::setStatusInfo(multiplayerCarStatusNetworkInfo si)
{
	mNetworkSpeed = si.mLinearVelocity.length();
	mRaceDeltaTime = si.mRaceTime - mStatusInfo.mRaceTime;
	mStatusInfo = si;
	mStatusInfoApplied = false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void multiPlayerCar::load(multiplayerCarNetworkInfo ninfo)
{

	mNetworkId = ninfo.mPlayerNetworkId;

	mRaceDeltaTime = 0.0f;
	mStatusInfo.mRaceTime = 0.0f;

	for (int i = 0; i < 16; i ++)
	{
		mDeltaTransform.m[i] = 0.0f;
	}
	
	mNetworkSpeed = 0.0f;
	mNetworkTyreRot = 0.0f;


	mCarModel = (CAR_MODEL)ninfo.mCarIndex;
	carFactory::createCar(mCarModel, this);

	mVehicle->setFrontLeftTireType(TIRE_TYPE_USER_FRONT_LEFT);
	mVehicle->setRearLeftTireType(TIRE_TYPE_USER_REAR_LEFT);
	mVehicle->setFrontRightTireType(TIRE_TYPE_USER_FRONT_RIGHT);
	mVehicle->setRearRightTireType(TIRE_TYPE_USER_REAR_RIGHT);

	mVehicle->setMaxSpeed(ninfo.mMaxSpeed);
	getVehicle()->mNetworkCar = true;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mCarColors->getColor(app->mProfile->mCarInfos[(int)mCarModel].mColorIndices[ninfo.mColorIndex], &mR, &mG, &mB);

	getCarGraphics()->mColor.set(float(mR) / 16.0, float(mG) / 16.0, float(mB) / 16.0, 0.5);

	getCarGraphics()->setNeonColor( app->mCarColors->getNeonColor(ninfo.mNeonColorIndex));

	for (int w = 0; w < 2; w++)
	{
		mAspEffects[w].mWheelPoints.clear();
		mAspEffects[w].mEnded.clear();
	}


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

	if (getCarGraphics()->mLeftBackSparkEmitter != NULL)
	{

		getCarGraphics()->mLeftBackSparkEmitter->setParent(getCarGraphics()->mCarModel);
		getCarGraphics()->mLeftBackSparkEmitter->setOffsetPos(vec3(-1,0.5,-1));

		getCarGraphics()->mRightBackSparkEmitter->setParent(getCarGraphics()->mCarModel);
		getCarGraphics()->mRightBackSparkEmitter->setOffsetPos(vec3(1,0.5,-1));

		getCarGraphics()->mLeftFrontSparkEmitter->setParent(getCarGraphics()->mCarModel);
		getCarGraphics()->mLeftFrontSparkEmitter->setOffsetPos(vec3(-1,0.5,1));

		getCarGraphics()->mRightFrontSparkEmitter->setParent(getCarGraphics()->mCarModel);
		getCarGraphics()->mRightFrontSparkEmitter->setOffsetPos(vec3(1,0.5,1));

	}

	dirty = false;

}
