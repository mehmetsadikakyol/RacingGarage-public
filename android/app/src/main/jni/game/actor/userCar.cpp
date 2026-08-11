
#include "userCar.h"
#include "carFactory.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/Graphics/shaderDB.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include "../gui.h"
#include <sstream>
 

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
userCar::userCar()
{

	dirty = false;
	mMenuAngle = -45.0f;
	mMenuAngleSpeed = 0.0f;

	mPreviousStatus = UltimateRaceApp::NoStatus;

	mCarType = USER_CAR;

	mPreTouchedVehicle = false;
	mPreTouchedSides = false;
	mOnWrongWay = false;

	mBadLaneCounter = 0;;
	mReverseDirectionTimer = 0.0f;

	mWheelAsphaltEffect = new dynamicModelBasement;
	mWheelAsphaltEffect->setTextureName(0, "assets/textures/lastikizi.png");

	mAspEffects[0].mWheelIndex = 2;
	mAspEffects[1].mWheelIndex = 3;

	mBrakeTimer = 0.0f;

	mCarGraphics->mLeftWheelDustEmitter = createDustEmitter();
	mCarGraphics->mRightWheelDustEmitter = createDustEmitter();

	mCarGraphics->mLeftBackSparkEmitter = createSparkEmitter();
	mCarGraphics->mRightBackSparkEmitter = createSparkEmitter();
	mCarGraphics->mLeftFrontSparkEmitter = createSparkEmitter();
	mCarGraphics->mRightFrontSparkEmitter = createSparkEmitter();

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::renderAsphaltEffect()
{
	if (mVehicle->getBrake() > 0.5 && mVehicle->getForwardSpeed() > mVehicle->getMaxSpeed() * SKID_SPEED_PERCENT)
		mBrakeTimer += engine::getInstance()->mRenderer->mDeltaTime;
	else
		mBrakeTimer = 0.0f;


	for (int w = 0; w < 2; w++)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		vec3 wheelpos;
		wheelpos.x = mVehicle->mWheelTransforms[mAspEffects[w].mWheelIndex].m[12];
		//wheelpos.y = mVehicle->getWheelModel((Vehicle::WheelIndexEnum)mAspEffects[w].mWheelIndex)->getTransform().m[13] - mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)(mAspEffects[w].mWheelIndex)).y + 0.05f;
		wheelpos.y = app->mTerrain->getRoadHeight() + 0.0075; // upper from shadow
		wheelpos.z = mVehicle->mWheelTransforms[mAspEffects[w].mWheelIndex].m[14];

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

					mWheelAsphaltEffect->setPoint(0, prePoint1);
					mWheelAsphaltEffect->setPoint(1, prePoint2);


					dir.normalize();
					side;
					side.x = dir.z;
					side.y = 0.0f;
					side.z = -dir.x;

					prePoint1 = nexPoint + side * 0.125;
					prePoint2 = nexPoint - side * 0.125;

					mWheelAsphaltEffect->setPoint(2, prePoint2);
					mWheelAsphaltEffect->setPoint(3, prePoint1);

					if (mAspEffects[w].mEnded[i - 1] == false)
						mWheelAsphaltEffect->render(renderer::getInstance()->mScene->getCamera());
				}
			}
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::poolerUpdate(float dt)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if(mWillBePooled || app->mGameModeManager->mGameEndViewEnabled)
		return;
	
	if (getVehicle()->getThrottle() > 0.5)
		mThrottleTimer += dt;
	else
		mThrottleTimer = 0.0f;

	if (mathUtil::abs(getVehicle()->getForwardSpeed()) >= 5.0f)
		mThrottleTimer = 0.0f;

	if (mThrottleTimer > 0.5 && mathUtil::abs(getVehicle()->getForwardSpeed()) < 5.0f && mathUtil::abs(getVehicle()->getSideSpeed()) < 5.0f)
	{
		int poolLine = rand() % 2;
		if (poolLine == 0)
			poolLine = -1;

		poolMessage mes;
		mes.mTime = 1.0f;
		mes.mCar = this;
		mes.mTrackIndex = mPreviousTrackIndex;	
		mes.mLane = poolLine;
		mes.mReason = "UserCar : Cant go";

		mVehicle->setNitroOn(false);
    	mVehicle->setNitroExtOn(false);

		app->mGameModeManager->addPoolMessage(mes);
	}
	else if (detectCrash())
	{
		int poolLine = rand() % 2;
		if (poolLine == 0)
			poolLine = -1;

		poolMessage mes;
		mes.mTime = 1.0f;
		mes.mCar = this;
		mes.mTrackIndex = mPreviousTrackIndex;		
		mes.mLane = poolLine;
		mes.mReason = "UserCar : Crush";

		mVehicle->setNitroOn(false);
    	mVehicle->setNitroExtOn(false);

		app->mGameModeManager->addPoolMessage(mes);
		app->mGameModeManager->setCrashView(true);
	}
	else if (mBadLaneCounter > 30)
	{
		int poolLine = rand() % 2;
		if (poolLine == 0)
			poolLine = -1;

		poolMessage mes;
		mes.mTime = 0.0f;
		mes.mCar = this;
		mes.mTrackIndex = mPreviousTrackIndex;	
		mes.mLane = poolLine;
		mes.mReason = "UserCar : Badlane";

		app->mGameModeManager->addPoolMessage(mes);
	}
	else if (mReverseDirectionTimer > 2.5)
	{
		int poolLine = rand() % 2;
		if (poolLine == 0)
			poolLine = -1;

		poolMessage mes;
		mes.mTime = 0.0f;
		mes.mCar = this;
		mes.mTrackIndex = mPreviousTrackIndex;	
		mes.mLane = poolLine;
		mes.mReason = "UserCar : Reverse Direction";

		app->mGameModeManager->addPoolMessage(mes);
	}


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::update(float dt)
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->userCarStatusDataReady = 0;

	if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
	{

		if (mathUtil::abs(mMenuAngleSpeed) < 3.05)
			mMenuAngleSpeed = 0.0f;

		else if (mMenuAngleSpeed < 0.0)
			mMenuAngleSpeed += 3.0f;
		else
			mMenuAngleSpeed -= 3.0f;

		mMenuAngle += mMenuAngleSpeed * engine::getInstance()->mRenderer->mDeltaTime;
		matrix mat;
		mat.rotateY(mathUtil::degreesToRadians(mMenuAngle));
		mCarGraphics->mCarModel->setTransform(mat);
		getVehicle()->mActorTransform = mat;
		getVehicle()->mChassisTransform = mat;

		vec3 from;
		vec3 look;

		engine::getInstance()->mRenderer->mScene->mLightDirection.set(-0.577, -0.577, -0.577);
		engine::getInstance()->mRenderer->mScene->mLightColor.set(1.0, 1.0, 1.0);
		engine::getInstance()->mRenderer->mScene->mAmbient = 0.4f;

		garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

		if (app->mActiveMenu == gui::GarageMenu )
		{
			float zoom = 1.15;


			from.set(6*zoom, 2*zoom - 0.35, 0.0);
			look.set(0, 1.5 - 0.35, 0.0);
		}
		else if (app->mActiveMenu == gui::SnapShotMenu)
		{
			float zoom = 0.85;


			from.set(6*zoom, 2*zoom, 0.0);
			look.set(0, 0.5, 0.0);

		}
		else if (app->mActiveMenu == gui::MainMenu)
		{
			float zoom = 1.4;

			from.set(6*zoom, 2*zoom + 0.25, -0.5);
			look.set(0, 1.25, -1.35);

			/*from.set(6*zoom, 2*zoom + 0.25, -1.5);
			look.set(0, 1.25, -1.35);*/

		}
		else if (app->mActiveMenu == gui::GameEndMenu)
		{
			from.set(-12, 2, 0.8);
			look.set(-18, 1.75, 0.8);

		}
		else if (app->mActiveMenu == gui::ProfileMenu)
		{
			from.set(-13.2, 1.75, 0.0);
			look.set(-19.2, 2.0, 0.0);

		}
		else
		{

			from.set(-12, 2, 0.0);
			look.set(-18, 1.75, 0.0);
		}

		if (mPreviousStatus == UltimateRaceApp::MenuStatus )
		{
			from = mathUtil::dampVec3(mCamPos, from, engine::getInstance()->mRenderer->mDeltaTime * 0.5);
			look = mathUtil::dampVec3(mCamTarget, look, engine::getInstance()->mRenderer->mDeltaTime * 0.5);
		}

		mCamPos = from;
		mCamTarget = look;

		engine::getInstance()->mRenderer->mScene->getCamera()->look(from.x, from.y, from.z,
													look.x, look.y, look.z,
													0, 1, 0);

	}
	else
	{

		engine::getInstance()->mRenderer->mScene->mLightDirection.set(-0.41, -0.8, -0.41);
		// day
		if (app->mGameModeManager->mDayNight == 0)
		{
			engine::getInstance()->mRenderer->mScene->mAmbient = 0.62f;
			engine::getInstance()->mRenderer->mScene->mLightColor.set(0.98, 0.98, 0.97);
		}
		else// night
		{
			engine::getInstance()->mRenderer->mScene->mAmbient = 0.5f;
			engine::getInstance()->mRenderer->mScene->mLightColor.set(0.2, 0.2, 0.2);
		}
		



#ifndef TEST_SIGNLE_AI
		updateCamera();
#endif
		if (app->mCurrentStatus == UltimateRaceApp::GamePlayStatus && app->mPhyPaused)
		{
			// nitro bar
			gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
			men->progressBarNitro->setValue(mVehicle->getRemaningNitro());

			men->progressBarNitro->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);
		}

		
		if ((app->mCurrentStatus == UltimateRaceApp::InitStatus || app->mCurrentStatus == UltimateRaceApp::InitForNetworkStatus) && app->mPhyPaused)
		{
			app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), mPreviousPos);

			mPreviousPos.set(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);
			// nitro bar
			gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
			men->progressBarNitro->setValue(mVehicle->getRemaningNitro());

			men->progressBarNitro->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);

		}

		else if (app->mCurrentStatus == UltimateRaceApp::GamePlayStatus && !app->mPhyPaused && !app->mPaused)
		{
			getVehicle()->setThrottle(1.0);
		

#ifndef	SCREEN_SHOT_MODE
			poolerUpdate(dt);
#endif
			

			// nitro bar
			gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
			men->progressBarNitro->setValue(mVehicle->getRemaningNitro());

			if (mVehicle->getNitroExtOn())
			{
				men->progressBarNitro->setFillColor(0.8f, 0.9f, 1.0f, 1.0f);
			}
			else if (mVehicle->getNitroOn())
			{
				men->progressBarNitro->setFillColor(1.0f, 1.0f, 0.8f, 1.0f);
			}
			else
			{
				men->progressBarNitro->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);
			}

			// nitro sound effect
			if (mVehicle->getNitroOn() || mVehicle->getNitroExtOn())
			{
				if (!engine::getInstance()->mSoundManager->isSoundPlaying(4))
					engine::getInstance()->mSoundManager->playSound(4);
			}

			// nitro sound effect close
			if (!mVehicle->getNitroOn() && !mVehicle->getNitroExtOn() && engine::getInstance()->mSoundManager->isSoundPlaying(4) && mVehicle->getCurrentNitroSpeed() < 0.5f)
			{
				engine::getInstance()->mSoundManager->stopSound(4);
			}

			// skid sound
			
			if ((mathUtil::abs(mVehicle->getSideSpeed()) > SKID_THREASHOLD || mBrakeTimer > 0.05) && !app->mGameModeManager->getCrashView())
			{
				float gain = 0.0f;
				if (mathUtil::abs(mVehicle->getSideSpeed()) > SKID_THREASHOLD)
				{
					gain = mathUtil::abs(mVehicle->getSideSpeed()) - (SKID_THREASHOLD - 1.0f);
					gain /= 15.0f;
				}
				if (mBrakeTimer > 0.05)
				{
					gain += 0.5f;
				}
	
				if (gain > 1.0)
				{
					gain = 1.0;
				}
				engine::getInstance()->mSoundManager->changeGain(6, gain * 0.5);

				if (!engine::getInstance()->mSoundManager->isSoundPlaying(6))
				{
					engine::getInstance()->mSoundManager->playSound(6);
				}
				

			}
			else // stop skid sound
			{
				if (engine::getInstance()->mSoundManager->isSoundPlaying(6))
				{
					engine::getInstance()->mSoundManager->stopSound(6);
				}
			}

			// crash sound
			if (!mPreTouchedVehicle && mVehicle->mTouchedVehicle && !app->mGameModeManager->getCrashView())
			{
				if (!engine::getInstance()->mSoundManager->isSoundPlaying(12))
				{
					float gain = mathUtil::abs(mVehicle->getForwardSpeed()) / 200.0f;
			
					if (gain > 1.0)
						gain = 1.0;

					engine::getInstance()->mSoundManager->changeGain(12, gain);
					engine::getInstance()->mSoundManager->playSound(12);
				}
			}
			mPreTouchedVehicle = mVehicle->mTouchedVehicle;

			// crash sound for sides
			if (!mPreTouchedSides && mVehicle->mTouchedSides && !app->mGameModeManager->getCrashView())
			{
				if (!engine::getInstance()->mSoundManager->isSoundPlaying(12))
				{
					float gain = mathUtil::abs(mVehicle->getForwardSpeed()) / 200.0f;

					if (gain > 1.0)
						gain = 1.0;

					engine::getInstance()->mSoundManager->changeGain(12, gain);
					engine::getInstance()->mSoundManager->playSound(12);
				}
			}
			mPreTouchedSides = mVehicle->mTouchedSides;

			if (app->mGameModeManager->mCurrentGameMode == ONLINE_RACE_MODE)
			{
				mDataSendPeriod -= dt;
				if (mDataSendPeriod < 0.0f)
				{
					mDataSendPeriod = 0.2f;
					app->mUserCarStatusNetworkInfo.mTransform = getVehicle()->mActorTransform;
					app->mUserCarStatusNetworkInfo.mLinearVelocity.set(getVehicle()->mLineerVelocity.x ,getVehicle()->mLineerVelocity.y ,getVehicle()->mLineerVelocity.z );
					app->mUserCarStatusNetworkInfo.mLinearAcceleration.set(getVehicle()->mLineerAcc.x ,getVehicle()->mLineerAcc.y ,getVehicle()->mLineerAcc.z );
					app->mUserCarStatusNetworkInfo.mRaceTime = app->mGameModeManager->mRaceTimer;
					app->mUserCarStatusNetworkInfo.mBrake = mVehicle->getBrake();
					app->mUserCarStatusNetworkInfo.mSideSpeed = mVehicle->getSideSpeed();
					app->mUserCarStatusNetworkInfo.mNitroOpened = 0;

					if (getVehicle()->getNitroOn())
					{
						app->mUserCarStatusNetworkInfo.mNitroOpened = 1;
					}
					if (getVehicle()->getNitroExtOn())
					{
						app->mUserCarStatusNetworkInfo.mNitroOpened = 2;
					}
					app->userCarStatusDataReady = 1;
				}
			}





			// motor sound
			float enginepitch = calculateEnginePitch();

			engine::getInstance()->mSoundManager->changePitch(3, enginepitch);

			if (getVehicle()->getDirty())
				return;

			int index, lane;


			bool result = app->mTerrain->getCurrentTrackPointIndex(mPreviousTrackIndex, vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), &index, &lane );

			//getVehicle()->mOnPenaltyArea = true;

			//LOGE("xyz: %f %f %f", mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);

			if (result)
			{
				if (mPreviousTrackIndex != index || mPreviousLane != lane)
				{
					updateLapInfo(index, mPreviousTrackIndex);

					mPreviousTrackIndex = index;
					mPreviousLane = lane;

					/*if (mPreviousLane == -1 || mPreviousLane == -2)
						mVehicle->mOnReverseLane = true;
					else
						mVehicle->mOnReverseLane = false;*/
				}

				/*if (mPreviousLane == 1 || mPreviousLane == 2 || mPreviousLane == -1 || mPreviousLane == -2)
					getVehicle()->mOnPenaltyArea = false;*/

#ifdef TEST_SIGNLE_AI
				app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, AI_RACE_CAR, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]),mPreviousPos);
