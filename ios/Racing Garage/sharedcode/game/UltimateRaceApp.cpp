
#include "UltimateRaceApp.h"
#include "actor/carFactory.h"
#include "../msA/Util/profileRepository.h"
#include "../msA/Util/flags.h"
#include "../msA/Graphics/shaderDB.h"
#include "menu/gamemenu.h"
#include "careerFactory.h"
#include <string.h>
#include <stdio.h>
#include <sstream>



int gimagerendercount = 0;
carColors* gcarColors = NULL;

extern int gScreenShotMode;

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
UltimateRaceApp::UltimateRaceApp()
{
	mCarColors = new carColors;
	gcarColors = mCarColors;

	mOwnerNetworkId = "null";

	mGui = NULL;
	guiStrings::init();
	careerFactory::init();
	flags::init();

	mSignedIn = 0;
	mLoadingFinished = 0;

	reqGold1 = 0;
	reqGold2 = 0;
	reqGold3 = 0;
	reqGold4 = 0;
	reqGem1 = 0;
	reqGem2 = 0;
	reqLikeFace = 0;
	reqWatchVideo = 0;
	reqBanner = 0;
	reqInterstitial = 0;
	reqRateUs = 0;
	reqMoreapps = 0;
	reqHighScores = 0;
	reqSignOperation = 0;
	reqCheckAchivements = 0;
	reqAutoMatch = 0;
	reqDisconnect = 0;
	reqInvite = 0;
	reqHandleInvites = 0;
	reqExit = 0;

	mParticipantMode = ParticipantModeInvite;
	userCarStatusDataReady = 0;
	mAutoMatchTimer = 0.0f;

	mNumberOfRaceCars = 0; // max 7
	mNumberOfTrafficCars = 0; // max 4
	mNumberOfMultiPlayerCars = 0; // max 3


	mUpdateGuiData = false;

	mEngine = engine::getInstance();
	mEngine->mGame = this;



	mCarPooler = new carPooler;

	mSavePath = profileRepository::getSavePath();

	mProfile = new profile();



	//mProfile->deleteProfile();

	LOGE("begin pro");
	if (!mProfile->loadProfile())
	{
		mProfile->createProfile();
		LOGE("empty profile created");
	}
	mProfile->calculateCarOrders();
	LOGE("end pro");
	mProfile->loadProducts();

	changeLang(mProfile->mLanguage);
	if (mProfile->mSound == 1)
		engine::getInstance()->mSoundManager->setEnabled(true);
	else
		engine::getInstance()->mSoundManager->setEnabled(false);


#ifdef POOR_PHONE_TO_WORK
	mProfile->mGraphicsQuality = 0;
#endif
	//---------------------------------------------------------------------
	/*mProfile->mGold = 9999999;
	mProfile->mGem = 75;
	mProfile->mUnlockedCareerLevel = 19;
	mProfile->mPlayedTutorial = 1;
	mProfile->mProVersion = 0;

	mProfile->mPlayedDayCount = 5;
	mProfile->mRewardedDayCount  = 0;*/

	//---------------------------------------------------------------------
	mProfile->mPlayedTutorial = 1;
	mGameModeManager = new gameModeManager();

	mCurrentGameMode = RANDOM_RACE_MODE;	
	mCurrentCareerLevel = 0;

	mCurrentCareerLevel = mProfile->mUnlockedCareerLevel;
	if (mProfile->mPlayedTutorial == 0 && mProfile->mUnlockedCareerLevel == 1)
	{
		mCurrentCareerLevel = 0;
	}

	if (mCurrentStatus == GamePlayStatus)
	{
		if (mProfile->mGraphicsQuality == 1)
			renderer::getInstance()->mBloomEnabled = true;
		else
			renderer::getInstance()->mBloomEnabled = false;
	}
	else
	{
		renderer::getInstance()->mBloomEnabled = true;
	}


	loadSoundResources();

	mGui = new gui();


	carFactory::loadVehiclesForCache();

	mUserCar = new userCar();
	mUserCar->load(mProfile->mActiveCar);

	for (int i=0 ; i < MAX_RACE_CARS; i++)
		mAIRaceCars[i] = new raceCar();
	for (int i=0 ; i < MAX_TRAFFIC_CARS; i++)
		mAITrafficCars[i] = new trafficCar();
	for (int i=0 ; i < MAX_MULTI_PLAYER_CARS; i++)
		mMultiPlayerCars[i] = new multiPlayerCar();

	mTerrain = new Terrain();

	mGamePaused = false;

	mGameResourcesLoaded = false;

	mCurrentStatus = NoStatus;

#ifndef IS_PC
	srand(time(NULL));
#endif

	mActiveMenu = gui::MainMenu;

	mPlateEditTextVisibilityRequest = 0;
	mDriverEditTextVisibilityRequest = 0;
	mPlateEditTextCheckRequest = 0;

	renderer::getInstance()->mScene->mSkyBoxEnabled = false;

	mSteerButtonsTouched = 0;


	labelAutoMatchTimer = new label(0.1, 0.1, "60.0");


	labelAutoMatchTimer->setTextColor(0.8, 0.8, 0.8, 1.0);
	labelAutoMatchTimer->setDownTextColor(0.8,0.8, 0.8, 1.0);
	labelAutoMatchTimer->mFont = mGui->mBigFont;
	engine::getInstance()->mGuiManager->addComponent(labelAutoMatchTimer);

	labelAutoMatchTimer->mVisible = false;

	imageBroken = new image(0.0, 0.0, 1.0, 1.0, 0.1);
	imageBroken->setTextureName(0, "assets/textures/broken.jpg");
	imageBroken->mVisible = false;
	imageBroken->mBlendType = 0;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::showInterAdsIfCorrect(int kalan)
{
	int interAdsFrequency = 1;
	if (mProfile->mProVersion == 0)
	{
		if ((mProfile->mTotalRaceCount) % interAdsFrequency == kalan)
		{
			if (profileRepository::getAdd1Ready() == 1 )
			{
				profileRepository::setAdd1Ready(0);
				reqInterstitial = 1; // admob goster

			}
			else if (profileRepository::getAdd2Ready() == 1 )
			{
				profileRepository::setAdd2Ready(0);
				reqInterstitial = 2; // chartboost goster

			}
			else
			{
				reqInterstitial = 3; // chartboost ve admob yukle
			}
		}
		else if (profileRepository::getAdd1Ready() == 0 && profileRepository::getAdd2Ready() == 0)
		{
			reqInterstitial = 3; // chartboost ve admob yukle
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::prepareNewOnline()
{
	mCarStatusNetworkInfoMessages.clear();

	mProfilePictures.clear();

	for (int i=0 ; i < MAX_MULTI_PLAYER_CARS; i++)
	{
		mCarNetworkInfo[i].mPlayerNetworkId = "null";
		mMultiPlayerCars[i]->setNetworkId("null");
		mMultiPlayerCars[i]->setReadyForRace(false);
		if (mMultiPlayerCars[i]->avatarTexture != NULL)
		{
			mMultiPlayerCars[i]->avatarTexture->release();

			delete mMultiPlayerCars[i]->avatarTexture;
			mMultiPlayerCars[i]->avatarTexture = NULL;

			delete [] mMultiPlayerCars[i]->mAvatarTextureBuffer;
			mMultiPlayerCars[i]->mAvatarTextureBuffer = NULL;

			mMultiPlayerCars[i]->mAvatarTextureBufferSize = 0;

			mMultiPlayerCars[i]->mNickName = "null";
		}

	}

	if (mUserCar->avatarTexture != NULL)
	{
		mUserCar->avatarTexture->release();

		delete mUserCar->avatarTexture;
		mUserCar->avatarTexture = NULL;

		delete [] mUserCar->mAvatarTextureBuffer;
		mUserCar->mAvatarTextureBuffer = NULL;

		mUserCar->mAvatarTextureBufferSize = 0;

		mUserCar->mNickName = "null";
	}


	mCurrentStatus = WaitingNetworkStatus;
	mRaceNetworkDataReady = false;
	mRaceStartSignalNetworkDataReady = false;
	mWaitingStartSignals = false;


	mCurrentGameMode = ONLINE_RACE_MODE;
	mGameModeManager->setRestartActive(false);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::string UltimateRaceApp::getOwnerNetworkId()
{
	return mOwnerNetworkId;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::setOwnerNetworkId(std::string val)
{
	static int asd = 0;
	asd ++;
	LOGE("KAC KERE GELDIM % i", asd);
	mOwnerNetworkId = val;

	mUserCarNetworkInfo.mPlayerNetworkId = mOwnerNetworkId;
	mUserCarNetworkInfo.mCarIndex = mUserCar->getCarModel();
	mUserCarNetworkInfo.mColorIndex =  mProfile->mCarInfos[mUserCar->getCarModel()].mSelectedColorIndex;
	mUserCarNetworkInfo.mNeonColorIndex = mProfile->mCarInfos[mUserCar->getCarModel()].mSelectedNeonColorIndex;
	mUserCarNetworkInfo.mMaxSpeed = mUserCar->getVehicle()->getMaxSpeed();
	mUserCarNetworkInfo.mTrackIndex = rand() % 4;
	mUserCarNetworkInfo.mDirection = rand() % 2;
	mUserCarNetworkInfo.mDayNight = rand() % 2;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool UltimateRaceApp::phyCanStep()
{
	if (mCurrentStatus == InitForNetworkStatus && mWaitingStartSignals)
		return false;
	return true;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::prestep()
{

	if (mPaused)
		shaderDB::setScreenFactor(0.2f);
	else if (mCurrentStatus != GamePlayStatus)
		shaderDB::setScreenFactor(1.0f);

	if (mUpdateGuiData)
	{
		mGui->updateData();
		mUpdateGuiData = false;
	}

	carFactory::clearDirtyPlate();

	if (mCurrentStatus == MenuStatus && !mPaused)
	{
		if (!engine::getInstance()->mSoundManager->isSoundPlaying(2) && mActiveMenu != gui::PurchaseMenu)
		{
			engine::getInstance()->mSoundManager->playSound(2);
		}
	}



	if (mCurrentStatus == LoadLevelStatus || mCurrentStatus == WaitingNetworkStatus)
	{
		disableMenu();

		return;
	}

	mGui->update();


	/*if (mUserCar->getVehicle()->getNitroExtOn())
	renderer::getInstance()->mDofFactor = 2.0f;
	else if (mUserCar->getVehicle()->getNitroOn())
	renderer::getInstance()->mDofFactor = 1.25f;
	else
	renderer::getInstance()->mDofFactor = 0.0f;*/

	if (mUserCar->dirty)
	{
		if (mCurrentStatus != NoStatus)
			mUserCar->load(mUserCar->getCarModel());
	}
	mUserCar->update(renderer::getInstance()->mDeltaTime);

	if (mCurrentStatus == InitStatus || (mCurrentStatus == InitForNetworkStatus && !mWaitingStartSignals))
	{


		engine::getInstance()->mSoundManager->stopSound(2);

		load();

		mGameModeManager->setGameMode(mCurrentGameMode);

		if (!mGameModeManager->isRestartActive())
		{
			mTerrain->load(mCurrentGameMode, "assets/levels/scene1/");
		}
		else
		{
			mTerrain->refreshMiscObjects(true);
		}

		mTerrain->generateLevel(mCurrentGameMode);

		renderer::getInstance()->mScene->mSkyBoxEnabled = true;


		engine::getInstance()->mPhysics->setTimeScale(3.0f * FAKE_SPEED_SCALE);
		engine::getInstance()->mPhysics->start();

		mGameModeManager->prepareRace();


		if (mCurrentStatus == InitStatus)
		{
			mPhyPaused = true;

			mCurrentStatus = GamePlayStatus;
			renderer::getInstance()->mRenderShadows = false;
			mGui->setMenu(gui::GameMenu);

			LOGE("starting race");
			mGameModeManager->startRace();			
			LOGE("starting race ended");
		}
		else
		{
			mLoadingFinished = 1;
			mWaitingStartSignals = true;
		}


	}
	else if (mCurrentStatus == InitForNetworkStatus && mWaitingStartSignals)
	{


		if (mRaceStartSignalNetworkDataReady)
		{

			mPhyPaused = true;

			mCurrentStatus = GamePlayStatus;
			renderer::getInstance()->mRenderShadows = false;
			mGui->setMenu(gui::GameMenu);

			LOGE("starting race");
			mGameModeManager->startRace();
			LOGE("starting race ended");
		}
	}

	else if (mCurrentStatus == GamePlayStatus)
	{

		if (mProfile->mControlType == 1)
		{
			float turnspeed = 0.03f;
			float turnspeedoffset = ((float)mProfile->mSensitivity / 5.0f) * 0.01f;
			float maxsensoroffset = ((float)mProfile->mSensitivity / 5.0f) * 0.02f;



			if (mSteerButtonsTouched == 1) // sola
			{
				mUserCar->getVehicle()->setUserSteer(-(turnspeed + turnspeedoffset), maxsensoroffset);
			}
			else if (mSteerButtonsTouched == 2) // saga
			{
				mUserCar->getVehicle()->setUserSteer((turnspeed + turnspeedoffset), maxsensoroffset);
			}
			else // dogrult
			{
				mUserCar->getVehicle()->setUserSteer(0.0f, maxsensoroffset);
			}
		}



		mGameModeManager->update(renderer::getInstance()->mDeltaTime);

		mTerrain->preUpdate();


		if (!mPaused)
		{
			for (int i=0 ; i < mNumberOfTrafficCars; i++)
				if (mAITrafficCars[i]->mAddedToScene && !mAITrafficCars[i]->getVehicle()->getDirty())
					mAITrafficCars[i]->update(renderer::getInstance()->mDeltaTime);


	
			for (int i=0 ; i < mNumberOfRaceCars; i++)
				mAIRaceCars[i]->update(renderer::getInstance()->mDeltaTime);

		

			//for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
			//mMultiPlayerCars[i]->update(renderer::getInstance()->mDeltaTime);

		}

		if (!mPhyPaused)
			mCarPooler->update(renderer::getInstance()->mDeltaTime);

		mTerrain->update();


	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::renderPreBuffers()
{


	if (mCurrentStatus != MenuStatus)
	{
		return;
	}

	// setup shadow view and projection
	vec3 lDir = renderer::getInstance()->mScene->mLightDirection;
	if (mCurrentStatus == MenuStatus)
		lDir.y *= 1.35;
	else
		lDir.y *= 1.45;
	lDir.normalize();

	vec3 pos;
	pos.set(mUserCar->getVehicle()->mActorTransform.m[12],mUserCar->getVehicle()->mActorTransform.m[13],mUserCar->getVehicle()->mActorTransform.m[14]);
	vec3 posu = pos;
	pos = pos + mUserCar->getVehicle()->getDirection() * 10.0;
	renderer::getInstance()->mShadowMap->mLightView.lookAt(pos - lDir * 10.0, pos, vec3(0,1,0));

	renderer::getInstance()->mShadowMap->mLightProj.makeOrtho(30.0f, 30.0f, 0.1f, 500.0f);

	mUserCar->getCarGraphics()->mCarModel->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
		engine::getInstance()->mRenderer->mScene->mLightDirection);

	for (int i = 0; i < 4; i++)
	{

		matrix mat;
		mat.m[12] = mUserCar->getVehicle()->getWheelOffset((Vehicle::WheelIndexEnum)i).x;
		mat.m[13] = mUserCar->getVehicle()->getWheelOffset((Vehicle::WheelIndexEnum)i).y;
		mat.m[14] = mUserCar->getVehicle()->getWheelOffset((Vehicle::WheelIndexEnum)i).z;
		mUserCar->getVehicle()->getWheelModel((Vehicle::WheelIndexEnum)i)->setTransform(mUserCar->getCarGraphics()->mCarModel->getTransform() * mat);


		mUserCar->getCarGraphics()->mWheelModels[i]->renderShadow(engine::getInstance()->mRenderer->mScene->getCamera(),
			engine::getInstance()->mRenderer->mScene->mLightDirection);
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::step()
{


	if (mCurrentStatus == InitForNetworkStatus)
	{
		gimagerendercount ++;

		renderInitImage();

		return;

	}


	if (mCurrentStatus == LoadLevelStatus || mCurrentStatus == WaitingNetworkStatus)
	{
		gimagerendercount ++;

		renderInitImage();

		if (mCurrentStatus == WaitingNetworkStatus && mParticipantMode == ParticipantModeAuto)
		{
			mAutoMatchTimer -= renderer::getInstance()->mDeltaTime;



			if (mAutoMatchTimer < 0.02)
			{
				reqDisconnect = 1;

				mCurrentStatus = MenuStatus;
				enableMenu();
				mGui->setMenu(gui::OnlineErrorMenu);
				labelAutoMatchTimer->mVisible = false;
				return;
			}

			labelAutoMatchTimer->mVisible = true;
			int it = mAutoMatchTimer * 10;
			float ft = (float)it / 10.0f;
			std::stringstream ss;
			ss << ft;
			labelAutoMatchTimer->mText = ss.str();

			float w,h;
			mGui->mBigFont->getTextSize(labelAutoMatchTimer->mText, &w, &h);

			float width = w / (float)renderer::getInstance()->mWidth;
			float height = h / (float)renderer::getInstance()->mHeight;

			float x = 0.5 - width * 0.5;
			float y = 0.66 - height * 0.5;

			labelAutoMatchTimer->mLeft = x;
			labelAutoMatchTimer->mTop = y;
		}


		if (gimagerendercount > 10 && mCurrentStatus == LoadLevelStatus)
		{
			mCurrentStatus = InitStatus;
			gimagerendercount = 0;
		}
		else if (mCurrentStatus == WaitingNetworkStatus && mRaceNetworkDataReady)
		{
			mCurrentStatus = InitForNetworkStatus;
			labelAutoMatchTimer->mVisible = false;
			gimagerendercount = 0;
		}
		return;

	}

	mGui->render();



	if ((mCurrentStatus == GamePlayStatus) || (mCurrentStatus == MenuStatus && (mActiveMenu == gui::MainMenu || mActiveMenu == gui::GarageMenu || mActiveMenu == gui::SnapShotMenu)))
	{
		mUserCar->render();

		if (mCurrentStatus != GamePlayStatus && mUserCar->getCarGraphics()->getNeonColor().x > 0.05)
		{
			mUserCar->renderNeon();
		}

	}

	if (mCurrentStatus == GamePlayStatus)
	{
		//render scene
		mTerrain->render();

		// render asphalt effect
		for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
		{			
			mMultiPlayerCars[i]->renderAsphaltEffect();				
		}

		mUserCar->renderAsphaltEffect();



		//render cars
		for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
			mMultiPlayerCars[i]->render();
		for (int i=0 ; i < mNumberOfRaceCars; i++)
			mAIRaceCars[i]->render();
		for (int i=0 ; i < mNumberOfTrafficCars; i++)
		{
			if (mAITrafficCars[i]->mAddedToScene)
				mAITrafficCars[i]->render();
		}



		// render shadows
		for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
		{			
			mMultiPlayerCars[i]->renderShadow();		
			if (mGameModeManager->mDayNight == 1 && mMultiPlayerCars[i]->getCarGraphics()->getNeonColor().x > 0.05)
				mMultiPlayerCars[i]->renderNeon();
		}
		for (int i=0 ; i < mNumberOfRaceCars; i++)
		{			
			mAIRaceCars[i]->renderShadow();		
			if (mGameModeManager->mDayNight == 1 && mAIRaceCars[i]->getCarGraphics()->getNeonColor().x > 0.05)
				mAIRaceCars[i]->renderNeon();
		}
		for (int i=0 ; i < mNumberOfTrafficCars; i++)
			if (mAITrafficCars[i]->mAddedToScene && !mAITrafficCars[i]->getVehicle()->getDirty())
				mAITrafficCars[i]->renderShadow();



		mUserCar->renderShadow();



		if (mGameModeManager->mDayNight == 1 && mUserCar->getCarGraphics()->getNeonColor().x > 0.05)
		{
			mUserCar->renderNeon();
		}

#ifndef SCREEN_SHOT_MODE
		for (int i=0 ; i < mNumberOfRaceCars; i++)
		{			
			mAIRaceCars[i]->renderDustEffect();			
		}
		for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
		{			
			mMultiPlayerCars[i]->renderDustEffect();
		}

		mUserCar->renderDustEffect();
#endif 




		mUserCar->renderSparkEffect();

		// render nitros
		if (mUserCar->getVehicle()->getNitroOn() || mUserCar->getVehicle()->getNitroExtOn())
		{	
			mUserCar->renderNitro();
		}
		for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
		{			
			if (mMultiPlayerCars[i]->getVehicle()->getNitroOn())
			{
				mMultiPlayerCars[i]->renderNitro();
			}						
		}

		for (int i=0 ; i < mNumberOfRaceCars; i++)
		{			
			if (mAIRaceCars[i]->getVehicle()->getNitroOn())
			{
				mAIRaceCars[i]->renderNitro();
			}
		}

		mTerrain->renderMisc();

		if (mGameModeManager->getCrashView())
		{
			glEnable( GL_BLEND );
			imageBroken->render(engine::getInstance()->mRenderer->mScene->getCamera());
			glDisable( GL_BLEND );
		}
		mGameModeManager->render();

	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool UltimateRaceApp::canResume()
{
	gameMenu* men = dynamic_cast<gameMenu*>(mGui->getMenu(gui::GameMenu));

	if (mCurrentStatus == GamePlayStatus && (!men->buttonResume->mPressed || !men->buttonResume->mUp ))
		return false;
	return true;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::resume()
{
	pause_click();

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::poststep()
{
	if (mCurrentStatus == GamePlayStatus)
	{
#ifndef TEST_SIGNLE_AI
		mUserCar->renderStats();
#else
		mAIRaceCars[0]->renderStats();
#endif

	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int UltimateRaceApp::getIndexOfNetworkOrder(int order)
{
	int index = -1;
	//if (mGameModeManager->mCurrentGameMode == ONLINE_RACE_MODE)
	{
		int carcount = 1;
		if (mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
			carcount = 3;			
		if (mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
			carcount = 7;

		int orderindexarray[8];
		std::string orderidarray[8];

		for (int i = 0; i < carcount; i++)
		{
			orderindexarray[i] = i;
			orderidarray[i] = mCarNetworkInfo[i].mPlayerNetworkId;
		}

		orderindexarray[carcount] = 7;
		orderidarray[carcount] = mUserCarNetworkInfo.mPlayerNetworkId;


		for (int i = 0; i < carcount; i++)
		{
			for (int j = i + 1; j < carcount + 1; j++)
			{
				if (orderidarray[j].compare(orderidarray[i]) <  0)
				{
					std::string temps = orderidarray[j]; 
					orderidarray[j] = orderidarray[i];
					orderidarray[i] = temps;

					int temp = orderindexarray[j]; 
					orderindexarray[j] = orderindexarray[i];
					orderindexarray[i] = temp;
				}
			}

		}

		index = orderindexarray[order];
	}


	return index;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int UltimateRaceApp::getOrderOfNetworkId(std::string id)
{
	int order = -1;
	//if (mGameModeManager->mCurrentGameMode == ONLINE_RACE_MODE)
	{
		int carcount = 1;
		if (mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
			carcount = 3;			
		if (mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
			carcount = 7;

		int orderindexarray[8];
		std::string orderidarray[8];

		for (int i = 0; i < carcount; i++)
		{
			orderindexarray[i] = i;
			orderidarray[i] = mCarNetworkInfo[i].mPlayerNetworkId;
		}

		orderindexarray[carcount] = 7;
		orderidarray[carcount] = mUserCarNetworkInfo.mPlayerNetworkId;


		for (int i = 0; i < carcount; i++)
		{
			for (int j = i + 1; j < carcount + 1; j++)
			{
				if (orderidarray[j].compare(orderidarray[i]) <  0)
				{
					std::string temps = orderidarray[j]; 
					orderidarray[j] = orderidarray[i];
					orderidarray[i] = temps;

					int temp = orderindexarray[j]; 
					orderindexarray[j] = orderindexarray[i];
					orderindexarray[i] = temp;
				}
			}

		}


		for (int i = 0; i < carcount + 1; i++)
		{
			if (orderidarray[i].compare(id) == 0)
			{
				order = i;
				break;
			}

		}

	}


	return order;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::postProcessNetwork()
{
	for (int i = 0; i < mProfilePictures.size(); i++)
	{
		int carindex = -1;
		for (int j=0 ; j < MAX_MULTI_PLAYER_CARS; j++)
		{
			if (mMultiPlayerCars[j]->getNetworkId().compare(mProfilePictures[i].mOwnerid) == 0)
			{
				carindex = j;
				break;
			}
		}
		bool used = false;
		if (carindex >= 0)
		{
			used = true;
			mMultiPlayerCars[carindex]->mAvatarTextureBufferSize = mProfilePictures[i].mTextureBufferSize;
			mMultiPlayerCars[carindex]->mAvatarTextureBuffer = mProfilePictures[i].mTextureBuffer;
			mMultiPlayerCars[carindex]->mNickName = mProfilePictures[i].mNickName;
		}
		else
		{
			if (mOwnerNetworkId.compare(mProfilePictures[i].mOwnerid) == 0)
			{
				used = true;
				mUserCar->mAvatarTextureBufferSize = mProfilePictures[i].mTextureBufferSize;
				mUserCar->mAvatarTextureBuffer = mProfilePictures[i].mTextureBuffer;
				mUserCar->mNickName = mProfilePictures[i].mNickName;
			}
		}
		if (used)
		{
			mProfilePictures.erase(mProfilePictures.begin() + i, mProfilePictures.begin() + i + 1);
			i--;
		}
	}



	for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
	{
		mMultiPlayerCars[i]->getVehicle()->setBrake(mMultiPlayerCars[i]->mStatusInfo.mBrake);
		mMultiPlayerCars[i]->getVehicle()->setSideSpeed(mMultiPlayerCars[i]->mStatusInfo.mSideSpeed);
		mMultiPlayerCars[i]->getVehicle()->setForwardSpeed(mMultiPlayerCars[i]->mStatusInfo.mLinearVelocity.length() * 3.6 * (engine::getInstance()->mPhysics->getTimeScale() / FAKE_SPEED_SCALE));

		if (mMultiPlayerCars[i]->mAvatarTextureBufferSize > 0 && mMultiPlayerCars[i]->avatarTexture == NULL)
		{
			LOGE("TRYING TO LOAD AVATAR TEXTURE");
			mMultiPlayerCars[i]->avatarTexture = new texture;
			mMultiPlayerCars[i]->avatarTexture->setTextureID(fileManager::loadJPGTextureFromBuffer(mMultiPlayerCars[i]->mAvatarTextureBuffer, mMultiPlayerCars[i]->mAvatarTextureBufferSize));
			mMultiPlayerCars[i]->avatarTexture->setTextureName("networkname");
			mMultiPlayerCars[i]->avatarTexture->mDirty = false;
		}

	}

	if (mUserCar->mAvatarTextureBufferSize > 0 && mUserCar->avatarTexture == NULL)
	{
		LOGE("TRYING TO LOAD USER AVATAR TEXTURE");
		mUserCar->avatarTexture = new texture;
		mUserCar->avatarTexture->setTextureID(fileManager::loadJPGTextureFromBuffer(mUserCar->mAvatarTextureBuffer, mUserCar->mAvatarTextureBufferSize));
		mUserCar->avatarTexture->setTextureName("networkname");
		mUserCar->avatarTexture->mDirty = false;
	}


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::processNetwork()
{

	if (mCurrentStatus == GamePlayStatus)
	{
		for (int i = 0; i < mCarStatusNetworkInfoMessages.size(); i++)
		{
			int carindex = -1;
			for (int j=0 ; j < MAX_MULTI_PLAYER_CARS; j++)
			{
				if (mMultiPlayerCars[j]->getNetworkId().compare(mCarStatusNetworkInfoMessages[i].mPlayerNetworkId) == 0)
				{
					carindex = j;
					break;
				}
			}

			if (carindex < 0)
			{
				LOGE("CRITIC ERROR NETWORK CAR CANNOT BE FOUND WITH ID : %s", mCarStatusNetworkInfoMessages[i].mPlayerNetworkId.c_str());
			}
			else
			{
				mMultiPlayerCars[carindex]->setStatusInfo(mCarStatusNetworkInfoMessages[i]);
				mMultiPlayerCars[carindex]->setReadyForRace(true);
			}

		}
		mCarStatusNetworkInfoMessages.clear();



		if (!mPaused)
		{
			for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
				mMultiPlayerCars[i]->update(renderer::getInstance()->mDeltaTime);
		}
	}
	else
	{



		for (int i = 0; i < mCarNetworkInfoMessages.size(); i++)
		{
			int emptyindex = -1;
			for (int j=0 ; j < MAX_MULTI_PLAYER_CARS; j++)
			{
				if (mMultiPlayerCars[j]->getNetworkId().compare("null") == 0 && mCarNetworkInfo[j].mPlayerNetworkId.compare("null") == 0)
				{
					emptyindex = j;
					break;
				}
			}
			mCarNetworkInfo[emptyindex].mCarIndex = mCarNetworkInfoMessages[i].mCarIndex;
			mCarNetworkInfo[emptyindex].mColorIndex = mCarNetworkInfoMessages[i].mColorIndex;
			mCarNetworkInfo[emptyindex].mNeonColorIndex = mCarNetworkInfoMessages[i].mNeonColorIndex;
			mCarNetworkInfo[emptyindex].mPlayerNetworkId = mCarNetworkInfoMessages[i].mPlayerNetworkId;
			mCarNetworkInfo[emptyindex].mMaxSpeed = mCarNetworkInfoMessages[i].mMaxSpeed;

			mCarNetworkInfo[emptyindex].mTrackIndex = mCarNetworkInfoMessages[i].mTrackIndex;
			mCarNetworkInfo[emptyindex].mDirection = mCarNetworkInfoMessages[i].mDirection;
			mCarNetworkInfo[emptyindex].mDayNight = mCarNetworkInfoMessages[i].mDayNight;
		}
		mCarNetworkInfoMessages.clear();

		for (int i = 0; i < mCarReadyNetworkInfoMessages.size(); i++)
		{
			int carindex = -1;
			for (int j=0 ; j < MAX_MULTI_PLAYER_CARS; j++)
			{
				if (mCarNetworkInfo[j].mPlayerNetworkId.compare(mCarReadyNetworkInfoMessages[i].mPlayerNetworkId) == 0)
				{
					carindex = j;
					break;
				}
			}

			if (carindex < 0)
			{
				LOGE("CRITIC ERROR NETWORK CAR CANNOT BE FOUND WITH ID : %s", mCarReadyNetworkInfoMessages[i].mPlayerNetworkId.c_str());
			}
			else
			{
				mMultiPlayerCars[carindex]->setReadyForRace(true);
			}

		}
		mCarReadyNetworkInfoMessages.clear();

		// all players send their car and track info
		if (!mRaceNetworkDataReady)
		{
			bool allcarsreadytoload = true;
			int carcount = 1;
			if (mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				carcount = 3;			
			if (mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				carcount = 7;

#ifdef IS_PC
			carcount = 0;
#endif

			for (int j=0 ; j < carcount; j++)
			{
				if (mCarNetworkInfo[j].mPlayerNetworkId.compare("null") == 0)
				{
					allcarsreadytoload = false;
					break;
				}
			}

			if (allcarsreadytoload)
			{
				//TODO : find lowest id apply it
				int first = getIndexOfNetworkOrder(0);
				if (first == 7)
					mTrackNetworkInfo = mUserCarNetworkInfo;
				else
					mTrackNetworkInfo = mCarNetworkInfo[first];
				LOGE("ID BEN: %s, %i ", mUserCarNetworkInfo.mPlayerNetworkId.c_str(), mUserCarNetworkInfo.mTrackIndex);
				LOGE("ID O: %s, %i ", mCarNetworkInfo[0].mPlayerNetworkId.c_str(), mCarNetworkInfo[0].mTrackIndex);

#ifdef IS_PC
				setOwnerNetworkId("123");
				//mUserCar->mNickName = "khognar123";

				profilePicture pp;
				pp.mTextureBufferSize = 0;
				pp.mOwnerid = "123";
				pp.mNickName = "khognar123";
				pp.mTextureBuffer = NULL;
				mProfilePictures.push_back(pp);


				mTrackNetworkInfo = mUserCarNetworkInfo;
#endif

				mRaceNetworkDataReady = true;
			}
		}

		// all players finished loading check
		if (!mRaceStartSignalNetworkDataReady && mWaitingStartSignals)
		{
			bool allcarsready = true;
			int carcount = 1;
			if (mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				carcount = 3;			
			if (mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				carcount = 7;

#ifdef IS_PC
			carcount = 0;
#endif

			for (int j=0 ; j < carcount; j++)
			{
				if (!mMultiPlayerCars[j]->getReadyForRace())
				{
					allcarsready = false;
					break;
				}
			}

			if (allcarsready)
			{
				mRaceStartSignalNetworkDataReady = true;
			}
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int UltimateRaceApp::getNumberOfPlayerToStartGame()
{
	int carcount = 1;
	if (mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
		carcount = 3;
	if (mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
		carcount = 7;

	return carcount + 1;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::restoreGPUdatas()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::init(int w, int h)
{
	mGui->createGui(w, h);

	enableMenu();

	mGui->setMenu(gui::MainMenu);

	mCurrentStatus = MenuStatus;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::changeLang(std::string lang)
{
	mProfile->mLanguage = lang;
	mProfile->saveProfile();

	if (mGui == NULL)
		guiStrings::setLang(lang);
	else
		mGui->changeLang(lang);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::backPressed()
{
	mGui->backPressed();

	if (mCurrentStatus == WaitingNetworkStatus && mParticipantMode == ParticipantModeAuto)
	{
		reqDisconnect = 1;

		mCurrentStatus = MenuStatus;
		enableMenu();
		mGui->setMenu(gui::OnlineErrorMenu);
		labelAutoMatchTimer->mVisible = false;
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::loadSoundResources()
{
	engine::getInstance()->mSoundManager->addSound(0, "assets/sounds/click.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(1, "assets/sounds/error.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(2, "assets/sounds/menusound.wav", 0.15f, true, false);
	//engine::getInstance()->mSoundManager->addSound(3, "assets/sounds/motor.wav", 1.0f, true); // yeni ses
	engine::getInstance()->mSoundManager->addSound(3, "assets/sounds/motor.wav", 0.75f, true);
	engine::getInstance()->mSoundManager->addSound(4, "assets/sounds/nitro.wav", 1.0f, false);
	engine::getInstance()->mSoundManager->addSound(5, "assets/sounds/crash.wav", 0.5f, false);
	engine::getInstance()->mSoundManager->addSound(6, "assets/sounds/skid.wav", 1.0f, true);
	engine::getInstance()->mSoundManager->addSound(7, "assets/sounds/beep.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(8, "assets/sounds/crashview.wav", 1.0f, false);
	engine::getInstance()->mSoundManager->addSound(9, "assets/sounds/nitroopen.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(10, "assets/sounds/gem.wav", 1.0f, false);
	engine::getInstance()->mSoundManager->addSound(11, "assets/sounds/nitrotaken.wav", 1.0f, false);
	engine::getInstance()->mSoundManager->addSound(12, "assets/sounds/crashlow.wav", 0.75f, false);
	engine::getInstance()->mSoundManager->addSound(13, "assets/sounds/spark.wav", 0.8f, true);
	engine::getInstance()->mSoundManager->addSound(14, "assets/sounds/pass.wav", 1.0f, false, true);
	engine::getInstance()->mSoundManager->addSound(15, "assets/sounds/passracer.wav", 1.0f, false, true);


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::load()
{
	LOGE("game load started");
	if (!mGameResourcesLoaded)
	{
		mGameModeManager->load();

		mTerrain->loadStaticResources();

		mGameResourcesLoaded = true;
	}

	LOGE("game load ended");
}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
void UltimateRaceApp::surfaceCreated()
{

	carFactory::onSurfaceCreated();

	mGui->onSurfaceCreated();

	mTerrain->onSurfaceCrated();

	mUserCar->onSurfaceCreated();

	for (int i=0 ; i < mNumberOfRaceCars; i++)
	{
		mAIRaceCars[i]->onSurfaceCreated();
	}

	for (int i=0 ; i < mNumberOfMultiPlayerCars; i++)
	{
		mMultiPlayerCars[i]->onSurfaceCreated();
	}

	for (int i=0 ; i < mNumberOfTrafficCars; i++)
		mAITrafficCars[i]->onSurfaceCreated();

	mUserCar->mWheelAsphaltEffect->createGPUdatas();

	if (mUserCar->getCarGraphics()->mLeftWheelDustEmitter != NULL)
	{		
		mUserCar->getCarGraphics()->mLeftWheelDustEmitter->createGPUdatas();

		mUserCar->getCarGraphics()->mRightWheelDustEmitter->createGPUdatas();
	}
	if (mUserCar->getCarGraphics()->mLeftBackSparkEmitter != NULL)
	{		
		mUserCar->getCarGraphics()->mLeftBackSparkEmitter->createGPUdatas();

		mUserCar->getCarGraphics()->mRightBackSparkEmitter->createGPUdatas();

		mUserCar->getCarGraphics()->mLeftFrontSparkEmitter->createGPUdatas();

		mUserCar->getCarGraphics()->mRightFrontSparkEmitter->createGPUdatas();
	}


	carFactory::loadGPUResForType(mUserCar->getCarModel());

	program* brokenProgram = shaderDB::createProgram(shaders::mVertexShaderSurface, shaders::mFragmentShaderColorBlendSurface, 2);

	imageBroken->setProgramID(brokenProgram->mProgramId);

	imageBroken->createGPUdatas();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::setMenu(gui::MenuEnum menu)
{
	mGui->setMenu(menu);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::startPlay()
{


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::enableMenu()
{
	if (!mInited)
		return;

	engine::getInstance()->mRenderer->mScene->getCamera()->mFov = 45.0f;	
	engine::getInstance()->mRenderer->mScene->getCamera()->mAspect = (float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight;


	engine::getInstance()->mRenderer->mScene->getCamera()->updateProjectionMatrix();

	renderer::getInstance()->mScene->mSkyBoxEnabled = false;

	mGui->enableMenu();

	engine::getInstance()->mPhysics->clear();

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::disableMenu()
{
	if (!mInited)
		return;

	#ifdef SCREEN_SHOT_MODE
	if (gScreenShotMode == 1)
	{
		engine::getInstance()->mRenderer->mScene->getCamera()->mFov = 40.0f;
		engine::getInstance()->mRenderer->mScene->getCamera()->mAspect = ((float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight) * 1.1f;
	}
	if (gScreenShotMode == 2 ||gScreenShotMode == 3||gScreenShotMode == 4)
	{
		engine::getInstance()->mRenderer->mScene->getCamera()->mFov = 55.0f;
		engine::getInstance()->mRenderer->mScene->getCamera()->mAspect = ((float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight) * 1.08f;
	}
	if (gScreenShotMode == 5)
	{
		engine::getInstance()->mRenderer->mScene->getCamera()->mFov = 31.0f;
		engine::getInstance()->mRenderer->mScene->getCamera()->mAspect = ((float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight) * 1.1f;
	}
	
#else
	engine::getInstance()->mRenderer->mScene->getCamera()->mFov = 55.0f;
	engine::getInstance()->mRenderer->mScene->getCamera()->mAspect = ((float)engine::getInstance()->mRenderer->mWidth / (float)engine::getInstance()->mRenderer->mHeight) * 1.08f;
#endif
	engine::getInstance()->mRenderer->mScene->getCamera()->updateProjectionMatrix();

	mGui->disableMenu();

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::setSurfaceDirty()
{
	carFactory::clearPlateTexture();
	carFactory::setSurfaceDirty();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::createPlateTexture(std::string plateText)
{

	mProfile->mCarInfos[mProfile->mActiveCar].mPlateText = plateText;

	carFactory::changePlateTexture(plateText);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::onTouchDown(touchManager* tm)
{
	if (mPaused)
		return;

	float x = tm->mTouchPointX / renderer::getInstance()->mWidth;
	float y = tm->mTouchPointY / renderer::getInstance()->mHeight;


	if (mCurrentStatus == GamePlayStatus)
	{
		if(!mPhyPaused && !mPaused)
		{

			gameMenu* men = dynamic_cast<gameMenu*>(mGui->getMenu(gui::GameMenu));
			bool onComp = false;
			if (engine::getInstance()->mGuiManager->isOnComponent(tm->mTouchPointX, tm->mTouchPointY, men->buttonPause) == true)
				onComp = true;
			if (engine::getInstance()->mGuiManager->isOnComponent(tm->mTouchPointX, tm->mTouchPointY, men->buttonBrake) == true)
				onComp = true;
			if (engine::getInstance()->mGuiManager->isOnComponent(tm->mTouchPointX, tm->mTouchPointY, men->buttonCamera) == true)
				onComp = true;

			if (mProfile->mControlType == 1)
			{
				if (engine::getInstance()->mGuiManager->isOnComponent(tm->mTouchPointX, tm->mTouchPointY, men->buttonTurnLeft) == true)
					onComp = true;
				if (engine::getInstance()->mGuiManager->isOnComponent(tm->mTouchPointX, tm->mTouchPointY, men->buttonTurnRight) == true)
					onComp = true;

			}



			if (!onComp )
			{

			}
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::onTouchMove(touchManager* tm)
{
	if (mPaused)
		return;

	for (int i = 0; i < 4; i++)
	{
		if (tm->mTouchPid[i] >= 0)
		{
			if (mCurrentStatus == MenuStatus)
			{
				if (mathUtil::abs(mUserCar->mMenuAngleSpeed) < mathUtil::abs(tm->mDeltaX[i] * 8.0) || mUserCar->mMenuAngleSpeed * tm->mDeltaX[i] < 0.0f)
					mUserCar->mMenuAngleSpeed = tm->mDeltaX[i] * 8.0;

				float delta = (float)tm->mDeltaY[i] / (float)renderer::getInstance()->mHeight;
				mGui->onScroll(delta);
			}
			if (mCurrentStatus == GamePlayStatus)
			{
				if(!mPhyPaused && !mPaused)
				{
					if (tm->mSpeedY[i] < -0.35f)
					{
						/*if (mUserCar->getVehicle()->getCurrentGear() >= 1 && mUserCar->getVehicle()->getCollidedWheelCount() == 4)
						{
						if (!mUserCar->getVehicle()->getNitroOn())
						{
						mProfile->mNitroOpened = 1;
						mUserCar->getVehicle()->setNitroOn(true);
						mNitroPid = tm->mTouchPid[i];
						engine::getInstance()->mSoundManager->playSound(9);
						}
						else if (!mUserCar->getVehicle()->getNitroExtOn() && mNitroPid < 0)
						{
						mUserCar->getVehicle()->setNitroExtOn(true);
						engine::getInstance()->mSoundManager->playSound(9);								
						}
						}*/
					}

					if (tm->mSpeedY[i] > 0.35f)
					{
						/*if (mUserCar->getVehicle()->getNitroOn())
						{
						mUserCar->getVehicle()->setNitroOn(false);
						}
						if (mUserCar->getVehicle()->getNitroExtOn())
						{
						mUserCar->getVehicle()->setNitroExtOn(false);
						}*/
					}
				}
			}
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::onTouchUp(touchManager* tm)
{

	if (mPaused)
		return;

	/*bool found = false;
	for (int i = 0; i < 4; i++)
	{
	if (tm->mTouchPid[i] == mNitroPid)
	{
	found = true;
	break;
	}


	}
	if (!found)
	mNitroPid = -1;*/

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void UltimateRaceApp::onSensorChanged(touchManager* tm)
{

	if (mPaused || mProfile->mControlType == 1)
		return;

	if (mCurrentStatus == GamePlayStatus)
	{
		float maxsensoroffset = ((float)mProfile->mSensitivity / 5.0f) * 0.02f;

		// 0 - 1 araliginda 48 derecede maximum deger 0.54 dur
		float sensitivity = 9.0 - (0.54 / (0.06 + maxsensoroffset));

		float emptysteeroffset = ((float)mProfile->mSensitivity / 5.0f) * (0.002f / 3.0f);


		float y = (tm->mSensorY / (9.0 - sensitivity));
        float y2 = (tm->mY / (9.0 - sensitivity));
        


		//0.005f-0.001f arasi bir deger olmali
		float emptysteerthreshold = 0.002f + emptysteeroffset;

		if (mathUtil::abs(y) <= emptysteerthreshold)
			y = 0.0f;
		else if (y > emptysteerthreshold)
			y -= emptysteerthreshold;
		else if (y < -emptysteerthreshold)
			y += emptysteerthreshold;
        
        if (mathUtil::abs(y2) <= emptysteerthreshold)
            y2 = 0.0f;
        else if (y2 > emptysteerthreshold)
            y2 -= emptysteerthreshold;
        else if (y2 < -emptysteerthreshold)
            y2 += emptysteerthreshold;
        
        float steer = y;

		//LOGE("current steer % f", steer);




		if (mGameModeManager->getGameMode() == CAREER_RACE_MODE)
		{
			gameLevel currentLevel = careerFactory::getLevel(mCurrentCareerLevel);
			if (currentLevel.mChallengeType == ChallengeType_TUTORIAL)
			{
				if (!mGameModeManager->mTiltLeftEnabled && steer < 0.0)
				{
					return;
				}

				if (!mGameModeManager->mTiltRightEnabled && steer > 0.0)
				{
					return;
				}
			}

		}

		mUserCar->getVehicle()->setUserSteer(steer, maxsensoroffset);
        
        mUserCar->getVehicle()->mNoneSmoothSteer = y2;
   

	}

}


