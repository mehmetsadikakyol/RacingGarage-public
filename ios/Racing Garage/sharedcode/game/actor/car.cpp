#include "carFactory.h"
#include "car.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/Graphics/renderReport.h"
#include "../../msA/Graphics/shaderDB.h"
#include "../../msA/util/mathUtil.h"
#include "../UltimateRaceApp.h"
#include "../careerFactory.h"

#include <sstream>

extern int gScreenShotMode;

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
car::car()
{
	mCarGraphics = new carGraphics;

	mNotMovingTimer = 0;
	mIndexNotFoundCounter = 0;
	mCrashDetectCounter = 0;

	mWillBePooled = false;

	mFakeUserCar = false;

	mSelectorEnable = false;

	mNetworkSpeed = 0.0f;

	avatarTexture = NULL;
	mNetworkOrder = 0;
	mAvatarTextureBufferSize = 0;
	mAvatarTextureBuffer = NULL;  

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
car::~car()
{


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::updateLapInfo(int trackIndex, int preTrackIndex)
{
	if (trackIndex != preTrackIndex)
	{
		if (trackIndex > preTrackIndex)
		{
			UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
			int totalTrackCount = app->mGameModeManager->mLapTrackCount;
			
			mFinishedTrackCount ++;

			if ((trackIndex % totalTrackCount) == 1 && mFinishedTrackCount > (totalTrackCount * 75) / 100) 
			{
				mFinishedLapCount ++;
				mFinishedTrackCount = 0;
			}
		}
		else
		{
			mFinishedTrackCount --;
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
CAR_TYPE car::getCarType()
{
	return mCarType;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool car::detectCrash()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (app->mPhyPaused)
		return false;

	float sinYatma = 0.9f;

	float pitchV = getVehicle()->mActorTransform.forward().y;
	float rollV = getVehicle()->mActorTransform.right().y;


	if ((mathUtil::abs(pitchV) > sinYatma || mathUtil::abs(rollV) > sinYatma) && !app->mGameModeManager->getCrashView())
	{
		if (mCarType == USER_CAR)
			LOGE("crush pitch roll: %f %f", pitchV, rollV);
		return true;
	}

	else if (getVehicle()->mCrushed && !app->mGameModeManager->getCrashView())
	{

		if (mCrashDetectCounter == 0)
		{
			if (mCarType == USER_CAR)
				LOGE("crush started");
			mCrashTimer = 0.0f;
			mAvarageDetectCrashSpeed = 0.0f;			
		}

		mAvarageDetectCrashSpeed += mVehicle->getForwardSpeed();
		mCrashTimer += renderer::getInstance()->mDeltaTime;
		mCrashDetectCounter ++;


		if (mCrashTimer > 0.12f && mCrashDetectCounter > 1)
		{
			mAvarageDetectCrashSpeed /= (float)mCrashDetectCounter;

			if (mAvarageDetectCrashSpeed > mPreSpeed * 0.64) //eger cok kaza oluyor elestirisi olursa 0.55'e kadar gevsetebiliriz
			{
				if (mCarType == USER_CAR)
					LOGE("crush ignored: %f %f", mPreSpeed, mAvarageDetectCrashSpeed);

				getVehicle()->mCrushed = false;
				mCrashDetectCounter = 0;
				mPreSpeed = mVehicle->getForwardSpeed();
				return false;
			}
			else
			{
				if (mCarType == USER_CAR)
					LOGE("crush speed: %f %f", mPreSpeed, mAvarageDetectCrashSpeed);
				return true;
			}
		}
	}
	else
	{
		mPreSpeed = mVehicle->getForwardSpeed();
		mCrashDetectCounter = 0;
	}

	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::repool(int trackIndex, int lane)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	matrix mat = app->mCarPooler->getPoolTransform(mPreviousTrackIndex, 0.5, lane, false);

	getVehicle()->setTransform(mat);

	mNotMovingTimer = 0.0f;
	mIndexNotFoundCounter = 0;
	getVehicle()->mPhyDisabledTime = 3.0;
	getVehicle()->mCrushed = false;
	mCrashDetectCounter = 0;
	mThrottleTimer = 0.0f;

	clearEffects();
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::clearEffects()
{
	if (mCarGraphics->mLeftWheelDustEmitter != NULL)
	{
		mCarGraphics->mLeftWheelDustEmitter->resetParentPos();
		mCarGraphics->mRightWheelDustEmitter->resetParentPos();
	}

	if (mCarGraphics->mLeftBackSparkEmitter != NULL)
	{
		mCarGraphics->mLeftBackSparkEmitter->resetParentPos();
		mCarGraphics->mRightBackSparkEmitter->resetParentPos();
		mCarGraphics->mLeftFrontSparkEmitter->resetParentPos();
		mCarGraphics->mRightFrontSparkEmitter->resetParentPos();
	}

	mVehicle->mContactPoints.clear();
	mVehicle->setNitroOn(false);
	mVehicle->setNitroExtOn(false);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::addToPhy()
{
	engine::getInstance()->mPhysics->addVehicle(mVehicle);
	mNotMovingTimer = 0;
	mIndexNotFoundCounter = 0;

	getVehicle()->mPhyDisabledTime = 0.0f;

	mThrottleTimer = 0.0f;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::updateCamera()
{
	if (mVehicle->getDirty())
		return;


	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	vec3 camnoise;
	camnoise.set(0,0,0);

	vec3 dir = mVehicle->getDirection();
	
	
	dir.y = 0;
	dir.normalize();

	
	
	if (app->mGameModeManager->getCrashView())
	{		
		vec3 side = mVehicle->getSide();
		side.y = 0;
		side.normalize();
		dir = side;
	}

	vec3 position, target;

	if (!app->mGameModeManager->mRaceStarted && app->mGameModeManager->mPhyPauseTimer < 2.4)
	{
		if (app->mGameModeManager->mPhyPauseTimer >= 1.2)
		{
			vec3 dir = mVehicle->getDirection();
			dir.y = 0;
			dir.normalize();

			vec3 side = mVehicle->getSide();
			side.y = 0;
			side.normalize();

			side = side * (app->mGameModeManager->mPhyPauseTimer - 1.8);
			
			target.set(mVehicle->mActorTransform.m[12] , mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);

			
			position = target + dir * 6.0 + side * 6.0 ;
			position.y += 2.5f;

			engine::getInstance()->mRenderer->mScene->getCamera()->look(position.x , position.y, position.z ,
			target.x , target.y, target.z,
			0, 1, 0);
		}
		else
		{
			vec3 side = mVehicle->getSide();
			side.y = 0;
			side.normalize();

			vec3 dir = mVehicle->getDirection();
			dir.y = 0;
			dir.normalize();


			dir = dir * (app->mGameModeManager->mPhyPauseTimer - 0.6);

			target.set(mVehicle->mActorTransform.m[12] , mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);

			
			position = target - side * 4.0 - dir * 2.0f;
			position.y += 0.75;
			target.y += 0.5;

			engine::getInstance()->mRenderer->mScene->getCamera()->look(position.x , position.y, position.z ,
			target.x , target.y, target.z,
			0, 1, 0);
		}
		return;
	}

#ifdef SCREEN_SHOT_MODE
	if (gScreenShotMode == 1)
	{
		// for icon
		//target.set(mVehicle->mActorTransform.m[12] + 0.5 , mVehicle->mActorTransform.m[13] + 0.65, mVehicle->mActorTransform.m[14] + 0.8 );
		// for featured image
		target.set(mVehicle->mActorTransform.m[12] + 0.5 , mVehicle->mActorTransform.m[13] + 0.65, mVehicle->mActorTransform.m[14] + 0.4 );


		position = target - vec3(-0.7,-0.2,0.1) * 6.5;	
		//position = target - vec3(0.7,-0.25,0.1) * 14.5;	

		mCamPos = position;
		mCamTarget = target;

		engine::getInstance()->mRenderer->mScene->getCamera()->look(mCamPos.x , mCamPos.y, mCamPos.z + 1.8,
			mCamTarget.x, mCamTarget.y, mCamTarget.z,
			0, 1, 0);
		return;
	}
	if (gScreenShotMode == 5)
	{
		// for icon
		//target.set(mVehicle->mActorTransform.m[12] + 0.5 , mVehicle->mActorTransform.m[13] + 0.65, mVehicle->mActorTransform.m[14] + 0.8 );
		// for featured image
		target.set(mVehicle->mActorTransform.m[12] - 3.0 , mVehicle->mActorTransform.m[13] + 1.5, mVehicle->mActorTransform.m[14] + 0.1 );


		position = target - vec3(1.4,-0.7,0.4) * 3.4;	
		//position = target - vec3(0.7,-0.25,0.1) * 14.5;	

		mCamPos = position;
		mCamTarget = target;

		engine::getInstance()->mRenderer->mScene->getCamera()->look(mCamPos.x + 0.8 , mCamPos.y, mCamPos.z + 0.99 - 0.65 - 0.36,
			mCamTarget.x + 0.8 , mCamTarget.y - 0.2, mCamTarget.z- 0.65 - 0.1 - 0.36 ,
			0, 1, 0);
		return;
	}

	if (gScreenShotMode == 4)
	{
		target.set(mVehicle->mActorTransform.m[12] + 0.5 , mVehicle->mActorTransform.m[13] + 0.65, mVehicle->mActorTransform.m[14] + 0.8 );


		position = target - vec3(0.3,-0.4,-1.7) * 6.0;	
		//position = target - vec3(0.7,-0.25,0.1) * 14.5;	

		mCamPos = position;
		mCamTarget = target;

		engine::getInstance()->mRenderer->mScene->getCamera()->look(mCamPos.x , mCamPos.y, mCamPos.z + 1.8,
			mCamTarget.x + 5.0, mCamTarget.y, mCamTarget.z,
			0, 1, 0);
		return;
	}


#endif

    float bigCar = 0.0f;
    if (mCarModel == RANGE_ROVER)
    {
        bigCar = 1.6f;
    }
    else if (mCarModel == FORD_MUSTANG)
    {
        bigCar = 0.9f;
    }
    
    if (app->mProfile->mViewType == 0)
	{	
		

		float frontPointOffset = 2.0f;
		float watchdistanceFromCarCenter = 5.6;

		target.set(mVehicle->mActorTransform.m[12] + dir.x * frontPointOffset, mVehicle->mActorTransform.m[13] + 1.85, mVehicle->mActorTransform.m[14] + dir.z * frontPointOffset);

	
		position = target - dir * (watchdistanceFromCarCenter + frontPointOffset + (mVehicle->getCurrentNitroSpeed() / mVehicle->getMaxNitro()) * 1.5f);		
		
		
		
	
		if (app->mGameModeManager->getCrashView())
			position = mathUtil::dampVec3(mCamPos, position, engine::getInstance()->mRenderer->mDeltaTime * 1.0);
		else if (app->mPhyPaused)
			position = mathUtil::dampVec3(mCamPos, position, engine::getInstance()->mRenderer->mDeltaTime * 0.125);
		else
			position = mathUtil::dampVec3(mCamPos, position, engine::getInstance()->mRenderer->mDeltaTime * 0.125);

		vec3 dif = target - position;
		dif.normalize();

		if (app->mPhyPaused)
		{			
			position = target - dif * (watchdistanceFromCarCenter + frontPointOffset + (3.0 - app->mGameModeManager->mPhyPauseTimer) * 8.0f);
		}
		else if (app->mGameModeManager->getCrashView())
		{
			position = target - dif * (watchdistanceFromCarCenter + frontPointOffset + 5.0 *  app->mGameModeManager->mCrashViewTimer);
		}
		else
		{
		
			position = target - dif * (watchdistanceFromCarCenter + frontPointOffset + (mVehicle->getCurrentNitroSpeed() / mVehicle->getMaxNitro()) * 1.5f);			

			float factor = mVehicle->getForwardSpeed() / mVehicle->getMaxSpeed();
			float nitrofactor = (mVehicle->getCurrentNitroSpeed() / mVehicle->getMaxNitro()) * 0.5f;
			if (nitrofactor > 0.6)
				nitrofactor = 0.6f;

			factor *= nitrofactor;

			factor *= 0.9f;

			camnoise.x = ((float)(rand() % 100) / 2000.0f) * factor ;
			camnoise.y = ((float)(rand() % 100) / 2000.0f) * factor ;
			camnoise.z = ((float)(rand() % 100) / 2000.0f) * factor ;
		}
		mCamPos = position;
		mCamTarget = target;

		vec3 up(0, 1, 0);
#ifndef IS_PC
		// tilt
		if (app->mCurrentCareerLevel != 0 && app->mProfile->mControlType == 0 && !app->mPaused && !app->mPhyPaused && !app->mTutorialPaused)
		{
			vec3 difC(mCamTarget.x - mCamPos.x, 0.0f, mCamTarget.z - mCamPos.z);
			vec3 side(difC.z, 0.0, -difC.x);
			side.normalize();


			float angle = engine::getInstance()->mTouchManager->mSmoothSensorY;


			float emptysteerthreshold = 0.002f;

			if (mathUtil::abs(angle) <= emptysteerthreshold)
				angle = 0.0f;
			else if (angle > emptysteerthreshold)
				angle -= emptysteerthreshold;
			else if (angle < -emptysteerthreshold)
				angle += emptysteerthreshold;

			if (angle > 0.5)
				angle = 0.5;
			if (angle < -0.5)
				angle = -0.5;

			angle *= 0.57;

			vec3 rvector(angle, 1.0 - mathUtil::abs(angle), 0.0 );
			rvector.normalize();

			up.set(rvector.x * side.x, rvector.y, rvector.x *  side.z );
		}
#endif
		engine::getInstance()->mRenderer->mScene->getCamera()->look(mCamPos.x + camnoise.x, mCamPos.y - 0.05f + camnoise.y + bigCar  * 0.2, mCamPos.z + camnoise.z,
				mCamTarget.x, mCamTarget.y + bigCar  * 0.2, mCamTarget.z,
				up.x, up.y, up.z);

		
	}
	else if (app->mProfile->mViewType == 1)
	{
		



		target.set(mVehicle->mActorTransform.m[12] + dir.x * 2.3, mVehicle->mActorTransform.m[13] + 1.25 + 0.3f * bigCar, mVehicle->mActorTransform.m[14] + dir.z * 2.3);
		


		position = target - dir * (13.05 + (mVehicle->getCurrentNitroSpeed() / mVehicle->getMaxNitro()) * 2.0f);

		if (app->mGameModeManager->getCrashView())
			position = mathUtil::dampVec3(mCamPos, position, engine::getInstance()->mRenderer->mDeltaTime * 1.0);
		else if (app->mPhyPaused)
			position = mathUtil::dampVec3(mCamPos, position, engine::getInstance()->mRenderer->mDeltaTime * 0.125);
		else
			position = mathUtil::dampVec3(mCamPos, position, engine::getInstance()->mRenderer->mDeltaTime * 0.125);

		vec3 dif = target - position;
		dif.normalize();

		if (app->mPhyPaused)
		{			
			position = target - dir * (2.0 + (3.0 - app->mGameModeManager->mPhyPauseTimer) * 4.0f);		
			position.y = position.y + (3.0 - app->mGameModeManager->mPhyPauseTimer) / 3.0f;
		}
		else if (app->mGameModeManager->getCrashView())
		{
			position = target - dif * (14.0f);
		}
		else
		{

			position = target - dir * (2.0);

			float factor = mVehicle->getForwardSpeed() / mVehicle->getMaxSpeed();
			float nitrofactor = (mVehicle->getCurrentNitroSpeed() / mVehicle->getMaxNitro()) * 0.5f;
			if (nitrofactor > 0.6)
				nitrofactor = 0.6f;

			factor *= nitrofactor;

			factor *= 0.9f;

			camnoise.x = ((float)(rand() % 100) / 2000.0f) * factor ;
			camnoise.y = ((float)(rand() % 100) / 2000.0f) * factor ;
			camnoise.z = ((float)(rand() % 100) / 2000.0f) * factor ;
		}
		mCamPos = position;
		mCamTarget = target;

	
		float posy = mCamPos.y + camnoise.y * 0.3 + 0.1;
		if (posy < 0.5)
			posy = 0.5;
		engine::getInstance()->mRenderer->mScene->getCamera()->look(mCamPos.x + camnoise.x * 0.3, posy, mCamPos.z + camnoise.z * 0.3,
									mCamTarget.x, mCamTarget.y, mCamTarget.z,
									0, 1, 0);
		
	}
	
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::onSurfaceCreated()
{
	if ( getCarGraphics()->mKasaMesh != NULL)
	{
		getCarGraphics()->mKasaMesh->mProgram = carFactory::getMetalicProgram()->mProgramId;
		getCarGraphics()->uColor->getVariableFromProgram("uColor", carFactory::getMetalicProgram());
		getCarGraphics()->uNeonColor->getVariableFromProgram("uNeonColor", carFactory::getMetalicProgram());
		getCarGraphics()->uNeonHeightEpsilon->getVariableFromProgram("uNeonHeightEpsilon", carFactory::getMetalicProgram());		
		getCarGraphics()->gEyePosUniformMetalic->getVariableFromProgram("uEyePos", carFactory::getMetalicProgram());
		getCarGraphics()->uLightMapCoords->getVariableFromProgram("uLightMapCoords", carFactory::getMetalicProgram());
	}
	if ( getCarGraphics()->mStopMesh != NULL)
	{
		getCarGraphics()->mStopMesh->mProgram = carFactory::getLampProgram()->mProgramId;
		getCarGraphics()->uOpenLamp->getVariableFromProgram("uOpenLamp", carFactory::getLampProgram());
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
Vehicle* car::getVehicle()
{
	return mVehicle;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::setVehicle(Vehicle* vhcl)
{
	mVehicle = vhcl;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
carGraphics* car::getCarGraphics()
{
	return mCarGraphics;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::setCarModel(CAR_MODEL type)
{
	mCarModel = type;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
CAR_MODEL car::getCarModel()
{
	return mCarModel;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::render()
{
	//if (mVehicle->getDirty())
		//return;

	

	if (mVehicle->mPhyDisabledTime > 0.001)
	{
		int iTime = mVehicle->mPhyDisabledTime;
		float time = iTime;

		float delta = mVehicle->mPhyDisabledTime - time;

		if ((delta > 0.2 && delta < 0.3) || (delta > 0.7 && delta < 0.8))
		{
			// for spark emitter update
			mCarGraphics->mCarModel->setTransform(mVehicle->mChassisTransform);

			// for dust emitter update
			for (int i = 0; i < 4; i++)
			{
				mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mVehicle->mWheelTransforms[i]);				
			}

			return;
		}
	}

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
	{

	}
	else
	{
		mCarGraphics->mCarModel->setTransform(mVehicle->mChassisTransform);
	}


	renderReport report;

	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();
	vec3 lightDir = engine::getInstance()->mRenderer->mScene->mLightDirection;
	float ambient = engine::getInstance()->mRenderer->mScene->mAmbient;
	vec3 lightColor = renderer::getInstance()->mScene->mLightColor;
	if (app->mGameModeManager->mDayNight == 1 && app->mCurrentStatus != UltimateRaceApp::MenuStatus)
	{
		lightColor.set(0.85,0.85,0.85);
		ambient = 0.62;
	}

	bool renderselector = false;

	for (int i = 0; i < mCarGraphics->mCarModel->getNumberOfMeshes(); i++)
	{
		bool culled = false;
		if (mCarGraphics->mCarModel->getMesh(i)->getStaticFlag())
		{
			if (!cam->isInView(mCarGraphics->mCarModel->getMesh(i)->mBoundingBox))
				culled = true;
		}
		else
		{
			if (!cam->isInView(mCarGraphics->mCarModel->getMesh(i)->mBoundingBox, mCarGraphics->mCarModel->getMesh(i)->getGlobalTransform()))
				culled = true;
		}


		if (mCarGraphics->mCarModel->mCullDisabled || !culled)
		{

			if (mCarGraphics->mCarModel->getMesh(i) == mCarGraphics->mKasaMesh)
			{
				shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);

				getCarGraphics()->mKasaMesh->activateProgram();

				getCarGraphics()->gEyePosUniformMetalic->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));

				vec4 lmcoords = app->mTerrain->getLightMapCoords();
				getCarGraphics()->uLightMapCoords->setValue(lmcoords);

				float colorAdd = 0.05f;
				if (getCarGraphics()->mColor.x + getCarGraphics()->mColor.y + getCarGraphics()->mColor.z >= 2.97)
				{
					colorAdd = 0.0f;
				}
				
				if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				{
					colorAdd = 0.0f;

					getCarGraphics()->uColor->setValue(vec4(getCarGraphics()->mColor.x + colorAdd, getCarGraphics()->mColor.y + colorAdd, getCarGraphics()->mColor.z + colorAdd, 0.0f));

					getCarGraphics()->mKasaMesh->activateTexture(1, carFactory::getEmptyTexture()->getTextureID(), false);
					
					getCarGraphics()->mKasaMesh->activateTexture(2, engine::getInstance()->mRenderer->mScene->mSkyBox->mInteriorTextureID, true);

				}
				else
				{
					getCarGraphics()->uColor->setValue(vec4(getCarGraphics()->mColor.x + colorAdd, getCarGraphics()->mColor.y + colorAdd, getCarGraphics()->mColor.z + colorAdd, 0.125f));

					
					getCarGraphics()->mKasaMesh->activateTexture(1, app->mTerrain->getLightMapTexture()->getTextureID(), false);

					//getCarGraphics()->mKasaMesh->activateTexture(2, engine::getInstance()->mRenderer->mScene->mSkyBox->mTextureID, true); //TODO : too many explosures
					getCarGraphics()->mKasaMesh->activateTexture(2, engine::getInstance()->mRenderer->mScene->mSkyBox->mOuterTextureID, true);


				}
			
				float baseH = getCarGraphics()->mKasaMesh->mBoundingBox.mPosition.y - getCarGraphics()->mKasaMesh->mBoundingBox.mHeight * 0.5;
				if (mCarModel == FORD_MUSTANG)
				{
					baseH += 0.15;
				}
				getCarGraphics()->uNeonHeightEpsilon->setValue(baseH * 1.75f + 0.2f);

				if ((app->mGameModeManager->mDayNight == 0 && app->mCurrentStatus != UltimateRaceApp::MenuStatus) || mCarType == AI_TRAFFIC_CAR)
				{
					getCarGraphics()->uNeonColor->setValue(vec4(0.0,0.0,0.0, 0.0f));
				}
				else
				{
					if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
					{
						getCarGraphics()->uNeonColor->setValue(vec4(getCarGraphics()->getNeonColor().x, getCarGraphics()->getNeonColor().y, getCarGraphics()->getNeonColor().z, 0.35));
					}
					else
					{
						getCarGraphics()->uNeonColor->setValue(getCarGraphics()->getNeonColor());
					}
					
				}
				
				
				

				mCarGraphics->mCarModel->getMesh(i)->render(cam, lightDir, ambient, lightColor);

				getCarGraphics()->mKasaMesh->deactivateTexture(1, false);

				getCarGraphics()->mKasaMesh->deactivateTexture(2, true);

				shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);

			}
			else if (mCarGraphics->mCarModel->getMesh(i) == mCarGraphics->mStopMesh)
			{
				getCarGraphics()->mStopMesh->activateProgram();
				bool lampopen = false;

				if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				{
					getCarGraphics()->uOpenLamp->setValue(1.0f);					
					lampopen = true;
				}
				else if (getVehicle()->getBrake() > 0.5)
				{
					getCarGraphics()->uOpenLamp->setValue(1.0f);
					lampopen = true;
				}
				else
				{
					getCarGraphics()->uOpenLamp->setValue(0.0f);
				}

#ifdef SCREEN_SHOT_MODE
				if (gScreenShotMode == 5)
				{
					getCarGraphics()->uOpenLamp->setValue(1.0f);	
					lampopen = true;
				}
#endif
				vec3 lcol = lightColor;
				if (lampopen == true)
				{
					lcol.set(0.75, 0.75, 0.75);
				}

				mCarGraphics->mCarModel->getMesh(i)->render(cam, lightDir, ambient, lcol);
			}
			else if (mCarGraphics->mCarModel->getMesh(i) == mCarGraphics->mFarMesh)
			{
				getCarGraphics()->mFarMesh->activateProgram();

				
				bool lampopen = false;
				if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				{
					getCarGraphics()->uOpenLamp->setValue(1.0f);
					lampopen = true;
				}
				else if (mSelectorEnable)
				{
					int iTime = app->mGameModeManager->mRaceTimer;
					float time = iTime;

					float delta = app->mGameModeManager->mRaceTimer - time;

					int fart = delta * 6.001f;
					fart = fart % 2;
					if (fart == 1)
					{
						getCarGraphics()->uOpenLamp->setValue(1.0f);
						if(!app->mGameModeManager->getCrashView())
							renderselector = true;						
						lampopen = true;
					}
					else
						getCarGraphics()->uOpenLamp->setValue(0.0f);
				}
				else
				{
					getCarGraphics()->uOpenLamp->setValue(1.0f);
					lampopen = true;
				}


				vec3 lcol = lightColor;
				if (lampopen == true)
				{
					lcol.set(0.6, 0.6, 0.6);
				}
				

				mCarGraphics->mCarModel->getMesh(i)->render(cam, lightDir, ambient, lcol);

				
			}
			else if (mCarGraphics->mCarModel->getMesh(i) == mCarGraphics->mPlakaMesh)
			{
				if (mCarType == USER_CAR)
				{
					shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);

					getCarGraphics()->mPlakaMesh->activateProgram();

					getCarGraphics()->mPlakaMesh->activateTexture(0, carFactory::getPlateTexture(), false);

					mCarGraphics->mCarModel->getMesh(i)->render(cam, lightDir, ambient, lightColor);

					getCarGraphics()->mPlakaMesh->deactivateTexture(0, false);

					shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
				}
			}
			else
			{
				mCarGraphics->mCarModel->getMesh(i)->render(cam, lightDir, ambient, lightColor);
			}

			report.mMeshCount ++;
			if (mCarGraphics->mCarModel->getMesh(i)->mIndexed)
				report.mTriangleCount += mCarGraphics->mCarModel->getMesh(i)->getNumberOfFaces();
			else
				report.mTriangleCount += mCarGraphics->mCarModel->getMesh(i)->getNumberOfVertices() / 3;
		}

	}
	addReport(report);

	if (renderselector)
	{
		renderHeadLightEffect();
	}


	if (mCarType == MULTI_PLAYER_CAR)
	{
		for (int i = 0; i < 4; i++)
		{
			matrix tyreRot;
			mNetworkTyreRot -= mNetworkSpeed / 0.35f;
			tyreRot.rotateX(mNetworkTyreRot);

			matrix mat;

			mat.m[12] = mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)i).x;
			mat.m[13] = mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)i).y;
			mat.m[14] = mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)i).z;
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mCarGraphics->mCarModel->getTransform() * mat * tyreRot);
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, lightColor);
		}
	}
	else if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
	{
		for (int i = 0; i < 4; i++)
		{
			matrix mat;
			mat.m[12] = mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)i).x;
			mat.m[13] = mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)i).y;
			mat.m[14] = mVehicle->getWheelOffset((Vehicle::WheelIndexEnum)i).z;
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mCarGraphics->mCarModel->getTransform() * mat);
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, lightColor);
		}
	}

	else
	{
		for (int i = 0; i < 4; i++)
		{
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mVehicle->mWheelTransforms[i]);
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->render(engine::getInstance()->mRenderer->mScene->getCamera(), engine::getInstance()->mRenderer->mScene->mLightDirection, engine::getInstance()->mRenderer->mScene->mAmbient, lightColor);
		}
	}



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderHeadLightEffect()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();

	float carL = mCarGraphics->mKasaMesh->mBoundingBox.mLength * 0.5 - 0.1;
	float carW = mCarGraphics->mKasaMesh->mBoundingBox.mWidth * 0.5 - 0.4;
	float carH = 0.75f;

	/*FORD_TRANSIT_CONNECT				= 19,
		VW_GOLF								= 20,
		PIAGGIO_PORTER						= 21,
		MAX_TOTAL_MODEL_NUMBER	 			= 22,*/
	if (mCarModel == PIAGGIO_PORTER)
	{
		carH += 0.4f;
		carL += 0.05f;
	}
	if (mCarModel == VW_GOLF)
	{		
		carL += 0.05f;
	}

	for (int i = 0; i < 2; i++)	
	{
		if ( i == 1)
			carL += 0.025f;

		vec3 pos(mVehicle->mActorTransform.m[12], mVehicle->mActorTransform.m[13], mVehicle->mActorTransform.m[14]);
		
		float scale = 1.0f;

		vec3 dir = mVehicle->getDirection();
		vec3 side = mVehicle->getSide();
		vec3 up(0,1,0);
		
		
		pos = pos + dir * carL;
		if (i == 0)
			pos = pos + side * carW;
		else 
			pos = pos - side * carW;
		pos.y += carH;
		
		vec3 point1 = pos - side * scale - up * scale;
		vec3 point2 = pos - side * scale + up * scale;
		vec3 point3 = pos + side * scale + up * scale;
		vec3 point4 = pos + side * scale - up * scale;

		
		carFactory::getHeadLightEffect()->setPoint(0, point1);
		carFactory::getHeadLightEffect()->setPoint(1, point2);
		carFactory::getHeadLightEffect()->setPoint(2, point3);
		carFactory::getHeadLightEffect()->setPoint(3, point4);


		carFactory::getHeadLightEffect()->render(cam);


	}


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderNeon()
{
	#ifdef SCREEN_SHOT_MODE
	if (gScreenShotMode == 5)
		return;
#endif
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();

	{
		for (int i = 0; i < 4; i++)
		{

			float carW = mCarGraphics->mKasaMesh->mBoundingBox.mWidth;
			float carL = mCarGraphics->mKasaMesh->mBoundingBox.mLength;

			vec4 point1, point2, point3, point4;
			if (i == 0) // sag
			{
				point1.set(carW * 0.5 - 0.95, 0.0f, -carL * 0.5 + 0.25, 0.0);
				point2.set(carW * 0.5 - 0.95, 0.0f, carL * 0.5 - 0.15, 0.0);
				point3.set(carW * 0.5 + 0.7, 0.0f, carL * 0.5 - 0.15, 0.0);
				point4.set(carW * 0.5 + 0.7, 0.0f, -carL * 0.5 + 0.25, 0.0);
			}
			else if (i == 1) // sol
			{
				point1.set(-carW * 0.5 + 0.95, 0.0f, -carL * 0.5 + 0.25, 0.0);
				point2.set(-carW * 0.5 + 0.95, 0.0f, carL * 0.5 - 0.15, 0.0);
				point3.set(-carW * 0.5 - 0.7, 0.0f, carL * 0.5 - 0.15, 0.0);
				point4.set(-carW * 0.5 - 0.7, 0.0f, -carL * 0.5 + 0.25, 0.0);

			}
			else if (i == 2) // arka
			{
				point3.set( carW * 0.5 + 0.2, 0.0f, -carL * 0.5 - 0.35, 0.0);
				point4.set(-carW * 0.5 - 0.2, 0.0f, -carL * 0.5 - 0.35, 0.0);
				point1.set(-carW * 0.5 - 0.2, 0.0f, -carL * 0.5 + 1.2, 0.0);				
				point2.set( carW * 0.5 + 0.2, 0.0f, -carL * 0.5 + 1.2, 0.0);
				
				
			}
			else if (i == 3) // on
			{				
				point3.set(-carW * 0.5 - 0.2, 0.0f, carL * 0.5 - 1.15, 0.0);				
				point4.set(carW * 0.5 + 0.2, 0.0f, carL * 0.5 - 1.15, 0.0);
				point1.set(carW * 0.5 + 0.2, 0.0f, carL * 0.5 + 0.4, 0.0);
				point2.set(-carW * 0.5 - 0.2, 0.0f, carL * 0.5 + 0.4, 0.0);

			}


			point1 = mathUtil::transformVec4(point1, mVehicle->mChassisTransform);
			point2 = mathUtil::transformVec4(point2, mVehicle->mChassisTransform);
			point3 = mathUtil::transformVec4(point3, mVehicle->mChassisTransform);
			point4 = mathUtil::transformVec4(point4, mVehicle->mChassisTransform);

			float heightoff = 0.005f;
			if (mCarType == USER_CAR)
			{
				heightoff = 0.01;
			}

			heightoff += (float)i * 0.001f;
			carFactory::getNeonEffect()->setPoint(0, vec3(point1.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point1.z + mVehicle->mChassisTransform.m[14]));
			carFactory::getNeonEffect()->setPoint(1, vec3(point2.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point2.z + mVehicle->mChassisTransform.m[14]));
			carFactory::getNeonEffect()->setPoint(2, vec3(point3.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point3.z + mVehicle->mChassisTransform.m[14]));
			carFactory::getNeonEffect()->setPoint(3, vec3(point4.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point4.z + mVehicle->mChassisTransform.m[14]));

			if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				carFactory::getNeonEffect()->setEffectColor(vec4(getCarGraphics()->getNeonColor().x, getCarGraphics()->getNeonColor().y, getCarGraphics()->getNeonColor().z, 0.65));
			else
				carFactory::getNeonEffect()->setEffectColor(vec4(getCarGraphics()->getNeonColor().x, getCarGraphics()->getNeonColor().y, getCarGraphics()->getNeonColor().z, 1.0));
			

			carFactory::getNeonEffect()->render(cam);
		}



	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderShadow()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();

	{
		float shadowW = mCarGraphics->mKasaMesh->mBoundingBox.mWidth + 0.4;
		float shadowL = mCarGraphics->mKasaMesh->mBoundingBox.mLength + 0.4;
		vec4 point1(-shadowW * 0.5, 0.0f, -shadowL * 0.5, 0.0);
		vec4 point2(-shadowW * 0.5, 0.0f, shadowL * 0.5, 0.0);
		vec4 point3(shadowW * 0.5, 0.0f, shadowL * 0.5, 0.0);
		vec4 point4(shadowW * 0.5, 0.0f, -shadowL * 0.5, 0.0);

		point1 = mathUtil::transformVec4(point1, mVehicle->mChassisTransform);
		point2 = mathUtil::transformVec4(point2, mVehicle->mChassisTransform);
		point3 = mathUtil::transformVec4(point3, mVehicle->mChassisTransform);
		point4 = mathUtil::transformVec4(point4, mVehicle->mChassisTransform);
		
		float heightoff = 0.0f;
		if (mCarType == USER_CAR)
		{
			heightoff = 0.005f;
		}
		carFactory::getShadowEffect()->setPoint(0, vec3(point1.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point1.z + mVehicle->mChassisTransform.m[14]));
		carFactory::getShadowEffect()->setPoint(1, vec3(point2.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point2.z + mVehicle->mChassisTransform.m[14]));
		carFactory::getShadowEffect()->setPoint(2, vec3(point3.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point3.z + mVehicle->mChassisTransform.m[14]));
		carFactory::getShadowEffect()->setPoint(3, vec3(point4.x + mVehicle->mChassisTransform.m[12], app->mTerrain->getRoadHeight() + heightoff, point4.z + mVehicle->mChassisTransform.m[14]));

		
		carFactory::getShadowEffect()->render(cam);
		
		
	}

	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
emitter* car::createSparkEmitter()
{
	emitter* sparkEmitter = new emitter;	
	sparkEmitter->addTexture("assets/textures/spark.png");
	sparkEmitter->setBlendType(BlendType_ONE);
	sparkEmitter->setFragmentShaderSource(shaders::mFragmentShaderSpark);
	sparkEmitter->setDepthWrite(false);


	sparkEmitter->mEffectBillboard->setColor(vec3(1.5, 0.5, 0.15));
	sparkEmitter->mOffsetType = OffsetType_Relative;
	sparkEmitter->mSpeedReducementEnabled = false;
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mPositionNoiseRadius = 0.125f; // dagitim yaricapi
	sparkEmitter->mSpeedNoiseRadius = 0.25f; // hiz bozulmasi
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mScale = 0.375;
	sparkEmitter->mScaleNoiseRadius = 0.25f;
	sparkEmitter->mScaleSpeed = 2.0;
	sparkEmitter->mScaleSpeedNoiseRadius = 1.0f;
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mRotationSpeed = 0.0;
	sparkEmitter->mRotationSpeedNoise = 0.0;
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mParticleCreatePeriod = 0.025f; // her frame 1 tane :)
	sparkEmitter->mParticleCountPerPeriod = 10; // her peiodta ne kadar particle cikacagi
	sparkEmitter->mParticleLifeTime = 0.1f; // bir particlein kac saniye yasayacagi
	sparkEmitter->mLifeTimeNoise = 0.05f;

	return sparkEmitter;
}

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
emitter* car::createDustEmitter()
{
	emitter* dustEmitter = new emitter;	
	dustEmitter->addTexture("assets/textures/dust.bmp");
	dustEmitter->setBlendType(BlendType_INVERSE_ALPHA);
	dustEmitter->setFragmentShaderSource(shaders::mFragmentShaderDust);
	dustEmitter->setDepthWrite(false);


	dustEmitter->mEffectBillboard->setColor(vec3(0.32, 0.32, 0.38));	
	dustEmitter->mOffsetType = OffsetType_Absolute;
	dustEmitter->mSpeedReducementEnabled = true;
	/////////////////////////////////////////////////////////////////////
	dustEmitter->mPositionNoiseRadius = 0.125f; // dagitim yaricapi
	dustEmitter->mSpeedNoiseRadius = 0.25f; // hiz bozulmasi
	/////////////////////////////////////////////////////////////////////
	dustEmitter->mScale= 0.5;
	dustEmitter->mScaleNoiseRadius = 0.125f;
	dustEmitter->mScaleSpeed = 2.0;
	dustEmitter->mScaleSpeedNoiseRadius = 0.25f;
	/////////////////////////////////////////////////////////////////////
	dustEmitter->mRotationSpeed = 0.0;
	dustEmitter->mRotationSpeedNoise = 0.1;
	/////////////////////////////////////////////////////////////////////
	dustEmitter->mParticleCreatePeriod = 0.025f; // her frame 1 tane :)
	dustEmitter->mParticleCountPerPeriod = 4; // her peiodta ne kadar particle cikacagi
	dustEmitter->mParticleLifeTime = 0.25f; // bir particlein kac saniye yasayacagi
	dustEmitter->mLifeTimeNoise = 0.1f;

	return dustEmitter;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderDustEffect()
{
	if (getCarGraphics()->mLeftWheelDustEmitter != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		// for dust emitter update
		for (int i = 0; i < 4; i++)
		{
			mVehicle->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mVehicle->mWheelTransforms[i]);				
		}

		float threshold = 1.0;
		if (mCarType == USER_CAR || mCarType == MULTI_PLAYER_CAR)
			threshold = SKID_THREASHOLD;

		if (mathUtil::abs(mVehicle->getSideSpeed()) > threshold || (mVehicle->getBrake() > 0.5 && mVehicle->getForwardSpeed() > mVehicle->getMaxSpeed() * SKID_SPEED_PERCENT) ||
			(mVehicle->getForwardSpeed() < mVehicle->getMaxSpeed() * 0.35 && mVehicle->getBrake() < 0.5 && !app->mPhyPaused)
			)
		{
			getCarGraphics()->mLeftWheelDustEmitter->setActive(true);

			getCarGraphics()->mRightWheelDustEmitter->setActive(true);			
		}
		else
		{
			getCarGraphics()->mLeftWheelDustEmitter->setActive(false);

			getCarGraphics()->mRightWheelDustEmitter->setActive(false);
		}

		getCarGraphics()->mLeftWheelDustEmitter->update(renderer::getInstance()->mDeltaTime);

		getCarGraphics()->mRightWheelDustEmitter->update(renderer::getInstance()->mDeltaTime);

		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);			

		getCarGraphics()->mLeftWheelDustEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());			

		getCarGraphics()->mRightWheelDustEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());

		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
	
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderSparkEffect()
{
	if (getCarGraphics()->mLeftBackSparkEmitter != NULL)
	{
		// for spark emitter update
		mCarGraphics->mCarModel->setTransform(mVehicle->mChassisTransform);

		if (mVehicle->mContactPoints.size() > 0)
		{
			UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

			if (!app->mPaused && !app->mPhyPaused && !app->mGameModeManager->getCrashView())
			{
				if (!engine::getInstance()->mSoundManager->isSoundPlaying(13))
				{
					engine::getInstance()->mSoundManager->playSound(13);
				}
			}
			else
			{
				if (engine::getInstance()->mSoundManager->isSoundPlaying(13))
				{
					engine::getInstance()->mSoundManager->stopSound(13);
				}
			}



			getCarGraphics()->mLeftBackSparkEmitter->setActive(false);
			getCarGraphics()->mRightBackSparkEmitter->setActive(false);		
			getCarGraphics()->mLeftFrontSparkEmitter->setActive(false);
			getCarGraphics()->mRightFrontSparkEmitter->setActive(false);		


			for (int i = 0; i < mVehicle->mContactPoints.size(); i++)
			{
		
				if (mVehicle->mContactPoints[i].x < 0.0)
				{
					if (mVehicle->mContactPoints[i].z <= 0.0)
					{
						getCarGraphics()->mLeftBackSparkEmitter->setActive(true);
					}
					else
					{
						getCarGraphics()->mLeftFrontSparkEmitter->setActive(true);
					}
					
				}
				else
				{
					if (mVehicle->mContactPoints[i].z <= 0.0)
					{
						getCarGraphics()->mRightBackSparkEmitter->setActive(true);
					}
					else
					{
						getCarGraphics()->mRightFrontSparkEmitter->setActive(true);
					}
				}

			}
			

			
		}
		else
		{
			if (engine::getInstance()->mSoundManager->isSoundPlaying(13))
			{
				engine::getInstance()->mSoundManager->stopSound(13);
			}

			getCarGraphics()->mLeftBackSparkEmitter->setActive(false);
			getCarGraphics()->mRightBackSparkEmitter->setActive(false);		
			getCarGraphics()->mLeftFrontSparkEmitter->setActive(false);
			getCarGraphics()->mRightFrontSparkEmitter->setActive(false);		
		}
			
		
		getCarGraphics()->mLeftBackSparkEmitter->update(renderer::getInstance()->mDeltaTime);
		getCarGraphics()->mRightBackSparkEmitter->update(renderer::getInstance()->mDeltaTime);
		getCarGraphics()->mLeftFrontSparkEmitter->update(renderer::getInstance()->mDeltaTime);
		getCarGraphics()->mRightFrontSparkEmitter->update(renderer::getInstance()->mDeltaTime);
	

		
		getCarGraphics()->mLeftFrontSparkEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());
		getCarGraphics()->mRightFrontSparkEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());
		getCarGraphics()->mLeftBackSparkEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());
		getCarGraphics()->mRightBackSparkEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());

	}
	else
	{
		mVehicle->mContactPoints.clear();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderNitro()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();

	{
		matrix offmat;
		offmat.m[12] = -0.5f;
		offmat.m[13] = 0.35f;
		offmat.m[14] = mCarGraphics->mKasaMesh->mBoundingBox.mLength * -0.5f - 0.47f;
#ifdef SCREEN_SHOT_MODE
		if (gScreenShotMode == 5)
		{
			offmat.m[12] = -0.43f;
			offmat.m[13] = 0.215f;
			offmat.m[14] += 0.2f;
		}
#endif
		offmat = mVehicle->mChassisTransform * offmat;

		carFactory::getNitroEffect()->setTransform(offmat);

		int index = app->mGameModeManager->mRaceTimer * 40.0f;
		index = index % 25;
		carFactory::getNitroEffect()->setActiveTextureIndex(index);

		if (mVehicle->getNitroExtOn())
			carFactory::getNitroEffect()->render(cam, 1.0f);
		else
			carFactory::getNitroEffect()->render(cam, 0.0f);
	}

	{
		matrix offmat;
		offmat.m[12] = 0.5f;
		offmat.m[13] = 0.35f;
		offmat.m[14] = mCarGraphics->mKasaMesh->mBoundingBox.mLength * -0.5f - 0.47f;

#ifdef SCREEN_SHOT_MODE
		if (gScreenShotMode == 5)
		{
			offmat.m[12] = 0.43f;
			offmat.m[13] = 0.215f;
			offmat.m[14] += 0.2f;
		}
#endif

		offmat = mVehicle->mChassisTransform * offmat;

		carFactory::getNitroEffect()->setTransform(offmat);

		int index = app->mGameModeManager->mRaceTimer * 40.0f + 12;
		index = index % 25;
		carFactory::getNitroEffect()->setActiveTextureIndex(index);

		if (mVehicle->getNitroExtOn())
			carFactory::getNitroEffect()->render(cam, 1.0f);
		else
			carFactory::getNitroEffect()->render(cam, 0.0f);
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void car::renderStats()
{
	#ifdef SCREEN_SHOT_MODE
	if (gScreenShotMode == 1 || gScreenShotMode == 5)
	return;
#endif
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	float addOffset = 0.0f;

	//if (app->mProfile->mProVersion == 0)
		//addOffset = 0.08f;

	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;

	int speed = mVehicle->getForwardSpeed();
	if (speed < 0)
		speed *= -1.0;

	std::stringstream ss;
	ss << speed;

	std::stringstream ss2;
	ss2 << "kmh";

	float sw,sh;

	app->mGui->mNormalFont->getTextSize("0", &sw, &sh);

	float charW = sw / engine::getInstance()->mRenderer->mWidth;

	float offset = charW * 3.0f;
	if (speed < 100)
		offset = charW * 2.0f;
	if (speed < 10)
		offset = charW * 1.0f;

	app->mGui->mNormalFont->Print(ss.str(), (0.89 - offset) * w, (0.02 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);
	app->mGui->mNormalFont->Print(ss2.str(), 0.905 * w, (0.02 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);

	gameLevel currentLevel;
	if (app->mGameModeManager->mCurrentGameMode == CAREER_RACE_MODE)
		currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	// render time
	if (app->mGameModeManager->mCurrentGameMode != CAREER_RACE_MODE || currentLevel.mChallengeType != ChallengeType_TUTORIAL)
	{
		std::stringstream stime;
		int time = app->mGameModeManager->mRaceTimer;
		int hour = time / 3600;
		int minute = (time % 3600) / 60;
		int sec = (time % 60);
		if (hour < 10)
			stime << "0";
		stime << hour;
		stime << ":";
		if (minute < 10)
			stime << "0";
		stime << minute;
		stime << ":";
		if (sec < 10)
			stime << "0";
		stime << sec;

		app->mGui->mNormalFont->Print(stime.str(), 0.02 * w, (0.02 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);
	}


	if (app->mGameModeManager->mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
	{

		
	}
	else if (app->mGameModeManager->mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_AGAINST_TIME) // render reverse time
	{
		std::stringstream stime;
		int time = (currentLevel.mTimeGap - app->mGameModeManager->mRaceTimer) + 1;
		if (time < 0)
		{
			time = 0;
		}
		int hour = time / 3600;
		int minute = (time % 3600) / 60;
		int sec = (time % 60);
		if (hour < 10)
			stime << "0";
		stime << hour;
		stime << ":";
		if (minute < 10)
			stime << "0";
		stime << minute;
		stime << ":";
		if (sec < 10)
			stime << "0";
		stime << sec;

		if (time > 10)
			app->mGui->mNormalFont->Print(stime.str(), 0.02 * w, (0.1 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);
		else
			app->mGui->mNormalFont->Print(stime.str(), 0.02 * w, (0.1 + addOffset) * h, 2.0, 0.2, 0.2, 1.0, false);
		
	}
	else // render position
	{
			std::stringstream spos;			
			spos << app->mUserCar->getVehicle()->getOrder();
			spos << "/";
			spos << app->mNumberOfRaceCars + app->mNumberOfMultiPlayerCars + 1;
			app->mGui->mNormalFont->Print(spos.str(), 0.02 * w, (0.1 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);
			
			/*float distance = mVehicle->getDistanceTraveled();
			int iDist = distance * 10;
			distance = (float)iDist / 10.0f;

			std::stringstream sd;
			sd << distance;
			sd << " km";
			app->mGui->mNormalFont->Print(sd.str(), 0.02 * w, (0.1 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);*/

			/*float distance = mVehicle->getSideSpeed();
			int iDist = distance * 10;
			distance = (float)iDist / 10.0f;

			std::stringstream sd;
			sd << distance;
			sd << " m/s";
			app->mGui->mNormalFont->Print(sd.str(), 0.02 * w, (0.1 + addOffset) * h, 1.0, 1.0, 1.0, 1.0, false);*/
		
	}

}