#else
				app->mTerrain->registerCar(mPreviousTrackIndex, mPreviousLane, mCarType, mVehicle->getForwardSpeed(), vec3(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]), mPreviousPos);
				mPreviousPos.set(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);
#endif

				if (mPreviousLane == 0)
					mBadLaneCounter ++;
				else
					mBadLaneCounter = 0;


				vec3 cd = mVehicle->getDirection();
				vec3 direction = app->mTerrain->getTrackPoint(mPreviousTrackIndex).mDirection;


				direction.normalize();
				cd.normalize();

				float cosVal = direction * cd;

				if (cosVal < - 0.3)
				{
					mOnWrongWay = true;
					mReverseDirectionTimer += dt;
				}
				else
				{
					mOnWrongWay = false;
					mReverseDirectionTimer = 0.0f;
				}

				//getVehicle()->mRoadVsAngle = cosVal;

			}
			else
			{
				mBadLaneCounter ++;
				//mVehicle->mOnReverseLane = false;
			}
		}

	}

	mPreviousStatus = app->mCurrentStatus;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float userCar::calculateEnginePitch()
{

	float rolanty = 0.7f;
	float rpmaddon = 0.0f;

	float maxSpeed = getVehicle()->getMaxSpeed();
	float currentSpeed = getVehicle()->getForwardSpeed();


	if (currentSpeed <= maxSpeed)
	{
		float ratio = currentSpeed / maxSpeed;

		float factorbolen = 1.0f;
		if (ratio < 0.3f)
		{
			ratio = currentSpeed / (maxSpeed * 0.3f);
		}
		else if (ratio < 0.58f)
		{
			ratio = (currentSpeed - (maxSpeed * 0.3f)) / (maxSpeed * 0.28f);
		}
		else if (ratio < 0.81f)
		{
			ratio = (currentSpeed - (maxSpeed * 0.58f)) / (maxSpeed * 0.23f);
		}
		else
		{
			ratio = (currentSpeed - (maxSpeed * 0.81f)) / (maxSpeed * 0.19f);
			factorbolen = 1.5f;
		}


		float freezerpm = 0.2f;
		ratio -= freezerpm;

		ratio *= (1.0f / (1.0f - freezerpm));
		if (ratio < 0.0)
			ratio = 0.0f;

		rpmaddon = ratio * (0.6f / factorbolen);
		//rpmaddon = ratio * (0.45f / factorbolen); // yeni ses
	}
	else
	{
		float ratio = currentSpeed - maxSpeed;
		ratio = ratio / (getVehicle()->getMaxNitro() * 2.0f);

		rpmaddon = 0.4f + ratio * 0.2f;
		//rpmaddon = 0.3f + ratio * 0.2f; // yeni ses
	}

	return rolanty + rpmaddon;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::load(int carIndex)
{
	mCarModel = (CAR_MODEL)carIndex;
	carFactory::createCar(mCarModel, this);

	mVehicle->setFrontLeftTireType(TIRE_TYPE_USER_FRONT_LEFT);
	mVehicle->setRearLeftTireType(TIRE_TYPE_USER_REAR_LEFT);
	mVehicle->setFrontRightTireType(TIRE_TYPE_USER_FRONT_RIGHT);
	mVehicle->setRearRightTireType(TIRE_TYPE_USER_REAR_RIGHT);

	getVehicle()->mUserCar = true;
	getVehicle()->setMass(2250.0f);

	if (carIndex == LOTUS_EVORA_GX ||
		carIndex == BMW_i8 ||
		carIndex == RANGE_ROVER)
	{
		getVehicle()->setMaxRPM(4800);
	}
	else
	{
		getVehicle()->setMaxRPM(5750);
	}

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int colorIndex = app->mProfile->mCarInfos[(int)mCarModel].mSelectedColorIndex;
	int neonColorIndex = app->mProfile->mCarInfos[(int)mCarModel].mSelectedNeonColorIndex;
	app->mCarColors->getColor(app->mProfile->mCarInfos[(int)mCarModel].mColorIndices[colorIndex], &mR, &mG, &mB);

	setColor(mR, mG, mB);

	getCarGraphics()->setNeonColor( app->mCarColors->getNeonColor(neonColorIndex));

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
		
		getCarGraphics()->mRightWheelDustEmitter->setParent(getCarGraphics()->mWheelModels[3]);
		getCarGraphics()->mRightWheelDustEmitter->setOffsetPos(vec3(0,-radius,0));
		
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
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::setColor(int R, int G, int B)
{
	mR = R;
	mG = G;
	mB = B;

	int type = getCarModel();

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	int colorIndex = app->mCarColors->getIndex(mR, mG, mB);

	for (int i= 0; i < 8 ;i++)
	{
		if (app->mProfile->mCarInfos[(int)mCarModel].mColorIndices[i] == colorIndex)
		{
			app->mProfile->mCarInfos[type].mSelectedColorIndex = i;
			break;
		}
	}
	

	getCarGraphics()->mColor.set(float(mR) / 16.0, float(mG) / 16.0, float(mB) / 16.0, 0.5);

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::getColor(int *R, int *G, int *B)
{
	(*R) = mR;
	(*G) = mG;
	(*B) = mB;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool userCar::nextCar()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (app->mProfile->getCarOrder((int)mCarModel) < (int)MAX_MODEL_NUMBER - 1)
	{
		int m = app->mProfile->getCarOrder((int)mCarModel);
		m++;
		mCarModel = (CAR_MODEL)app->mProfile->getCarIndex(m);
		dirty = true;
		return true;
	}
	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::firstCar()
{
	mCarModel = (CAR_MODEL)0;
	dirty = true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool userCar::previousCar()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mProfile->getCarOrder((int)mCarModel) >= 1)
	{
		int m = app->mProfile->getCarOrder((int)mCarModel);
		m--;
		mCarModel = (CAR_MODEL)app->mProfile->getCarIndex(m);
		dirty = true;
		return true;
	}
	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void userCar::getDrivingAttributes()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int ind = getCarModel();

	float upgradedSpeed = (((float)app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints / 10.0f)) * (float)SPEED_PER_LEVEL;

	float upgradedAcc = (((float)app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints / 10.0f)) * (float)ACC_PER_LEVEL;

	float upgradedHand = (((float)app->mProfile->mCarInfos[ind].mHandlingUpgradePoints / 10.0f)) * (float)HAND_PER_LEVEL;

	float upgradedNitro = (((float)app->mProfile->mCarInfos[ind].mNitroUpgradePoints / 10.0f)) * (float)NITRO_PER_LEVEL;

	mVehicle->setMaxSpeed(carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + upgradedSpeed);

	mVehicle->setAcceleration(carFactory::getBaseAcceleration((CAR_MODEL)ind) - upgradedAcc);

	mVehicle->setHandling(carFactory::getBaseHandling((CAR_MODEL)ind) + upgradedHand);

	mVehicle->setMaxNitro(carFactory::getBaseNitro((CAR_MODEL)ind) + upgradedNitro);


}


