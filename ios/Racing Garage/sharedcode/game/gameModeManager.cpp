
#include "gameModeManager.h"
#include "UltimateRaceApp.h"
#include "actor/carFactory.h"
#include "../msA/Graphics/shaderDB.h"
#include "careerFactory.h"
#include "menu/gameMenu.h"
#include <sstream>

int gScreenShotMode = 5;

image* gameModeManager::createImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName, bool colored)
{
	float width = ((height * (float)renderer::getInstance()->mHeight) * aspect) / (float)renderer::getInstance()->mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	image* b = new image(x, y, width , height, depth);
	if (colored)
	{
		b->mColored = true;
	}
	b->setTextureName(0, fileName);
	engine::getInstance()->mGuiManager->addComponent(b);

	return b;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
gameModeManager::gameModeManager()
{
	mCurrentGameMode = RANDOM_RACE_MODE;
	mPhyPauseTimer = 0.0;
	mTimerCounter = 0;

	mCrashViewEnabled = false;
	mGameEndViewEnabled = false;
	mKnockOutViewEnabled = false;
	mGameEndViewTimer = 0.0f;
	mCrashViewTimer = 0.0f;
	mKnockOutTimer = 0.0f;
	mLapTrackCount = 0;
	mCheckPointPart = 0;
	mTimeToReachCheckPoint = 0.0f;

	mDayNight = 0;
	mCurrentTrackIndex = 0;
	mCurrentTrackDirection = 0;

	mRestartActive = false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::setRestartActive(bool val)
{
	mRestartActive = val;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool gameModeManager::isRestartActive()
{
	return mRestartActive;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::setCrashView(bool val)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	mCrashViewEnabled = val;
	if (val)
	{
		mCrashViewTimer = 1.0f;
		renderer::getInstance()->mSuperSlowMotion = true;

		// set initial cam
		vec3 position, target;

		vec3 dir = app->mUserCar->getVehicle()->getSide();
		dir.y = 0;
		dir.normalize();

		// TODO : buldum crash
		if (app->mProfile->mViewType == 0)
		{	
			float frontPointOffset = 2.0f;
			float watchdistanceFromCarCenter = 5.6;

			target.set(app->mUserCar->getVehicle()->mActorTransform.m[12] + dir.x * frontPointOffset, app->mUserCar->getVehicle()->mActorTransform.m[13] + 1.85, app->mUserCar->getVehicle()->mActorTransform.m[14] + dir.z * frontPointOffset);


			position = target - dir * (watchdistanceFromCarCenter + frontPointOffset + 5.0);

			app->mUserCar->mCamPos = position;
			app->mUserCar->mCamTarget = target;
		}
		else if (app->mProfile->mViewType == 1)
		{
			target.set(app->mUserCar->getVehicle()->mActorTransform.m[12] + dir.x * 2.0, app->mUserCar->getVehicle()->mActorTransform.m[13] + 1.25, app->mUserCar->getVehicle()->mActorTransform.m[14] + dir.z * 2.0);

			position = target - dir * (14.0f);

			app->mUserCar->mCamPos = position;
			app->mUserCar->mCamTarget = target;
		}


		addGameMessage(guiStrings::getString(34));

		engine::getInstance()->mSoundManager->pauseMediaPlayer();
		engine::getInstance()->mSoundManager->stopSound(3);
		engine::getInstance()->mSoundManager->stopSound(4);
		engine::getInstance()->mSoundManager->playSound(8);
	}
	else
	{
		mCrashViewTimer = 0.0f;
		renderer::getInstance()->mSuperSlowMotion = false;
		engine::getInstance()->mSoundManager->playSound(3);
		engine::getInstance()->mSoundManager->playMediaPlayer();

	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::setKnockOutView(bool val)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	mKnockOutViewEnabled = val;
	if (val)
	{
		mKnockOutTimer = 0.5f;
		renderer::getInstance()->mSuperSlowMotion = true;

		addGameMessage(guiStrings::getString(131));

		engine::getInstance()->mSoundManager->pauseMediaPlayer();
		engine::getInstance()->mSoundManager->stopSound(3);
		engine::getInstance()->mSoundManager->stopSound(4);
		engine::getInstance()->mSoundManager->playSound(15);
	}
	else
	{
		mKnockOutTimer = 0.0f;
		renderer::getInstance()->mSuperSlowMotion = false;
		engine::getInstance()->mSoundManager->playSound(3);
		engine::getInstance()->mSoundManager->playMediaPlayer();

		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{
			if (app->mAIRaceCars[i]->getVehicle()->mKnockOut == true)
			{
				app->mAIRaceCars[i]->getVehicle()->mKnockOut = false;	

				int poolLane = rand() % 4;
				if (poolLane == 0)
					poolLane = -1;
				if (poolLane == 3)
					poolLane = -2;

				int poolTrackIndex = app->mAIRaceCars[i]->mPreviousTrackIndex;

				poolMessage mes;
				mes.mTime = 0.1f;
				mes.mCar = app->mAIRaceCars[i];
				mes.mTrackIndex = poolTrackIndex;		
				mes.mLane = poolLane;
				mes.mReason = "Knockout";

				app->mGameModeManager->addPoolMessage(mes);
			}
		}


	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::addPoolMessage(poolMessage message)
{
	message.mCar->mWillBePooled = true;
	mCarsToPool.push_back(message);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool gameModeManager::getCrashView()
{
	return mCrashViewEnabled;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool gameModeManager::getKnockOutView()
{
	return mKnockOutViewEnabled;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
gameMessage::gameMessage()
{
	mMessageType = -1;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::addGameMessage(std::string message, int mMesType, float timeMultiplier)
{
	bool merged = false;

	if (mMesType > 0)
	{
		for (int i = 0; i < mGameMessages.size(); i++)
		{
			if (mGameMessages[i].mMessageType == mMesType)
			{
				merged = true;
				mGameMessages[i].mMessage = message;
				mGameMessages[i].mTime = 0.5f;
				break;
			}
		}
	}
	if (mGameMessages.size() > 0 && !merged)
	{
		if (mGameMessages[0].mMessage.compare(message) == 0)
		{
			merged = true;
			mGameMessages[0].mCount ++;
			mGameMessages[0].mTime = 2.0f;
		}
	}


	if (!merged)
	{
		if (mGameMessages.size() > 0)
		{
			if (mGameMessages[0].mMessageType != 2)
			{
				if (mGameMessages[0].mTime > 0.4f)
				{
					mGameMessages[0].mTime = 0.4f;
				}
				if (mMesType == 2)
				{
					mGameMessages[0].mTime = 0.0f;
				}
			}

		}
		gameMessage mes;
		mes.mMessageType = mMesType;
		mes.mMessage = message;
		mes.mTime = 2.0f * timeMultiplier;

		mes.mCount = 1;

		if (mMesType == 1)
		{
			mes.mTime = 0.5f;
		}

		mGameMessages.push_back(mes);
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec2 gameModeManager::calculateCarPosOnMinimap(vec3 pos)
{
	vec2 ret;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	vec4 lmcoords = app->mTerrain->getLightMapCoords();

	vec2 uv;
	uv.x = (pos.x - lmcoords.x) / lmcoords.z;
	uv.y = 1.0 - (pos.z - lmcoords.y) / lmcoords.w;

	ret.x = imageMinimap->mLeft + uv.x * imageMinimap->mWidth - imageCarPoint->mWidth * 0.5;
	ret.y = imageMinimap->mTop + uv.y * imageMinimap->mHeight - imageCarPoint->mHeight * 0.5;;

	return ret;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::load()
{
	float h = 0.15;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	float addOffset = -0.045f;

	//if (app->mProfile->mProVersion == 0)
		//addOffset = 0.08f;



	imageMinimap = createImage(0.28, 1.0, 0.1, 0.36, 0.02, "assets/textures/white.jpg");
	imageMinimap->mVisible = false;

	imageCarPoint = createImage(0.02, 1.0, 0.2, 0.2, 0.015, "assets/textures/point.png", true);		
	imageCarPoint->mVisible = false;

	imageRedEmpty = createImage(h, 1.0f, 0.38, 0.245 + addOffset, 0.02f,"assets/gui/images/tlempty.png");
	imageRedEmpty->mVisible = false;

	imageYellowEmpty = createImage(h, 1.0f, 0.5, 0.245 + addOffset, 0.02f,"assets/gui/images/tlempty.png");
	imageYellowEmpty->mVisible = false;

	imageGreenEmpty = createImage(h, 1.0f, 0.62, 0.245 + addOffset, 0.02f,"assets/gui/images/tlempty.png");
	imageGreenEmpty->mVisible = false;

	imageRed = createImage(h, 1.0f, 0.38, 0.245 + addOffset, 0.02f,"assets/gui/images/tlred.png");
	imageRed->mVisible = false;

	imageYellow = createImage(h, 1.0f, 0.5, 0.245 + addOffset, 0.02f,"assets/gui/images/tlyellow.png");
	imageYellow->mVisible = false;

	imageGreen = createImage(h, 1.0f, 0.62, 0.245 + addOffset, 0.02f,"assets/gui/images/tlgreen.png");
	imageGreen->mVisible = false;

	imageWrongWay = createImage(h * 1.5f, 1.0f, 0.5, 0.4, 0.02f,"assets/gui/images/wrongway.png");
	imageWrongWay->mVisible = false;

	imageTiltLeft = createImage(h * 1.6f, 1.0f, 0.5, 0.36, 0.02f,"assets/gui/images/tiltleft.png");
	imageTiltLeft->mVisible = false;

	imageTiltRight = createImage(h * 1.6f, 1.0f, 0.5, 0.36, 0.02f,"assets/gui/images/tiltright.png");
	imageTiltRight->mVisible = false;


	imageWinnerIcon = createImage(h * 1.2f, 1.0f, 0.5, 0.36, 0.02f,"assets/gui/images/avatar.png", true);
	imageWinnerIcon->mVisible = false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::update(float dt)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	gameLevel currentLevel;
	if (mCurrentGameMode == CAREER_RACE_MODE)
		currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	if(!app->mPhyPaused && !app->mPaused)
	{
		mPreRaceTimer = mRaceTimer;
		mRaceTimer += dt;

		if ((int)mPreRaceTimer != (int)mRaceTimer && (int)mRaceTimer == 4)
		{
			engine::getInstance()->mSoundManager->playMediaPlayer();
		}

		if (app->mProfile->mCalculatedFPS < 1.0f)
		{
			if ((int)mPreRaceTimer != (int)mRaceTimer && (int)mRaceTimer == 9)
			{
				if (engine::getInstance()->mRenderer->mAverageFrameCount < 2)
					engine::getInstance()->mRenderer->mAverageFrameCount = 2;

				app->mProfile->mCalculatedFPS = engine::getInstance()->mRenderer->mAverageFrameCount;

				if (app->mProfile->mCalculatedFPS < 20.0f)
				{
					app->mProfile->mGraphicsQuality = 0;
					renderer::getInstance()->mBloomEnabled = false;
				}
				app->mProfile->saveProfile();
			}
		}

		bool ignorePerfectRun = false;

		if (mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{
			ignorePerfectRun = true;
		}
		if (ignorePerfectRun || app->mUserCar->getVehicle()->mTouchingVehicle || app->mUserCar->getVehicle()->getForwardSpeed() < app->mUserCar->getVehicle()->getMaxSpeed() * 0.25)
		{
			mPerfectRunTimer = 0.0f;
		}
		else
		{
			mPerfectRunTimer += dt;
			if (mPerfectRunTimer > 30.0f )
			{
				mPerfectRunTimer = 0.0f;
				addGameMessage(guiStrings::getString(36));
				app->mUserCar->getVehicle()->addNitro(4.0f);
				mPerfectRunCount ++;
			}
		}


	}


	// PAUSE RESUME GAME START
	if (app->mPhyPaused || mPhyPauseTimer > 3.0f)
	{
		if (!mRaceStarted)
			mPhyPauseTimer += dt * 0.4;
		else
			mPhyPauseTimer += dt;
		int counter = mPhyPauseTimer;
		if (mPhyPauseTimer > 3.0f)
		{
			app->mPhyPaused = false;
			mRaceStarted = true;

			if (!engine::getInstance()->mSoundManager->isSoundPlaying(3))
			{
				engine::getInstance()->mSoundManager->playSound(3);
			}		

		}
		if (mPhyPauseTimer > 4.0f)
		{
			if (mRaceTimer > 4.0f)
				engine::getInstance()->mSoundManager->playMediaPlayer();
			mPhyPauseTimer = 0.0f;
		}

		if (counter > mTimerCounter && counter > 0 && counter < 4)
		{			
			engine::getInstance()->mSoundManager->playSound(7);
		}

		mTimerCounter = counter;

	}
	else
	{
		mPhyPauseTimer = 0.0f;
		mTimerCounter = 0;
		
	}

	// knockout
	for (int i = 0; i < app->mNumberOfRaceCars; i++)
	{
		if (app->mAIRaceCars[i]->getVehicle()->mKnockOut == true)
		{
			if (!mKnockOutViewEnabled)
			{
				mKnockOutCount ++;
				app->mUserCar->getVehicle()->addNitro(2.0f);
				setKnockOutView(true);		
			}
		}
	}
	
	// CRASH VIEW UPDATE
	if (mCrashViewEnabled)
	{
		mCrashViewTimer -= dt;
		if (mCrashViewTimer < 0.0f)
		{
			setCrashView(false);
		}
	}

	// Knock out VIEW UPDATE
	if (mKnockOutViewEnabled)
	{
		mKnockOutTimer -= dt;
		if (mKnockOutTimer < 0.0f)
		{
			setKnockOutView(false);
		}
	}

	// END RACE
	if (!app->mPhyPaused && !mGameEndViewEnabled)
	{


		if (mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
		{
			if (app->mUserCar->mFinishedLapCount == 1) 
			{
				mRaceCompleted = true;
				mCompleteOrder = 1;
				mGameEndViewEnabled = true;
				mCompleteTime = mRaceTimer;
			}
			else
			{
				if (mRaceTimer >= (float)currentLevel.mTimeGap)
				{
					mRaceCompleted = true;
					mCompleteOrder = -1;
					mGameEndViewEnabled = true;
				}

			}
		}
		else if (mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{			

			if ((int)mPreRaceTimer != (int)mRaceTimer)
			{


				mTutorialTimer ++;
				if (!mTiltLeftOk)
				{
					if (mTutorialTimer >= 3 && !mTiltLeftEnabled)
					{
						mTiltLeftEnabled = true;
						app->mTutorialPaused = true;

						addGameMessage(guiStrings::getString(104), -1 , 3.0f);
					}

				}
				else if (!mTiltRightOk)
				{
					if (mTutorialTimer >= 3 && !mTiltRightEnabled)
					{
						mTiltRightEnabled = true;
						app->mTutorialPaused = true;

						addGameMessage(guiStrings::getString(105), -1 , 3.0f);
					}					
				}
				else if (!mBrakeOk)
				{
					if (mTutorialTimer >= 5 && !mBrakeEnabled)
					{
						mBrakeEnabled = true;
						app->mTutorialPaused = true;

						addGameMessage(guiStrings::getString(106), -1 , 3.0f);
					}					
				}
				else if (!mNitroOk)
				{
					if (mTutorialTimer >= 6 && !mNitroEnabled)
					{
						mNitroEnabled = true;
						app->mTutorialPaused = true;

						addGameMessage(guiStrings::getString(107), -1 , 3.0f);
					}					
				}
				else if (mNitroOk)
				{
					if (mTutorialTimer == 4 )
					{
						addGameMessage(guiStrings::getString(103));
						app->mProfile->mPlayedTutorial = 1;
						mCompleteOrder = 1;
						mRaceCompleted = true;
						mGameEndViewEnabled = true;
					}					
				}
			}

			if (mTiltLeftEnabled && !mTiltLeftOk)
			{

				if (app->mUserCar->getVehicle()->getSteer() < -0.015)
				{
					mTiltLeftOk = true;
					app->mTutorialPaused = false;
					addGameMessage(guiStrings::getString(28));
					mTutorialTimer = 0;
				}
			}

			if (mTiltRightEnabled && !mTiltRightOk)
			{

				if (app->mUserCar->getVehicle()->getSteer() > 0.015)
				{
					mTiltRightOk = true;
					app->mTutorialPaused = false;
					addGameMessage(guiStrings::getString(28));
					mTutorialTimer = 0;
				}
			}

			if (mBrakeEnabled && !mBrakeOk)
			{
				gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
				if ((int)(mRaceTimer * 4.0f) % 2 == 0)
				{
					men->buttonBrake->mDownOverrided = true;
				}
				else
				{
					men->buttonBrake->mDownOverrided = false;
				}


				if (app->mUserCar->getVehicle()->getSteer() < -0.015 && app->mUserCar->getVehicle()->getBrake() > 0.5)
				{
					mBrakeOk = true;
					app->mTutorialPaused = false;
					men->buttonBrake->mDownOverrided = false;
					addGameMessage(guiStrings::getString(28));
					mTutorialTimer = 0;
				}
			}

			if (mNitroEnabled && !mNitroOk)
			{
				gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
				if ((int)(mRaceTimer * 4.0f) % 2 == 0)
				{
					men->buttonNos->mDownOverrided = true;
				}
				else
				{
					men->buttonNos->mDownOverrided = false;
				}

				if (app->mUserCar->getVehicle()->getNitroOn())
				{
					mNitroOk = true;
					app->mTutorialPaused = false;
					addGameMessage(guiStrings::getString(28));
					men->buttonNos->mDownOverrided = false;
					mTutorialTimer = 0;
				}
			}
		}
		else if (mCurrentGameMode == CAREER_RACE_MODE &&  currentLevel.mChallengeType == ChallengeType_ELIMINATION)
		{
			if (app->mUserCar->mFinishedLapCount == 3) 
			{
				mRaceCompleted = true;
				mCompleteOrder = app->mUserCar->getVehicle()->getOrder();
				mGameEndViewEnabled = true;

				mEleminationCompleteTimes[2] = mRaceTimer - mEleminationCompleteTimes[0] - mEleminationCompleteTimes[1];

				mCompleteTime = mEleminationCompleteTimes[2];
				if (mEleminationCompleteTimes[1] < mCompleteTime)
					mCompleteTime = mEleminationCompleteTimes[1];
				if (mEleminationCompleteTimes[2] < mCompleteTime)
					mCompleteTime = mEleminationCompleteTimes[2];

				if (!mWinnerAnnounced)
				{	
					addGameMessage(" ", 2, 2.0f);	
					mWinnerAnnounceTimer = 4.0f;
					winnerCar = app->mUserCar;
					mWinnerAnnounced = true;
				}
			}
			else if (mUserFinishedLapCount < app->mUserCar->mFinishedLapCount)
			{
				mCompleteOrder = app->mUserCar->getVehicle()->getOrder();
				if (mCompleteOrder > app->mNumberOfRaceCars) // fail
				{
					mRaceCompleted = true;
					mGameEndViewEnabled = true;
				}
				else // todo remove worst car
				{
					app->mTerrain->refreshMiscObjects(false);
					if (app->mUserCar->mFinishedLapCount == 1)
						mEleminationCompleteTimes[0] = mRaceTimer;
					else if (app->mUserCar->mFinishedLapCount == 2)
						mEleminationCompleteTimes[1] = mRaceTimer - mEleminationCompleteTimes[0];


					// find worst car
					int worstOrder = 1;
					int worstOrderIndex = -1;
					for (int i = 0; i < app->mNumberOfRaceCars; i ++)
					{
						int order = app->mAIRaceCars[i]->getVehicle()->getOrder();
						if (order > worstOrder)
						{
							worstOrder = order;
							worstOrderIndex = i;
						}
					}

					// swap worst car
					raceCar* temp = app->mAIRaceCars[app->mNumberOfRaceCars - 1];
					app->mAIRaceCars[app->mNumberOfRaceCars - 1] = app->mAIRaceCars[worstOrderIndex];
					app->mAIRaceCars[worstOrderIndex] = temp;

					// remove worst car
					app->mAIRaceCars[app->mNumberOfRaceCars - 1]->getVehicle()->mOutOfRace = true;
					app->mAIRaceCars[app->mNumberOfRaceCars - 1]->getVehicle()->mPhyDisabledTime = 3.0;
					app->mNumberOfRaceCars --;
				}
				mUserFinishedLapCount = app->mUserCar->mFinishedLapCount;
			}
		}
		else // duel, classic, random, online, chaos
		{
			if (app->mUserCar->mFinishedLapCount == 1) 
			{
				mRaceCompleted = true;
				mCompleteOrder = app->mUserCar->getVehicle()->getOrder();
				mGameEndViewEnabled = true;
				mCompleteTime = mRaceTimer;
			}

			// winner info message
			if (!mWinnerAnnounced)
			{
				if (mCurrentGameMode == ONLINE_RACE_MODE)
				{
					if (app->mUserCar->mFinishedLapCount == 1)
					{
						std::stringstream ss;					
						ss << app->mUserCar->mNickName;
						ss << guiStrings::getString(122);
						addGameMessage(ss.str(), 2, 2.0f);	
						mWinnerAnnounceTimer = 4.0f;
						winnerCar = app->mUserCar;
						mWinnerAnnounced = true;
					}
					else
					{
						for (int i = 0; i < app->mNumberOfMultiPlayerCars; i++)
						{
							if (app->mMultiPlayerCars[i]->mFinishedLapCount == 1)
							{
								std::stringstream ss;							
								ss << app->mMultiPlayerCars[i]->mNickName;
								ss << guiStrings::getString(122);
								addGameMessage(ss.str(), 2, 2.0f);	
								mWinnerAnnounceTimer = 4.0f;
								winnerCar = app->mMultiPlayerCars[i];
								mWinnerAnnounced = true;
								break;
							}
						}
					}

				}
				else
				{
					if (app->mUserCar->mFinishedLapCount == 1)
					{	
						addGameMessage(" ", 2, 2.0f);	
						mWinnerAnnounceTimer = 4.0f;
						winnerCar = app->mUserCar;
						mWinnerAnnounced = true;
					}
				}
			}

		}

	}

	// GAME END VIEW UPDATE
	if (mGameEndViewEnabled)
	{
		mGameEndViewTimer += dt;

		if(mGameEndViewTimer > 2.0)
			shaderDB::setScreenFactor(1.0 - ((mGameEndViewTimer - 2.0) / 2.0));

		if (mGameEndViewTimer > 4.0f)
		{
			{
				engine::getInstance()->mSoundManager->stopAllSounds();
				engine::getInstance()->mSoundManager->pauseMediaPlayer();
				engine::getInstance()->mSoundManager->playSound(2);

				app->enableMenu();

				//app->setMenu(gui::MainMenu);
				app->setMenu(gui::GameEndMenu);

				app->mUserCar->getVehicle()->mPhyDisabledTime = 0.0f;
				app->mCurrentStatus = UltimateRaceApp::MenuStatus;
				renderer::getInstance()->mRenderShadows = true;

				engine::getInstance()->resume();

				app->mTerrain->unload();
			}

			mGameEndViewEnabled = false;
			mGameEndViewTimer = 0.0f;
			shaderDB::setScreenFactor(1.0);
		}
	}



	// POOL CARS
	for (int i = 0; i < mCarsToPool.size(); i++)
	{
		mCarsToPool[i].mTime -= dt;
		if (mCarsToPool[i].mTime < 0.0)
		{
			mCarsToPool[i].mCar->repool(mCarsToPool[i].mTrackIndex, mCarsToPool[i].mLane);
			mCarsToPool[i].mCar->mWillBePooled = false;
			mCarsToPool.erase(mCarsToPool.begin() + i, mCarsToPool.begin() + i + 1);
			i--;
		}
	}

	// CALCULATE ORDERS
	if ((mCurrentGameMode == RANDOM_RACE_MODE || mCurrentGameMode == CAREER_RACE_MODE || mCurrentGameMode == ONLINE_RACE_MODE) && !mGameEndViewEnabled)
	{
		calculateOrders();
	}

	// HANDLE AI NITROS
	if (mCurrentGameMode == RANDOM_RACE_MODE || mCurrentGameMode == CAREER_RACE_MODE)
	{
		if (app->mNumberOfRaceCars > 0)
		{
			if ((int)(mPreRaceTimer) != (int)(mRaceTimer) && (int)(mRaceTimer) % 15 == 0)
			{
				if (app->mAIRaceCars[mAiNitroIndex]->getVehicle()->getRemaningNitro() > 5.0)
					app->mAIRaceCars[mAiNitroIndex]->getVehicle()->setNitroOn(true);

				mAiNitroIndex ++;
				if (mAiNitroIndex >= app->mNumberOfRaceCars)
				{
					mAiNitroIndex = 0;
				}
			}
		}
	}

	// DETECT NEAR MISSS
	if (app->mNumberOfTrafficCars > 0)
	{
		vec3 pos1 = vec3(app->mUserCar->getVehicle()->mActorTransform.m[12], 0.0f, app->mUserCar->getVehicle()->mActorTransform.m[14]);


		for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
		{
			vec3 pos2 = vec3(app->mAITrafficCars[i]->getVehicle()->mActorTransform.m[12], 0.0f, app->mAITrafficCars[i]->getVehicle()->mActorTransform.m[14]);

			float len = mathUtil::getNearestDistance(pos1, app->mUserCar->mPreviousPos, pos2);	



			// bu arabaya carptim bunu kaile alma
			if (len < 10.0 && (mNearMissFailIndex < 0 || len < mNearMissFailDistance) && app->mUserCar->getVehicle()->mTouchingVehicle)
			{
				mNearMissDetected = false;
				mNearMissDetectIndex = -1;
				mNearMissFailed = true;
				mNearMissFailIndex = i;
				mNearMissFailDistance = len;
				LOGE("deydigim arac : %i %f", mNearMissFailIndex, mNearMissFailDistance);
			}

			// carptigim arabayi gectim birak
			if (mNearMissFailIndex == i)
			{
				if (len > 10.0f )
				{
					LOGE("deymeyi biraktim arac : %i %f", mNearMissFailIndex, len);

					mNearMissDetected = false;
					mNearMissDetectIndex = -1;
					mNearMissFailIndex = -1;
					mNearMissFailed = false;
					mNearMissFailDistance = 50.0f;
				}
			}


			// near miss bulmadiysam veya bu arac near miss araci ise
			if (app->mAITrafficCars[i]->mAddedToScene && mNearMissDetectIndex < 0 && i != mNearMissFailIndex)
			{

				// araci henuz gecmedim cok yakinim ve hizim uygun near miss adayi sec
				if (len < 5.2 && !isFrontOf(app->mUserCar, app->mAITrafficCars[i])  && !app->mUserCar->getVehicle()->mTouchingVehicle && !mNearMissDetected && app->mUserCar->getVehicle()->getForwardSpeed() > app->mUserCar->getVehicle()->getMaxSpeed() * 0.45)
				{
					mNearMissDetected = true;
					mNearMissDetectIndex = i;
					LOGE("near miss aday arac : %i fail arac : %i", mNearMissDetectIndex, mNearMissFailIndex);

				}
			}

			if (mNearMissDetectIndex == i && i != mNearMissFailIndex)
			{				

				// araci gectim
				if (isFrontOf(app->mUserCar, app->mAITrafficCars[i]) )
				{
					// near miss fail olmadii
					if (mNearMissDetected)
					{					

						LOGE("near miss olan arac : %i ", mNearMissDetectIndex);
						mNearMissCount ++;
						app->mUserCar->getVehicle()->addNitro(2.0f);
						addGameMessage(guiStrings::getString(35));				


						engine::getInstance()->mSoundManager->playSound(14);

					}
					mNearMissDetected = false;
					mNearMissDetectIndex = -1;	
				}

			}

		}
	}

	// handle drift timer
	{
		if (((app->mUserCar->getVehicle()->getForwardSpeed() > app->mUserCar->getVehicle()->getMaxSpeed() * SKID_SPEED_PERCENT &&
			mathUtil::abs(app->mUserCar->getVehicle()->getSideSpeed()) > SKID_THREASHOLD * 0.25) ||
			(app->mUserCar->getVehicle()->getForwardSpeed() > app->mUserCar->getVehicle()->getMaxSpeed() * SKID_SPEED_PERCENT2 &&
			mathUtil::abs(app->mUserCar->getVehicle()->getSideSpeed()) > SKID_THREASHOLD )) && 
			app->mUserCar->getVehicle()->getBrake() > 0.5  )
		{		
			mDriftStopTime = 0.0f;
			mDriftLenght += app->mUserCar->getVehicle()->getDistanceTraveledInPreviousFrame();
			mTotalDriftLenght += app->mUserCar->getVehicle()->getDistanceTraveledInPreviousFrame();

			int iTime = mDriftLenght * 10;
			float fTime = (float)iTime / 10.0f;

			std::stringstream ss;
			ss << guiStrings::getString(100);
			ss << fTime;
			ss << guiStrings::getString(101);

			addGameMessage(ss.str(), 1);
			app->mUserCar->getVehicle()->setDrfiting(true);

		}
		else
		{
			mDriftStopTime += dt;
			if (mDriftStopTime > 0.25)
			{
				if (app->mProfile->mBestDriftDistance < mDriftLenght)
				{
					app->mProfile->mBestDriftDistance = mDriftLenght;
				}

				mDriftLenght = 0.0f;
				app->mUserCar->getVehicle()->setDrfiting(false);
			}

		}		
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::render()
{
#ifdef SCREEN_SHOT_MODE

	if (gScreenShotMode == 4)
	{
		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
		for (int i = 0; i < mCarOrders.size(); i++)
		{



			vec3 tepe(0.0f, 2.1f, 0.0f);
			tepe = mathUtil::transformVec3(tepe, mCarOrders[i]->getVehicle()->mActorTransform);

			carFactory::getAvatarBillboard()->setPos(tepe);
			carFactory::getAvatarBillboard()->setActiveTextureIndex(0);

			switch (i)
			{
			case 0:
				carFactory::getAvatarBillboard()->setColor(vec3(0,0,1));
				break;
			case 1:
				carFactory::getAvatarBillboard()->setColor(vec3(1,0.05,0.05));
				break;
			case 2:
				carFactory::getAvatarBillboard()->setColor(vec3(0.5,1,0));
				break;
			case 3:
				carFactory::getAvatarBillboard()->setColor(vec3(1,1,0));
				break;
			case 4:
				carFactory::getAvatarBillboard()->setColor(vec3(1.0,0.3,0.0));
				break;
			case 5:
				carFactory::getAvatarBillboard()->setColor(vec3(0,0.8,1));
				break;
			case 6:
				carFactory::getAvatarBillboard()->setColor(vec3(0.8,0.0,1));
				break;
			case 7:
				carFactory::getAvatarBillboard()->setColor(vec3(0.5,0.5,0.5));										
				break;
			}

			if (mCarOrders[i]->avatarTexture != NULL)
			{
				carFactory::getAvatarBillboard()->setColor(vec3(1,1,1));
				carFactory::getAvatarBillboard()->render(engine::getInstance()->mRenderer->mScene->getCamera(), mCarOrders[i]->avatarTexture);
			}
			else
			{
				carFactory::getAvatarBillboard()->render(engine::getInstance()->mRenderer->mScene->getCamera());
			}


		}
		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
	}
	return;
#endif

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	float addOffset = 0.0f;

	if (app->mProfile->mProVersion == 0)
		addOffset = 0.08f;


	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();


	// RENDER ORDERS
	if ((mCurrentGameMode == RANDOM_RACE_MODE || mCurrentGameMode == CAREER_RACE_MODE || mCurrentGameMode == ONLINE_RACE_MODE) && !mGameEndViewEnabled)
	{
		if (mRaceTimer > 1.0f)
		{
			shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
			for (int i = 0; i < mCarOrders.size(); i++)
			{
				if (mCarOrders[i]->getCarType() != USER_CAR)
				{
					if (mCurrentGameMode == ONLINE_RACE_MODE)
					{
						if (mCarOrders[i]->getVehicle()->getOrder() < app->mUserCar->getVehicle()->getOrder())
						{
							if (cam->isInView(mCarOrders[i]->getCarGraphics()->mKasaMesh->mBoundingBox, mCarOrders[i]->getVehicle()->mActorTransform))
							{
								{
									vec3 tepe(0.0f, 3.4f, 0.0f);
									tepe = mathUtil::transformVec3(tepe, mCarOrders[i]->getVehicle()->mActorTransform);

									carFactory::getOrderBillboard()->setPos(tepe);

									carFactory::getOrderBillboard()->setActiveTextureIndex(mCarOrders[i]->getVehicle()->getOrder() - 1);
									carFactory::getOrderBillboard()->render(cam);
								}
								{
									vec3 tepe(0.0f, 2.1f, 0.0f);
									tepe = mathUtil::transformVec3(tepe, mCarOrders[i]->getVehicle()->mActorTransform);

									carFactory::getAvatarBillboard()->setPos(tepe);
									carFactory::getAvatarBillboard()->setActiveTextureIndex(0);

									switch (mCarOrders[i]->mNetworkOrder)
									{
									case 0:
										carFactory::getAvatarBillboard()->setColor(vec3(0,0,1));
										break;
									case 1:
										carFactory::getAvatarBillboard()->setColor(vec3(1,0.05,0.05));
										break;
									case 2:
										carFactory::getAvatarBillboard()->setColor(vec3(0.5,1,0));
										break;
									case 3:
										carFactory::getAvatarBillboard()->setColor(vec3(1,1,0));
										break;
									case 4:
										carFactory::getAvatarBillboard()->setColor(vec3(1.0,0.3,0.0));
										break;
									case 5:
										carFactory::getAvatarBillboard()->setColor(vec3(0,0.8,1));
										break;
									case 6:
										carFactory::getAvatarBillboard()->setColor(vec3(0.8,0.0,1));
										break;
									case 7:
										carFactory::getAvatarBillboard()->setColor(vec3(0.5,0.5,0.5));										
										break;
									}

									if (mCarOrders[i]->avatarTexture != NULL)
									{
										carFactory::getAvatarBillboard()->setColor(vec3(1,1,1));
										carFactory::getAvatarBillboard()->render(cam, mCarOrders[i]->avatarTexture);
									}
									else
									{
										carFactory::getAvatarBillboard()->render(cam);
									}

								}

							}
						}
					}
					else
					{
#ifdef TEST_SIGNLE_AI
						if (!mCarOrders[i]->mFakeUserCar)
#endif
							if (mCarOrders[i]->getVehicle()->getOrder() < app->mUserCar->getVehicle()->getOrder())
							{
								if (cam->isInView(mCarOrders[i]->getCarGraphics()->mKasaMesh->mBoundingBox, mCarOrders[i]->getVehicle()->mActorTransform))
								{
									vec3 tepe(0.0f, 2.1f, 0.0f);
									tepe = mathUtil::transformVec3(tepe, mCarOrders[i]->getVehicle()->mActorTransform);

									carFactory::getOrderBillboard()->setPos(tepe);

									carFactory::getOrderBillboard()->setActiveTextureIndex(mCarOrders[i]->getVehicle()->getOrder() - 1);
									carFactory::getOrderBillboard()->render(cam);
								}
							}
					}

				}
			}
			shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
		}

	}


	// RENDER TRAFFIC LIGHTS
	float w = engine::getInstance()->mRenderer->mWidth;
	float h = engine::getInstance()->mRenderer->mHeight;


	if ((app->mPhyPaused || mPhyPauseTimer > 3.0f) && !app->mPaused)
	{
		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		if (mPhyPauseTimer < 2.0 && mPhyPauseTimer >= 1.0)
			imageRed->render(renderer::getInstance()->mScene->getCamera());
		else
			imageRedEmpty->render(renderer::getInstance()->mScene->getCamera());

		if (mPhyPauseTimer < 3.0 && mPhyPauseTimer >= 2.0)
			imageYellow->render(renderer::getInstance()->mScene->getCamera());
		else
			imageYellowEmpty->render(renderer::getInstance()->mScene->getCamera());

		if (mPhyPauseTimer < 4.0 && mPhyPauseTimer >= 3.0)
			imageGreen->render(renderer::getInstance()->mScene->getCamera());
		else
			imageGreenEmpty->render(renderer::getInstance()->mScene->getCamera());
		glDisable(GL_BLEND);
	}





	// render wrongway image
	if (app->mUserCar->mOnWrongWay && !mCrashViewEnabled)
	{
		int iTime = mRaceTimer;
		float fTime = iTime;

		if (mRaceTimer - fTime > 0.1 && mRaceTimer - fTime < 0.9)
		{
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			imageWrongWay->render(renderer::getInstance()->mScene->getCamera());

			glDisable(GL_BLEND);

		}
	}



	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);

	gameLevel currentLevel;
	if (mCurrentGameMode == CAREER_RACE_MODE)
		currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	//render tutorial images
	if (mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
	{

		if (mTiltLeftEnabled && !mTiltLeftOk)
		{
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			imageTiltLeft->render(renderer::getInstance()->mScene->getCamera());

			glDisable(GL_BLEND);
		}

		if (mTiltRightEnabled && !mTiltRightOk)
		{
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			imageTiltRight->render(renderer::getInstance()->mScene->getCamera());

			glDisable(GL_BLEND);
		}

		if (mBrakeEnabled && !mBrakeOk)
		{			
			glEnable(GL_BLEND);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

			imageTiltLeft->render(renderer::getInstance()->mScene->getCamera());

			glDisable(GL_BLEND);

		}
	}

	// render announcement image
	if (mWinnerAnnounced && mWinnerAnnounceTimer > 0.0f)
	{
		mWinnerAnnounceTimer -= renderer::getInstance()->mDeltaTime;

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		if (mCurrentGameMode == ONLINE_RACE_MODE)
		{
			if (winnerCar->avatarTexture != NULL)
			{
				imageWinnerIcon->setColor(vec4(1,1,1,1));
			}
			else
			{
				switch (winnerCar->mNetworkOrder)
				{
				case 0:
					carFactory::getAvatarBillboard()->setColor(vec3(0,0,1));
					break;
				case 1:
					carFactory::getAvatarBillboard()->setColor(vec3(1,0.05,0.05));
					break;
				case 2:
					carFactory::getAvatarBillboard()->setColor(vec3(0.5,1,0));
					break;
				case 3:
					carFactory::getAvatarBillboard()->setColor(vec3(1,1,0));
					break;
				case 4:
					carFactory::getAvatarBillboard()->setColor(vec3(1.0,0.3,0.0));
					break;
				case 5:
					carFactory::getAvatarBillboard()->setColor(vec3(0,0.8,1));
					break;
				case 6:
					carFactory::getAvatarBillboard()->setColor(vec3(0.8,0.0,1));
					break;
				case 7:
					carFactory::getAvatarBillboard()->setColor(vec3(0.5,0.5,0.5));										
					break;
				}
			}

			imageWinnerIcon->render(renderer::getInstance()->mScene->getCamera(), winnerCar->avatarTexture);
		}
		else
		{
			int orderindex = app->mUserCar->getVehicle()->getOrder() - 1;
			if (orderindex >= 0)
			{
				imageWinnerIcon->setColor(vec4(1,1,1,1));
				imageWinnerIcon->render(renderer::getInstance()->mScene->getCamera(), carFactory::getOrderBillboard()->getTextureFromList(orderindex));
			}

		}


		glDisable(GL_BLEND);
	}


	// Render game messages
	if (mGameMessages.size() > 0)
	{
		std::stringstream mesbuild;
		if (mGameMessages[0].mCount > 1)
		{
			mesbuild << mGameMessages[0].mCount;
			mesbuild << " x ";
		}
		mesbuild << mGameMessages[0].mMessage;

		std::string mes = mesbuild.str();

		float sw,sh;

		CBitmapFont* fontforrender = app->mGui->mBigFont;

		if (mes.length() > 20)
			fontforrender = app->mGui->mNormalFont;

		fontforrender->getTextSize(mes, &sw, &sh);

		float mesW = sw / engine::getInstance()->mRenderer->mWidth;


		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		fontforrender->Print(mes, (0.5 - mesW * 0.5) * w, (0.13 + addOffset * 0.5) * h, 1.0, 1.0, 1.0, 0.95, false);

		glDisable(GL_BLEND);

		mGameMessages[0].mTime -= renderer::getInstance()->mDeltaTime;
		if (mGameMessages[0].mTime < 0.0)
		{
			mGameMessages.erase(mGameMessages.begin(), mGameMessages.begin() + 1);
		}
	}

	// render minimap
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	imageMinimap->render(renderer::getInstance()->mScene->getCamera(), app->mTerrain->getMiniMapTexture());

	for (int i = 0; i < app->mNumberOfRaceCars; i++)
	{		
		imageCarPoint->setColor(vec4(0,0,1,1));
		vec3 pos;
		pos.set(app->mAIRaceCars[i]->getVehicle()->mActorTransform.m[12], app->mAIRaceCars[i]->getVehicle()->mActorTransform.m[13], app->mAIRaceCars[i]->getVehicle()->mActorTransform.m[14]);

		vec2 minimappos = calculateCarPosOnMinimap(pos);
		imageCarPoint->mDepth = 0.00018 - 0.000015 * i;
		imageCarPoint->resize(minimappos.x, minimappos.y, imageCarPoint->mWidth, imageCarPoint->mHeight);
		imageCarPoint->render(renderer::getInstance()->mScene->getCamera());
	}

	for (int i = 0; i < app->mNumberOfMultiPlayerCars; i++)
	{
		imageCarPoint->setColor(vec4(0,0,1,1));
		vec3 pos;
		pos.set(app->mMultiPlayerCars[i]->getVehicle()->mActorTransform.m[12], app->mMultiPlayerCars[i]->getVehicle()->mActorTransform.m[13], app->mMultiPlayerCars[i]->getVehicle()->mActorTransform.m[14]);

		vec2 minimappos = calculateCarPosOnMinimap(pos);
		imageCarPoint->mDepth = 0.00018 - 0.000015 * i;
		imageCarPoint->resize(minimappos.x, minimappos.y, imageCarPoint->mWidth, imageCarPoint->mHeight);
		imageCarPoint->render(renderer::getInstance()->mScene->getCamera());
	}

	imageCarPoint->setColor(vec4(1,1,0,1));
	vec3 pos;
	pos.set(app->mUserCar->getVehicle()->mActorTransform.m[12], app->mUserCar->getVehicle()->mActorTransform.m[13], app->mUserCar->getVehicle()->mActorTransform.m[14]);

	vec2 minimappos = calculateCarPosOnMinimap(pos);
	imageCarPoint->mDepth = 0.0001;
	imageCarPoint->resize(minimappos.x, minimappos.y, imageCarPoint->mWidth, imageCarPoint->mHeight);
	imageCarPoint->render(renderer::getInstance()->mScene->getCamera());

	glDisable(GL_BLEND);

	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool gameModeManager::isFrontOf(car* c1, car* c2)
{
	//TODO: burayi tekrar yazman gerekebilir ratio falan kullananarak
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (c1->mPreviousTrackIndex >= c2->mPreviousTrackIndex + 2)
		return true;

	if (c1->mPreviousTrackIndex == c2->mPreviousTrackIndex + 1)
	{
		// first is first segment of its part, second is last segment of its part
		int compareIndex = c1->mPreviousTrackIndex - 1;

		vec3 pos1 = vec3(c1->getVehicle()->mActorTransform.m[12], 0.0, c1->getVehicle()->mActorTransform.m[14]);
		vec3 pos2 = vec3(c2->getVehicle()->mActorTransform.m[12], 0.0, c2->getVehicle()->mActorTransform.m[14]);

		float d1 = app->mTerrain->getDistanceFrom(pos1, compareIndex);
		float d2 = app->mTerrain->getDistanceFrom(pos2, compareIndex);

		if (d1 > d2)
			return true;
	}
	if (c1->mPreviousTrackIndex == c2->mPreviousTrackIndex)
	{

		// first is first segment of its part, second is last segment of its part
		int compareIndex = c1->mPreviousTrackIndex - 1;

		vec3 pos1 = vec3(c1->getVehicle()->mActorTransform.m[12], 0.0, c1->getVehicle()->mActorTransform.m[14]);
		vec3 pos2 = vec3(c2->getVehicle()->mActorTransform.m[12], 0.0, c2->getVehicle()->mActorTransform.m[14]);

		float d1 = app->mTerrain->getDistanceFrom(pos1, compareIndex);
		float d2 = app->mTerrain->getDistanceFrom(pos2, compareIndex);

		if (d1 > d2)
			return true;

	}

	return false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::calculateOrders()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	mCarOrders.clear();

	int preOrder = app->mUserCar->getVehicle()->getOrder();

	for (int i = 0; i < app->mNumberOfRaceCars; i++)
	{
		mCarOrders.push_back(app->mAIRaceCars[i]);
	}
	for (int i = 0; i < app->mNumberOfMultiPlayerCars; i++)
	{
		mCarOrders.push_back(app->mMultiPlayerCars[i]);
	}
	mCarOrders.push_back(app->mUserCar);


	if (app->mNumberOfRaceCars > 0 || app->mNumberOfMultiPlayerCars > 0)
	{
		for (int i = 0; i < mCarOrders.size(); i++)
		{
			for (int j = i + 1; j < mCarOrders.size(); j++)
			{
				if (isFrontOf(mCarOrders[j], mCarOrders[i]))
				{
					car* temp = mCarOrders[i];
					mCarOrders[i] = mCarOrders[j];
					mCarOrders[j] = temp;
				}
			}
		}
	}

	for (int i = 0; i < mCarOrders.size(); i++)
	{
		mCarOrders[i]->getVehicle()->setOrder(i + 1);
	}

	int currentOrder = app->mUserCar->getVehicle()->getOrder();

	if (currentOrder > 0 && currentOrder < preOrder)
	{
		car* passedCar = mCarOrders[currentOrder];
		vec3 pos1(passedCar->getVehicle()->mActorTransform.m[12], passedCar->getVehicle()->mActorTransform.m[13], passedCar->getVehicle()->mActorTransform.m[14]);
		vec3 pos2(app->mUserCar->getVehicle()->mActorTransform.m[12], app->mUserCar->getVehicle()->mActorTransform.m[13], app->mUserCar->getVehicle()->mActorTransform.m[14]);

		float len = mathUtil::getNearestDistance(pos2, app->mUserCar->mPreviousPos, pos1);	

		if (len < 6.0 && app->mUserCar->getVehicle()->getForwardSpeed() > passedCar->getVehicle()->getForwardSpeed() + 10)
		{
			if (!engine::getInstance()->mSoundManager->isSoundPlaying(15))
			engine::getInstance()->mSoundManager->playSound(15);
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::setGameMode(GameMode mode)
{
	mCurrentGameMode = mode;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

#ifdef SCREEN_SHOT_MODE
	if (gScreenShotMode == 1)
	{
		app->mNumberOfRaceCars = 1;
		app->mNumberOfTrafficCars = 0;
		app->mNumberOfMultiPlayerCars = 0;
		mDayNight = 1;
		mCurrentTrackIndex =  1;
		mCurrentTrackDirection =  0;
		return;
	}
	if (gScreenShotMode == 2)
	{
		app->mNumberOfRaceCars = 3;
		app->mNumberOfTrafficCars = 0;
		app->mNumberOfMultiPlayerCars = 0;
		mDayNight = 0;
		mCurrentTrackIndex = 2;
		mCurrentTrackDirection =  0;
		return;
	}

	if (gScreenShotMode == 3)
	{
		app->mNumberOfRaceCars = 2;
		app->mNumberOfTrafficCars = 0;
		app->mNumberOfMultiPlayerCars = 0;
		mDayNight = 1;
		mCurrentTrackIndex = 0;
		mCurrentTrackDirection =  1;
		return;
	}
	if (gScreenShotMode == 4)
	{
		app->mNumberOfRaceCars = 3;
		app->mNumberOfTrafficCars = 2;
		app->mNumberOfMultiPlayerCars = 0;
		mDayNight = 0;
		mCurrentTrackIndex = 3;
		mCurrentTrackDirection =  0;
		return;
	}
	if (gScreenShotMode == 5)
	{
		app->mNumberOfRaceCars = 1;
		app->mNumberOfTrafficCars = 0;
		app->mNumberOfMultiPlayerCars = 0;
		mDayNight = 1;
		mCurrentTrackIndex = 1;
		mCurrentTrackDirection =  0;
		return;
	}



#endif

	if (mCurrentGameMode == RANDOM_RACE_MODE)
	{
		gameLevel currentLevel;
		mCurrentLevel = currentLevel;

		if (!isRestartActive())
		{
			app->mNumberOfRaceCars = 3;
			app->mNumberOfTrafficCars = 2;			
			app->mNumberOfMultiPlayerCars = 0;
			
			
			//mDayNight = rand() % 2;
			//mCurrentTrackIndex =  rand() % 4;
			//mCurrentTrackDirection =  rand() % 2;				
		}
	}
	else if (mCurrentGameMode == CAREER_RACE_MODE)
	{
		gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);


		app->mNumberOfRaceCars = currentLevel.mNumberOfRaceCars;
		app->mNumberOfTrafficCars = currentLevel.mNumberOfTrafficCars;
		app->mNumberOfMultiPlayerCars = 0;
		mDayNight = currentLevel.mEnvironmentType;
		mCurrentTrackIndex = currentLevel.mSceneName;
		mCurrentTrackDirection = currentLevel.mTrackDirection;	

		mCurrentLevel = currentLevel;
	}

	else if (mCurrentGameMode == ONLINE_RACE_MODE)
	{


		mDayNight = app->mTrackNetworkInfo.mDayNight;
		mCurrentTrackIndex =  app->mTrackNetworkInfo.mTrackIndex;
		mCurrentTrackDirection =  app->mTrackNetworkInfo.mDirection;

		mCurrentOnlineChallengeType = app->mCurrentOnlineChallengeType;

		if (mCurrentOnlineChallengeType == OnlineChallengeType_DUEL)
		{
			app->mNumberOfRaceCars = 0;
			app->mNumberOfTrafficCars = 2;
			app->mNumberOfMultiPlayerCars = 1;
		}
		if (mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
		{
			app->mNumberOfRaceCars = 0;
			app->mNumberOfTrafficCars = 1;
			app->mNumberOfMultiPlayerCars = 3;
		}
		if (mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
		{
			app->mNumberOfRaceCars = 0;
			app->mNumberOfTrafficCars = 0;
			app->mNumberOfMultiPlayerCars = 7;
		}

#ifdef IS_PC
		app->mNumberOfMultiPlayerCars = 0;
#endif
	}


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
GameMode gameModeManager::getGameMode()
{
	return mCurrentGameMode;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::startRace()
{
	mRaceTimer = 0.0f;
	mPreRaceTimer = 0.0f;
	mTimeLeftTimer = 0.0f;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mProfile->mGraphicsQuality == 1)
		renderer::getInstance()->mBloomEnabled = true;
	else
		renderer::getInstance()->mBloomEnabled = false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::vector<int> gameModeManager::getSelectableCars()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	std::vector<int> selectableCars;
	for (int rr = 0; rr < (int)MAX_MODEL_NUMBER; rr++)
	{
		if (rr != app->mProfile->mActiveCar)
		{
			selectableCars.push_back(rr);
		}
	}
	return selectableCars;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::vector<int> gameModeManager::getSelectableColors()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	std::vector<int> selectableColors;

	for (int rr = 0; rr < 25; rr++)
	{
		int indx = app->mProfile->mCarInfos[app->mProfile->mActiveCar].mSelectedColorIndex;
		int userr = app->mProfile->mCarInfos[app->mProfile->mActiveCar].mColorIndices[indx];

		if (rr != userr)
		{
			selectableColors.push_back(rr);
		}
	}

	return selectableColors;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
std::vector<int> gameModeManager::getSelectableNeonColors()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	std::vector<int> selectableNeonColors;
    
    if (app->mUserCar->getCarGraphics()->getNeonColor().x < 0.01 &&
        app->mUserCar->getCarGraphics()->getNeonColor().y < 0.01 &&
        app->mUserCar->getCarGraphics()->getNeonColor().z < 0.01)
        {
            selectableNeonColors.push_back(0);
            return selectableNeonColors;
        }
    

	for (int rr = 1; rr < 8; rr++)
	{
		int indx = app->mProfile->mCarInfos[app->mProfile->mActiveCar].mSelectedNeonColorIndex;

		if (rr != indx)
		{
			selectableNeonColors.push_back(rr);
		}
	}
	return selectableNeonColors;
}
//--------------------------------------------------------------------------------------
// Generic. Can be used for all modes.
//--------------------------------------------------------------------------------------
void gameModeManager::finalizeInit()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	// a small init trick
	app->mUserCar->getVehicle()->setCurrentNitro(8.0f);
	app->mUserCar->update(0.016);
	app->mTerrain->preUpdate();
	engine::getInstance()->mPhysics->step(0.0001);
	app->mSteerButtonsTouched = 0;

	matrix mat = app->mUserCar->getVehicle()->getTransform();

	// set initial cam
	vec3 position, target;
	target.set(mat.m[12], mat.m[13] + 2.0, mat.m[14]);

	vec3 dir = app->mUserCar->getVehicle()->getDirection();
	dir.y = 0;
	dir.normalize();
	position = target - dir * 6.0 ;
	position.y += 1.0;

	app->mUserCar->mCamPos = position;
	app->mUserCar->mCamTarget = target;
	app->mUserCar->mFinishedLapCount = 0;
	app->mUserCar->mFinishedTrackCount = 0;

	mTutorialTimer = 0;
	mCompleteTime = 500.0f;
	mEleminationCompleteTimes[0] = 0.0f;
	mEleminationCompleteTimes[1] = 0.0f;
	mEleminationCompleteTimes[2] = 0.0f;

	app->mUserCar->mDataSendPeriod = 0.0f;

	mWinnerAnnounced = false;
	mRaceCompleted = false;
	mCompleteOrder = -1;
	app->mTutorialPaused = false;

	mNearMissDetected = false;
	mNearMissFailed = false;
	mNearMissDetectIndex = -1;
	mNearMissFailIndex = -1;
	mNearMissFailDistance = 50.0f;

	mTiltLeftEnabled = false;
	mTiltRightEnabled = false;
	mNitroEnabled = false;
	mBrakeEnabled = false;

	mTiltLeftOk = false;
	mTiltRightOk = false;
	mNitroOk = false;
	mBrakeOk = false;

	mRaceStarted = false;

	mNearMissCount = 0;
	mKnockOutCount = 0;
	mPerfectRunCount = 0;
	mUserFinishedLapCount = 0;
	mGemsCollected = 0;
	mDriftLenght = 0.0f;
	mTotalDriftLenght = 0.0f;
	mDriftStopTime = 0.0f;


	mPerfectRunTimer = 0.0f;
	mAiNitroIndex = 0;

	mCheckPointCount = 0;

	mPhyPauseTimer = 0.0f;

	mOnlineGoldsGiven = false;

	for (int i = 0; i < 60; i++)
		engine::getInstance()->mTouchManager->mKalmanSmoothAccY->update(0.0f);
	engine::getInstance()->mTouchManager->mSmoothSensorY = 0.0f;

	std::vector<CAR_MODEL> usedtypes;

	usedtypes.push_back(app->mUserCar->getCarModel());
	for (int i=0 ; i < app->mNumberOfRaceCars; i++)
		usedtypes.push_back(app->mAIRaceCars[i]->getCarModel());
	for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
		usedtypes.push_back(app->mAITrafficCars[i]->getCarModel());
	for (int i=0 ; i < app->mNumberOfMultiPlayerCars; i++)
		usedtypes.push_back(app->mMultiPlayerCars[i]->getCarModel());

	carFactory::releaseUnnecessaryTextures(usedtypes);
}
//--------------------------------------------------------------------------------------
// Generic. Can be used for all modes.
//--------------------------------------------------------------------------------------
void gameModeManager::setRaceAndTrafficCarLimits(gameLevel cl)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	// set race car limits
	for (int i=0 ; i < app->mNumberOfRaceCars; i++)
	{
		if (mCurrentGameMode == RANDOM_RACE_MODE)
		{
			float speedRan = rand() % 30;

			if (app->mProfile->mUnlockedCareerLevel >= 20)
				speedRan += 10;

			speedRan /= 10.0f;

			float accRan = rand() % 50 + 10;
			accRan /= 10.0f;

			float handRan = rand() % 50 + 50;
			handRan /= 1000.0f;



			app->mAIRaceCars[i]->getVehicle()->setHandling(1.0);
			app->mAIRaceCars[i]->getVehicle()->setMaxSpeed(app->mUserCar->getVehicle()->getMaxSpeed() * ((100.0f + speedRan) / 100.0f));			
			app->mAIRaceCars[i]->getVehicle()->setAcceleration(app->mUserCar->getVehicle()->getAcceleration() * ((100.0f - accRan) / 100.0f));
			app->mAIRaceCars[i]->getVehicle()->setMaxNitro(20.0f);

		}
		else if (mCurrentGameMode == CAREER_RACE_MODE)
		{
			raceCarInfo rci = cl.mRaceCars[i];

			app->mAIRaceCars[i]->getVehicle()->setMaxSpeed(rci.mMaxSpeed);
			app->mAIRaceCars[i]->getVehicle()->setAcceleration(rci.mAcceleration);
			app->mAIRaceCars[i]->getVehicle()->setHandling(rci.mHandling);
			app->mAIRaceCars[i]->getVehicle()->setMaxNitro(rci.mMaxNitro);

		}
	}

	for (int i=0 ; i < app->mNumberOfMultiPlayerCars; i++)
	{
		app->mMultiPlayerCars[i]->getVehicle()->setMaxSpeed(200);
		app->mMultiPlayerCars[i]->getVehicle()->setAcceleration(4);
		app->mMultiPlayerCars[i]->getVehicle()->setHandling(1.0);
		app->mMultiPlayerCars[i]->getVehicle()->setMaxNitro(20);
	}

	// set Traffic car limits
	for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
	{
		float r = rand() % 100;
		app->mAITrafficCars[i]->getVehicle()->setMaxSpeed(60.0f + r * 0.6f);

	}

}
//--------------------------------------------------------------------------------------
// Generic. Can be used for all modes.
//--------------------------------------------------------------------------------------
void gameModeManager::setUserCarLimits()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	// get upgrades
	app->mUserCar->getDrivingAttributes();


	// burasi handling uyguladigim yer
	// gerek yok zaten her frame dinamik
	//1.174 - 1.332 + 0.011  PER LEVEL = 1.442
	/*float handling = 0.6 + ((app->mUserCar->getVehicle()->getHandling() - 1.174f) / (1.442f - 1.174f)) * 0.6; // 0.0 - 0.6

	engine::getInstance()->mPhysics->setTypePairFriction(0,2, handling );//asphalt, front

	engine::getInstance()->mPhysics->setTypePairFriction(0,3, handling * 0.85 );//asphalt, rear*/
}
//--------------------------------------------------------------------------------------
// Generic. Can be used for all modes.
//--------------------------------------------------------------------------------------
void gameModeManager::addUserCarToPhy()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	// prepare user car
	app->mUserCar->addToPhy();
	app->mUserCar->getVehicle()->setDistanceTraveled(0.0f);
	for (int w = 0; w < 2; w++)
	{
		app->mUserCar->mAspEffects[w].mWheelPoints.clear();
		app->mUserCar->mAspEffects[w].mEnded.clear();
	}
	app->mUserCar->getVehicle()->setOrder(app->mNumberOfRaceCars + 1);
	app->mUserCar->mWillBePooled = false;
	app->mUserCar->getVehicle()->mCrushed = false;

	matrix mat = app->mCarPooler->getPoolTransform(0, 0.1 , 1, false);

	app->mUserCar->mPreviousTrackIndex = 0;

	if (mCurrentGameMode == ONLINE_RACE_MODE)
	{
		int order = app->getOrderOfNetworkId(app->mUserCarNetworkInfo.mPlayerNetworkId);


		if (app->mGameModeManager->mCurrentTrackIndex == 0)
			LOGE("my start order at chicago: %i", order);
		if (app->mGameModeManager->mCurrentTrackIndex == 1)
			LOGE("my start order at rome: %i", order);
		if (app->mGameModeManager->mCurrentTrackIndex == 2)
			LOGE("my start order at london: %i", order);
		if (app->mGameModeManager->mCurrentTrackIndex == 3)
			LOGE("my start order at sahara: %i", order);

		if (order == 0)
		{
			mat = app->mCarPooler->getPoolTransform(0, 0.1 , 1, false);

			app->mUserCar->mPreviousTrackIndex = 0;

		}
		else if (order == 1)
		{
			mat = app->mCarPooler->getPoolTransform(0, 0.1 , -1, false);

			app->mUserCar->mPreviousTrackIndex = 0; 

		}
		else if (order == 2)
		{
			mat = app->mCarPooler->getPoolTransform(1, 0.1 , 1, false);

			app->mUserCar->mPreviousTrackIndex = 1;
		}
		else if (order == 3)
		{
			mat = app->mCarPooler->getPoolTransform(1, 0.1 , -1, false);

			app->mUserCar->mPreviousTrackIndex = 1;
		}
		else if (order == 4)
		{
			mat = app->mCarPooler->getPoolTransform(2, 0.1 , 1, false);

			app->mUserCar->mPreviousTrackIndex = 2;
		}
		else if (order == 5)
		{
			mat = app->mCarPooler->getPoolTransform(2, 0.1 , -1, false);

			app->mUserCar->mPreviousTrackIndex = 2;
		}
		else if (order == 6)
		{
			mat = app->mCarPooler->getPoolTransform(3, 0.1 , 1, false);

			app->mUserCar->mPreviousTrackIndex = 3;
		}
		else if (order == 7)
		{
			mat = app->mCarPooler->getPoolTransform(3, 0.1 , -1, false);

			app->mUserCar->mPreviousTrackIndex = 3;

		}
	}


	app->mUserCar->getVehicle()->setTransform(mat);

	app->mUserCar->clearEffects();
}
//--------------------------------------------------------------------------------------
// Generic. Can be used for all modes.
//--------------------------------------------------------------------------------------
void gameModeManager::addRaceAndTrafficCarsToPhy()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	for (int i=0 ; i < app->mNumberOfRaceCars; i++)
	{
		if (mCurrentGameMode == RANDOM_RACE_MODE)
		{
			if (app->mUserCar->getVehicle()->getMaxSpeed() < 280.0)
			{
				app->mAIRaceCars[i]->getVehicle()->setMaxRPM(4800);
			}
			else
			{
				app->mAIRaceCars[i]->getVehicle()->setMaxRPM(5750);
			}
		}
		else if (mCurrentGameMode == CAREER_RACE_MODE)
		{
			if (app->mCurrentCareerLevel < 30)
			{
				app->mAIRaceCars[i]->getVehicle()->setMaxRPM(4800);
			}
			else
			{
				app->mAIRaceCars[i]->getVehicle()->setMaxRPM(5750);
			}
		}

		app->mAIRaceCars[i]->addToPhy();
		app->mAIRaceCars[i]->getVehicle()->setDistanceTraveled(0.0f);

		app->mAIRaceCars[i]->getVehicle()->setCurrentNitro(8.0f);
		app->mAIRaceCars[i]->getVehicle()->setNitroOn(false);
		app->mAIRaceCars[i]->mWillBePooled = false;
		app->mAIRaceCars[i]->getVehicle()->mCrushed = false;
		app->mAIRaceCars[i]->getVehicle()->mOutOfRace = false;
		app->mAIRaceCars[i]->mFinishedLapCount = 0;
		app->mAIRaceCars[i]->mFinishedTrackCount = 0;

		if (i == 0)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(0, 0.1 , -1, false));

			app->mAIRaceCars[i]->mDesiredLane = -1;
			app->mAIRaceCars[i]->mPreviousLane = -1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 0;

			app->mAIRaceCars[i]->mFakeUserCar = true;
		}
		else if (i == 1)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(1, 0.1 , 1, false));

			app->mAIRaceCars[i]->mDesiredLane = 1;
			app->mAIRaceCars[i]->mPreviousLane = 1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 1;
		}
		else if (i == 2)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(1, 0.1 , -1, false));

			app->mAIRaceCars[i]->mDesiredLane = -1;
			app->mAIRaceCars[i]->mPreviousLane = -1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 1;
		}
		else if (i == 3)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(2, 0.1 , 1, false));

			app->mAIRaceCars[i]->mDesiredLane = 1;
			app->mAIRaceCars[i]->mPreviousLane = 1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 2;
		}
		else if (i == 4)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(2, 0.1 , -1, false));

			app->mAIRaceCars[i]->mDesiredLane = -1;
			app->mAIRaceCars[i]->mPreviousLane = -1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 2;
		}
		else if (i == 5)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(3, 0.1 , 1, false));

			app->mAIRaceCars[i]->mDesiredLane = 1;
			app->mAIRaceCars[i]->mPreviousLane = 1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 3;
		}
		else if (i == 6)
		{
			app->mAIRaceCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(3, 0.1 , -1, false));

			app->mAIRaceCars[i]->mDesiredLane = -1;
			app->mAIRaceCars[i]->mPreviousLane = -1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 3;

		}

		app->mAIRaceCars[i]->clearEffects();
	}


	for (int i=0 ; i < app->mNumberOfMultiPlayerCars; i++)
	{
		app->mMultiPlayerCars[i]->addToPhy();
		app->mMultiPlayerCars[i]->getVehicle()->setDistanceTraveled(0.0f);

		app->mMultiPlayerCars[i]->getVehicle()->setCurrentNitro(8.0f);
		app->mMultiPlayerCars[i]->getVehicle()->setNitroOn(false);
		app->mMultiPlayerCars[i]->mWillBePooled = false;
		app->mMultiPlayerCars[i]->getVehicle()->mCrushed = false;
		app->mMultiPlayerCars[i]->getVehicle()->mOutOfRace = false;
		app->mMultiPlayerCars[i]->mFinishedLapCount = 0;
		app->mMultiPlayerCars[i]->mFinishedTrackCount = 0;


		int order = app->getOrderOfNetworkId(app->mCarNetworkInfo[i].mPlayerNetworkId);

		app->mMultiPlayerCars[i]->mNetworkOrder = order;

		if (order == 0)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(0, 0.1 , 1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = 1;
			app->mMultiPlayerCars[i]->mPreviousLane = 1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 0;

		}
		else if (order == 1)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(0, 0.1 , -1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = -1;
			app->mMultiPlayerCars[i]->mPreviousLane = -1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 0;

		}
		else if (order == 2)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(1, 0.1 , 1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = 1;
			app->mMultiPlayerCars[i]->mPreviousLane = 1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 1;
		}
		else if (order == 3)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(1, 0.1 , -1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = -1;
			app->mMultiPlayerCars[i]->mPreviousLane = -1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 1;
		}
		else if (order == 4)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(2, 0.1 , 1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = 1;
			app->mMultiPlayerCars[i]->mPreviousLane = 1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 2;
		}
		else if (order == 5)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(2, 0.1 , -1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = -1;
			app->mMultiPlayerCars[i]->mPreviousLane = -1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 2;
		}
		else if (order == 6)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(3, 0.1 , 1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = 1;
			app->mMultiPlayerCars[i]->mPreviousLane = 1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 3;
		}
		else if (order == 7)
		{
			app->mMultiPlayerCars[i]->getVehicle()->setTransform(app->mCarPooler->getPoolTransform(3, 0.1 , -1, false));

			app->mMultiPlayerCars[i]->mDesiredLane = -1;
			app->mMultiPlayerCars[i]->mPreviousLane = -1;
			app->mMultiPlayerCars[i]->mPreviousTrackIndex = 3;

		}

		multiplayerCarStatusNetworkInfo si;
		si.mTransform = app->mMultiPlayerCars[i]->getVehicle()->getTransform();
		si.mLinearVelocity.set(0,0,0);
		si.mLinearAcceleration.set(0,0,0);
		si.mNitroOpened = 0;
		app->mMultiPlayerCars[i]->setStatusInfo(si);

		app->mMultiPlayerCars[i]->clearEffects();
	}

	for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
	{
		app->mAITrafficCars[i]->addToPhy();
		app->mAITrafficCars[i]->mAddedToScene = false;
		app->mAITrafficCars[i]->getVehicle()->mPhyDisabledTime = 1000.0f;
		app->mAITrafficCars[i]->getVehicle()->setDistanceTraveled(0.0f);

	}
}
//--------------------------------------------------------------------------------------
// Generic. Can be used for all modes.
//--------------------------------------------------------------------------------------
void gameModeManager::loadTrafficCars()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
	{
		int in, r, g, b;
		in = rand() % 8;

		app->mCarColors->getTrafficColor(in, &r, &g, &b);
		vec4 c;
		c.x = (float)r / 16.0f;
		c.y = (float)g / 16.0f;
		c.z = (float)b / 16.0f;
		c.w = 0.4f;

		int count = (int)MAX_TOTAL_MODEL_NUMBER - (int)MAX_MODEL_NUMBER - 1;

		app->mAITrafficCars[i]->load(i % count, c);			
	}
}
//--------------------------------------------------------------------------------------
// 
//--------------------------------------------------------------------------------------
void gameModeManager::loadMultiPlayerCars()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	// load multiplayercar Resources
	for (int i=0 ; i < app->mNumberOfMultiPlayerCars; i++)
	{
		app->mMultiPlayerCars[i]->load(app->mCarNetworkInfo[i]);		
	}
}
//--------------------------------------------------------------------------------------
// Generic
//--------------------------------------------------------------------------------------
void gameModeManager::loadRaceCars(gameLevel cl)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	std::vector<int> cars = getSelectableCars();

	std::vector<int> colors= getSelectableColors();

	std::vector<int> neoncolors = getSelectableNeonColors();

	// load RaceCar Resources
	for (int i=0 ; i < app->mNumberOfRaceCars; i++)
	{

		if (mCurrentGameMode == CAREER_RACE_MODE)
		{
			app->mAIRaceCars[i]->load(cl.mRaceCars[i].mCarTypeIndex, cl.mRaceCars[i].mColor);
			app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(cl.mRaceCars[i].mNeonColor);
            
            if (app->mUserCar->getCarGraphics()->getNeonColor().x < 0.01 &&
                app->mUserCar->getCarGraphics()->getNeonColor().y < 0.01 &&
                app->mUserCar->getCarGraphics()->getNeonColor().z < 0.01)
            {
                app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0,0,0,0));
            }
		}
		else
		{
			int rin, in, r, g, b;
			rin = rand() % colors.size();
			in = colors[rin];
			colors.erase(colors.begin() + rin, colors.begin() + rin + 1);

			app->mCarColors->getColor(in, &r, &g, &b);
			vec4 c;
			c.x = (float)r / 16.0f;
			c.y = (float)g / 16.0f;
			c.z = (float)b / 16.0f;
			c.w = 0.4f;

			rin = rand() % cars.size();
			int type = cars[rin];
			cars.erase(cars.begin() + rin, cars.begin() + rin + 1);

			app->mAIRaceCars[i]->load(type, c);	

			rin = rand() % neoncolors.size();
			in = neoncolors[rin];
            if (neoncolors.size() > 1)
			neoncolors.erase(neoncolors.begin() + rin, neoncolors.begin() + rin + 1);

			app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(app->mCarColors->getNeonColor(in));
		}

	}


}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::prepareScreenShotRace()
{


	// load RaceCar Resources
	//loadRaceCars(mCurrentLevel); 

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (gScreenShotMode == 1)
	{
		app->mAIRaceCars[0]->load(LA_FERRARI, vec4(0.8,0.1,0.1,1.0));
		app->mAIRaceCars[0]->getCarGraphics()->setNeonColor(vec4(0.8,0.0,0.0,0.75));
	}
	if (gScreenShotMode == 5)
	{
		app->mAIRaceCars[0]->load(LAMBORGHINI_MURCIELAGO_LP670_4_SV, vec4(0.8,0.8,0.8,1.0));
		app->mAIRaceCars[0]->getCarGraphics()->setNeonColor(vec4(0.0,0.0,0.0,0.0));
	}
	if (gScreenShotMode == 2)
	{
		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{
			if (i == 0)
			{
				app->mAIRaceCars[i]->load(LAMBORGHINI_AVENTADOR_LP700_4, vec4(0.4,0.1,0.8,1.0));
				app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0.8,0.0,0.0,0.75));
			}
			else if (i == 1)
			{
				app->mAIRaceCars[i]->load(FORD_MUSTANG, vec4(0.1,0.5,0.9,1.0));
				app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0.8,0.0,0.0,0.75));
			}
			else
			{
				app->mAIRaceCars[i]->load(BMW_i8, vec4(1.0,0.0,0.0,1.0));
				app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0.8,0.0,0.0,0.75));
			}
		}		
	}
	if (gScreenShotMode == 3)
	{
		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{
			if (i == 0)
			{
				app->mAIRaceCars[i]->load(LAMBORGHINI_AVENTADOR_LP700_4, vec4(0.3,0.3,0.3,1.0));
				app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0.2,1.0,0.7,0.75));
			}
			else if (i == 1)
			{
				app->mAIRaceCars[i]->load(FORD_MUSTANG, vec4(0.1,0.5,0.9,1.0));
				app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0.8,0.0,0.0,0.75));
			}
			else
			{
				app->mAIRaceCars[i]->load(BMW_i8, vec4(1.0,0.0,0.0,1.0));
				app->mAIRaceCars[i]->getCarGraphics()->setNeonColor(vec4(0.8,0.0,0.0,0.75));
			}
		}		
	}
	if (gScreenShotMode == 4)
	{
		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{
			if (i == 0)
			{
				app->mAIRaceCars[i]->load(LOTUS_EVORA_GX, vec4(1.0,0.0,0.0,1.0));

			}
			else if (i == 2)
			{
				app->mAIRaceCars[i]->load(RANGE_ROVER, vec4(0.4,0.8,0.0,1.0));

			}
			else
			{
				app->mAIRaceCars[i]->load(BMW_i8, vec4(0.0,0.6,1.0,1.0));

			}
		}		
	}


	// load TrafficCar Resources
	loadTrafficCars();

	//addRaceAndTrafficCarsToPhy();
	if (gScreenShotMode == 1)
	{
		app->mAIRaceCars[0]->addToPhy();
		app->mAIRaceCars[0]->getVehicle()->setDistanceTraveled(0.0f);

		app->mAIRaceCars[0]->getVehicle()->setCurrentNitro(8.0f);
		app->mAIRaceCars[0]->getVehicle()->setNitroOn(false);
		app->mAIRaceCars[0]->mWillBePooled = false;
		app->mAIRaceCars[0]->getVehicle()->mCrushed = false;
		app->mAIRaceCars[0]->getVehicle()->mOutOfRace = false;
		app->mAIRaceCars[0]->mFinishedLapCount = 0;
		app->mAIRaceCars[0]->mFinishedTrackCount = 0;

		matrix mat2 = app->mCarPooler->getPoolTransform(0, 0.1 , -1, false);
		mat2.m[12] += -138 - 2.0;
		mat2.m[14] += 6.0;

		app->mAIRaceCars[0]->getVehicle()->setTransform(mat2);
		app->mAIRaceCars[0]->mDesiredLane = -1;
		app->mAIRaceCars[0]->mPreviousLane = -1;
		app->mAIRaceCars[0]->mPreviousTrackIndex = 0;
		app->mAIRaceCars[0]->mFakeUserCar = true;
		app->mAIRaceCars[0]->clearEffects();
	}
	if (gScreenShotMode == 5)
	{
		app->mAIRaceCars[0]->addToPhy();
		app->mAIRaceCars[0]->getVehicle()->setDistanceTraveled(0.0f);

		app->mAIRaceCars[0]->getVehicle()->setCurrentNitro(8.0f);
		app->mAIRaceCars[0]->getVehicle()->setNitroOn(false);
		app->mAIRaceCars[0]->mWillBePooled = false;
		app->mAIRaceCars[0]->getVehicle()->mCrushed = false;
		app->mAIRaceCars[0]->getVehicle()->mOutOfRace = false;
		app->mAIRaceCars[0]->mFinishedLapCount = 0;
		app->mAIRaceCars[0]->mFinishedTrackCount = 0;

		matrix mat2 = app->mCarPooler->getPoolTransform(0, 0.1 , 1, false);
	
		matrix matrot;
		matrot.rotateY(3.14 / 15.0);
		mat2 = mat2 * matrot;

		mat2.m[12] += 2.55/* - 4*/;
		mat2.m[14] -= 3.4 ;

		app->mAIRaceCars[0]->getVehicle()->setTransform(mat2);
		app->mAIRaceCars[0]->mDesiredLane = -1;
		app->mAIRaceCars[0]->mPreviousLane = -1;
		app->mAIRaceCars[0]->mPreviousTrackIndex = 0;
		app->mAIRaceCars[0]->mFakeUserCar = true;
		app->mAIRaceCars[0]->clearEffects();
	}
	if (gScreenShotMode == 2)
	{
		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{
			app->mAIRaceCars[i]->addToPhy();
			app->mAIRaceCars[i]->getVehicle()->setDistanceTraveled(0.0f);

			app->mAIRaceCars[i]->getVehicle()->setCurrentNitro(8.0f);
			app->mAIRaceCars[i]->getVehicle()->setNitroOn(false);
			app->mAIRaceCars[i]->mWillBePooled = false;
			app->mAIRaceCars[i]->getVehicle()->mCrushed = false;
			app->mAIRaceCars[i]->getVehicle()->mOutOfRace = false;
			app->mAIRaceCars[i]->mFinishedLapCount = 0;
			app->mAIRaceCars[i]->mFinishedTrackCount = 0;

			matrix mat2 = app->mCarPooler->getPoolTransform(0, 0.1 , -1, false);
			mat2.m[12] = ((i + 1)* 20.0f);
			mat2.m[14] = 0.0f;
			if ( i == 0)
			{
				mat2.m[12] = -24;
				mat2.m[14] = 2.0;
			}
			else if ( i == 1)
			{
				mat2.m[12] = -20;
				mat2.m[14] = -4.0;
			}
			else
			{
				mat2.m[12] = 0;
				mat2.m[14] = 0.0;
			}


			app->mAIRaceCars[i]->getVehicle()->setTransform(mat2);
			app->mAIRaceCars[i]->mDesiredLane = -1;
			app->mAIRaceCars[i]->mPreviousLane = -1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 0;
			app->mAIRaceCars[i]->mFakeUserCar = true;
			app->mAIRaceCars[i]->clearEffects();

			if (i == 0)
			{
				app->mAIRaceCars[i]->getVehicle()->setNitroOn(true);
				app->mAIRaceCars[i]->getVehicle()->setNitroExtOn(true);
			}
			app->mAIRaceCars[i]->getVehicle()->setBrake(1.0);

		}
	}
	if (gScreenShotMode == 3)
	{
		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{
			app->mAIRaceCars[i]->addToPhy();
			app->mAIRaceCars[i]->getVehicle()->setDistanceTraveled(0.0f);

			app->mAIRaceCars[i]->getVehicle()->setCurrentNitro(8.0f);
			app->mAIRaceCars[i]->getVehicle()->setNitroOn(false);
			app->mAIRaceCars[i]->mWillBePooled = false;
			app->mAIRaceCars[i]->getVehicle()->mCrushed = false;
			app->mAIRaceCars[i]->getVehicle()->mOutOfRace = false;
			app->mAIRaceCars[i]->mFinishedLapCount = 0;
			app->mAIRaceCars[i]->mFinishedTrackCount = 0;

			matrix mat2 = app->mCarPooler->getPoolTransform(305, 0.1 , -1, false);

			if ( i == 0)
			{
				mat2.m[12] += -3.0;
				mat2.m[14] += 5.5;
			}
			else if ( i == 1)
			{
				mat2.m[12] = -20;
				mat2.m[14] = -4.0;
			}
			else
			{
				mat2.m[12] = 0;
				mat2.m[14] = 0.0;
			}


			app->mAIRaceCars[i]->getVehicle()->setTransform(mat2);
			app->mAIRaceCars[i]->mDesiredLane = -1;
			app->mAIRaceCars[i]->mPreviousLane = -1;
			app->mAIRaceCars[i]->mPreviousTrackIndex = 0;
			app->mAIRaceCars[i]->mFakeUserCar = true;
			app->mAIRaceCars[i]->clearEffects();

			if (i == 0)
			{
				app->mAIRaceCars[i]->getVehicle()->setNitroOn(true);
				app->mAIRaceCars[i]->getVehicle()->setNitroExtOn(true);
			}
			app->mAIRaceCars[i]->getVehicle()->setBrake(1.0);
		}
	}
	if (gScreenShotMode == 4)
	{
		addRaceAndTrafficCarsToPhy();

		for (int i = 0; i < app->mNumberOfRaceCars; i++)
		{

			if ( i == 0)
			{

				app->mAIRaceCars[i]->avatarTexture = fileManager::loadTexture("out/p1.jpg");
			}

			if ( i == 1)
			{
				matrix mat2 = app->mCarPooler->getPoolTransform(0, 0.6 , 1, false);
				app->mAIRaceCars[i]->getVehicle()->setTransform(mat2);
				app->mAIRaceCars[i]->avatarTexture = fileManager::loadTexture("out/p2.jpg");
			}

			if ( i == 2)
			{
				matrix mat2 = app->mCarPooler->getPoolTransform(0, 0.6 , -1, false);
				app->mAIRaceCars[i]->getVehicle()->setTransform(mat2);
				app->mAIRaceCars[i]->avatarTexture = fileManager::loadTexture("out/p3.jpg");
			}

		}
	}

	addUserCarToPhy();

	if (gScreenShotMode == 1)
	{
		matrix mat = app->mCarPooler->getPoolTransform(0, 0.1 , 1, false);
		matrix matrot;
		matrot.rotateY(3.14 / 7.0);
		mat = mat * matrot;
		mat.m[12] += 3.0 - 138;
		mat.m[14] += 11.0;
		app->mUserCar->getVehicle()->setTransform(mat);
		app->mUserCar->getVehicle()->setNitroOn(true);

		app->mUserCar->getCarGraphics()->mColor = vec4(0.7,0.7,0.7,1.0);
		app->mUserCar->getVehicle()->mContactPoints.clear();
		//app->mUserCar->getVehicle()->mContactPoints.push_back(vec3(-2, 0, -2));

	}

	if (gScreenShotMode == 2)
	{
		matrix mat = app->mCarPooler->getPoolTransform(0, 0.1 , 1, false);
		matrix matrot;
		matrot.rotateY(3.14 / 20.0);
		mat = mat * matrot;
		mat.m[12] = -30;
		mat.m[14] = 0.0;
		app->mUserCar->getVehicle()->setTransform(mat);
		//app->mUserCar->getVehicle()->setNitroOn(true);

		app->mUserCar->getCarGraphics()->mColor = vec4(0.1,0.1,0.1,1.0);
		app->mUserCar->getVehicle()->mContactPoints.clear();
		//app->mUserCar->getVehicle()->mContactPoints.push_back(vec3(-2, 0, -2));

	}
	if (gScreenShotMode == 3)
	{
		matrix mat = app->mCarPooler->getPoolTransform(305, 0.1 , 1, false);
		matrix matrot;
		matrot.rotateY(3.14 / 25.0);
		mat = mat * matrot;
		mat.m[14] += 2.2;
		//mat.m[12] = -30;
		//mat.m[14] = 0.0;
		app->mUserCar->getVehicle()->setTransform(mat);
		app->mUserCar->getVehicle()->setNitroOn(true);
		app->mUserCar->getVehicle()->setNitroExtOn(true);

		//app->mUserCar->getCarGraphics()->mColor = vec4(0.7,0.7,0.7,1.0);
		app->mUserCar->getVehicle()->mContactPoints.clear();
		app->mUserCar->getVehicle()->mContactPoints.push_back(vec3(-2, 0, 2));
		app->mUserCar->getVehicle()->mContactPoints.push_back(vec3(-2, 0, -2));
		app->mUserCar->getVehicle()->setBrake(1.0);
	}
	if (gScreenShotMode == 4)
	{

		app->mUserCar->avatarTexture = fileManager::loadTexture("out/p4.jpg");
	}
	if (gScreenShotMode == 5)
	{
		app->mUserCar->getCarGraphics()->mColor = vec4(0.75,0.3,0.85,1.0);
		app->mUserCar->getVehicle()->setNitroOn(true);
		app->mUserCar->getVehicle()->setNitroExtOn(true);

		matrix matrot;
		matrot.rotateY(3.14 / 60.0);
		

		matrix mat = app->mUserCar->getVehicle()->getTransform();

		mat = mat * matrot;


		//mat.m[12] -= 4;
		mat.m[14] -= 1.4;

			app->mUserCar->getVehicle()->setTransform(mat);
	}
	setUserCarLimits();

	setRaceAndTrafficCarLimits(mCurrentLevel);

	finalizeInit();



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::prepareCareerRace()
{

	// load RaceCar Resources
	loadRaceCars(mCurrentLevel); 
	// load TrafficCar Resources
	loadTrafficCars();

	addRaceAndTrafficCarsToPhy();

	addUserCarToPhy();

	setUserCarLimits();

	setRaceAndTrafficCarLimits(mCurrentLevel);

	finalizeInit();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::prepareMultiplayerRace()
{
	// load multiplayer Resources
	loadMultiPlayerCars(); 

	// load TrafficCar Resources
	loadTrafficCars();

	addRaceAndTrafficCarsToPhy();

	addUserCarToPhy();

	setUserCarLimits();

	setRaceAndTrafficCarLimits(mCurrentLevel);

	finalizeInit();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::prepareRandomRace()
{

	// load RaceCar Resources
	loadRaceCars(mCurrentLevel); 
	// load TrafficCar Resources
	loadTrafficCars();

	addRaceAndTrafficCarsToPhy();

	addUserCarToPhy();

	setUserCarLimits();

	setRaceAndTrafficCarLimits(mCurrentLevel);

	finalizeInit();

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void gameModeManager::prepareRace()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mCarPooler->reset();
	mCarsToPool.clear();
	mGameMessages.clear();

	mGameEndViewEnabled = false;

#ifdef SCREEN_SHOT_MODE
	prepareScreenShotRace();
#else 

	if (mCurrentGameMode == RANDOM_RACE_MODE)
	{
		prepareRandomRace();
	}
	else if (mCurrentGameMode == CAREER_RACE_MODE)
	{
		prepareCareerRace();		
	}

	else if (mCurrentGameMode == ONLINE_RACE_MODE)
	{
		prepareMultiplayerRace();
	}



#endif


}
