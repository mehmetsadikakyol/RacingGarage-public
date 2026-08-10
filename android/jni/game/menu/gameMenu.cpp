
#include "gameMenu.h"
#include "../UltimateRaceApp.h"
#include "../../msA/Graphics/shaderDB.h"
#include "../scoreCalculater.h"
#include "../careerFactory.h"

extern int gScreenShotMode;

void camera_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (!app->mGameModeManager->getCrashView())
	{
		if (app->mProfile->mViewType == 0)
			app->mProfile->mViewType = 1;		
		else
			app->mProfile->mViewType = 0;
	}
}

void turnleft_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->mSteerButtonsTouched = 1;
}

void turnleft_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->mSteerButtonsTouched = 0;
}

void turnright_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->mSteerButtonsTouched = 2;
}

void turnright_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->mSteerButtonsTouched = 0;
}

void nos_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
	men->mNosHandled = false;
}
void nos_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
	if (men->mNosHandled)
	{
		return;
	}
	

	if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE)
	{
		gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);
		if (currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{
			if (!app->mGameModeManager->mNitroEnabled)
			{
				return;
			}
		}
	}

	if (app->mUserCar->getVehicle()->getCurrentGear() >= 1 && !app->mUserCar->getVehicle()->mIsInAir && !app->mGameModeManager->getCrashView())
	{
		if (!app->mUserCar->getVehicle()->getNitroOn())
		{						
			app->mUserCar->getVehicle()->setNitroOn(true);
			engine::getInstance()->mSoundManager->playSound(9);
		}
		else if (!app->mUserCar->getVehicle()->getNitroExtOn())
		{
			app->mUserCar->getVehicle()->setNitroExtOn(true);
			engine::getInstance()->mSoundManager->playSound(9);
		}
		else
		{
			app->mUserCar->getVehicle()->setNitroExtOn(false);
			app->mUserCar->getVehicle()->setNitroOn(false);
			//engine::getInstance()->mSoundManager->playSound(9);
		}
		men->mNosHandled = true;
	}

	
}

void pause_click()
{
	

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));
    
    if (!app->mGameModeManager->mGameEndViewEnabled)
    {
        
        engine::getInstance()->pause();

        men->buttonResume->mVisible = true;
        men->buttonExit->mVisible = true;
        men->imagePopUpBack->mVisible = true;

        app->reqBanner = 1;

        if (app->mCurrentGameMode != ONLINE_RACE_MODE)
        {
            men->buttonRestart->mVisible = true;
        }
        else
        {
            men->buttonRestart->mVisible = false;
        }
    }

}

void resume_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));

	app->reqBanner = 2;
    
    // what a fake
    men->buttonResume->mPressed = men->buttonResume->mUp = true;
    
	engine::getInstance()->resume();


	men->buttonResume->mVisible = false;
	men->buttonExit->mVisible = false;
	men->buttonRestart->mVisible = false;
	men->imagePopUpBack->mVisible = false;

	app->mGameModeManager->mPhyPauseTimer = 0.0f;
	app->mGameModeManager->mTimerCounter = 0;



	app->mPhyPaused = true;
}

void exit_click()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	engine::getInstance()->mSoundManager->playSound(0);

	app->enableMenu();

	//app->setMenu(gui::MainMenu);
	app->setMenu(gui::GameEndMenu);

	app->mUserCar->getVehicle()->mPhyDisabledTime = 0.0f;
	app->mCurrentStatus = UltimateRaceApp::MenuStatus;
	renderer::getInstance()->mRenderShadows = true;

	app->mGameModeManager->setCrashView(false);


	app->mPhyPaused = false;

	engine::getInstance()->resume();

	engine::getInstance()->mSoundManager->stopAllSounds();
	engine::getInstance()->mSoundManager->pauseMediaPlayer();
	engine::getInstance()->mSoundManager->playSound(2);

	app->mTerrain->unload();

	engine::getInstance()->mPhysics->clear();
}

void recover_click()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	// TODO choose empty line
	matrix mat /*= app->mCarPooler->getPoolTransform(app->mUserCar->mPreviousPart, app->mUserCar->mPreviousIndex, 1, false)*/;

	app->mUserCar->getVehicle()->setTransform(mat);

	app->mUserCar->getVehicle()->mPhyDisabledTime = 3.0;

}



void brake_on()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));

	if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE)
	{
		gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);
		if (currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{
			if (!app->mGameModeManager->mBrakeEnabled)
			{
				return;
			}
		}
	}


	app->mUserCar->getVehicle()->setBrake(1.0);

	app->mUserCar->getVehicle()->setNitroOn(false);
	app->mUserCar->getVehicle()->setNitroExtOn(false);
	

}

void brake_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));

	app->mUserCar->getVehicle()->setBrake(0.0);


}

void restart_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));

	app->reqBanner = 2;

	app->mUserCar->getVehicle()->mPhyDisabledTime = 0.0f;
	app->mGameModeManager->setCrashView(false);

	engine::getInstance()->mSoundManager->stopAllSounds();
	engine::getInstance()->mSoundManager->pauseMediaPlayer();

	//engine::getInstance()->resume();
	{
		engine::getInstance()->mPaused = false;
        renderer::getInstance()->resetTiming();

        renderer::getInstance()->setTiming();

        shaderDB::setScreenFactor(1.0f);

        engine::getInstance()->mGuiManager->mPaused = false;
        app->mPaused = false;
		app->mPhyPaused = false;
	}

	engine::getInstance()->mPhysics->clear();


	app->mProfile->mGold += scoreCalculater::getTotalGoldScore();
	app->mProfile->mGem += scoreCalculater::getTotalGemScore();
	app->mProfile->mTotalDistanceTraveled += app->mUserCar->getVehicle()->getDistanceTraveled();

	app->mProfile->mTotalRaceCount ++;

	app->mProfile->saveProfile();

	app->mGameModeManager->setRestartActive(true);
	app->mCurrentStatus = UltimateRaceApp::LoadLevelStatus;

}

void updateGameMenuComponents()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameMenu* men = dynamic_cast<gameMenu*>(app->mGui->getMenu(gui::GameMenu));

	float langoffset = 0.0f;
	if (guiStrings::getCurrentLang() == 1)
		langoffset = 1.0f;

	if (app->mCurrentGameMode != ONLINE_RACE_MODE)
	{
		men->resizeButton(0.12f, 3.2f + langoffset, 0.5f, 0.35f, men->buttonResume);
		men->resizeButton(0.12f, 3.2f + langoffset, 0.5f, 0.5f, men->buttonRestart);
		men->resizeButton(0.12f, 3.2f + langoffset, 0.5f, 0.65f, men->buttonExit);
	}
	else
	{
		men->resizeButton(0.12f, 3.2f + langoffset, 0.5f, 0.4f, men->buttonResume);
		men->resizeButton(0.12f, 3.2f + langoffset, 0.5f, 0.6f, men->buttonExit);
	}

	if (app->mProfile->mControlType == 1)
	{
		men->buttonBrake->mVisible = false;
		men->buttonNos->mVisible = false;

		men->buttonTurnRight->mVisible = true;
		men->buttonTurnLeft->mVisible = true;
		men->buttonSmallBrake1->mVisible = true;
		men->buttonSmallBrake2->mVisible = true;
		men->buttonSmallNos1->mVisible = true;
		men->buttonSmallNos2->mVisible = true;
		
	}
	else
	{
		men->buttonBrake->mVisible = true;
		men->buttonNos->mVisible = true;
		
		men->buttonTurnRight->mVisible = false;
		men->buttonTurnLeft->mVisible = false;
		men->buttonSmallBrake1->mVisible = false;
		men->buttonSmallBrake2->mVisible = false;
		men->buttonSmallNos1->mVisible = false;
		men->buttonSmallNos2->mVisible = false;
	}
}

gameMenu::gameMenu(int w, int h):
baseMenu(w, h)
{

}

void gameMenu::createComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	float addOffset = 0.0f;

	//if (app->mProfile->mProVersion == 0)
	//	addOffset = 0.08f;

	buttonPause = createGameButton(0.13125f, 1.0f, 0.94f , 0.16f + addOffset, 0.001f);
	buttonPause->setTextureName(0, "assets/gui/images/pause.png");
	buttonPause->setDownTextureName("assets/gui/images/pause.png");
	buttonPause->mClick = pause_click;
	buttonPause->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonPause);


	buttonCamera = createGameButton(0.15f, 1.0f, 0.93f , 0.3f + addOffset, 0.001f);
	buttonCamera->setTextureName(0, "assets/gui/images/camera.png");
	buttonCamera->setDownTextureName("assets/gui/images/camera.png");
	buttonCamera->mClick = camera_click;
	buttonCamera->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonCamera);

	imageSpeedBack = createImage(0.065, 4.1f, 0.895, 0.0525 + addOffset, 0.02f,"assets/gui/images/textback.png");

	imageTimeBack = createImage(0.065, 3.8f, 0.0905, 0.0525+ addOffset, 0.02f,"assets/gui/images/textbackr.png");
	imageReverseTimeBack = createImage(0.065, 3.8f, 0.0905, 0.1325 + addOffset, 0.02f,"assets/gui/images/textbackr.png");
	
	imagePosBack = createImage(0.065, 2.2f, 0.06, 0.1325 + addOffset, 0.02f,"assets/gui/images/textbackr.png");

	buttonBrake = createGameButton(0.24f, 1.0f, 0.1f , 0.80f, 0.001f);
	buttonBrake->setTextureName(0, "assets/gui/images/brake.png");
	buttonBrake->setDownTextureName("assets/gui/images/brakedown.png");
	buttonBrake->mTouchOn = brake_on;
	buttonBrake->mTouchUp = brake_up;
	buttonBrake->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonBrake);

	buttonSmallBrake1 = createGameButton(0.16f, 1.0f, 0.09f , 0.89f, 0.001f);
	buttonSmallBrake1->setTextureName(0, "assets/gui/images/brake.png");
	buttonSmallBrake1->setDownTextureName("assets/gui/images/brakedown.png");
	buttonSmallBrake1->mTouchOn = brake_on;
	buttonSmallBrake1->mTouchUp = brake_up;
	buttonSmallBrake1->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonSmallBrake1);

	buttonSmallBrake2 = createGameButton(0.16f, 1.0f, 0.91f , 0.89f, 0.001f);
	buttonSmallBrake2->setTextureName(0, "assets/gui/images/brake.png");
	buttonSmallBrake2->setDownTextureName("assets/gui/images/brakedown.png");
	buttonSmallBrake2->mTouchOn = brake_on;
	buttonSmallBrake2->mTouchUp = brake_up;
	buttonSmallBrake2->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonSmallBrake2);

	buttonNos = createGameButton(0.24f, 1.0f, 0.9f , 0.80f, 0.001f);
	buttonNos->setTextureName(0, "assets/gui/images/nos.png");
	buttonNos->setDownTextureName("assets/gui/images/nosdown.png");
	buttonNos->mTouchDown = nos_down;	
	buttonNos->mTouchUp = nos_up;	
	buttonNos->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonNos);

	buttonSmallNos1 = createGameButton(0.16f, 1.0f, 0.91f , 0.52f, 0.001f);
	buttonSmallNos1->setTextureName(0, "assets/gui/images/nos.png");
	buttonSmallNos1->setDownTextureName("assets/gui/images/nosdown.png");
	buttonSmallNos1->mTouchDown = nos_down;	
	buttonSmallNos1->mTouchUp = nos_up;	
	buttonSmallNos1->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonSmallNos1);

	buttonSmallNos2 = createGameButton(0.16f, 1.0f, 0.09f , 0.52f, 0.001f);
	buttonSmallNos2->setTextureName(0, "assets/gui/images/nos.png");
	buttonSmallNos2->setDownTextureName("assets/gui/images/nosdown.png");
	buttonSmallNos2->mTouchDown = nos_down;	
	buttonSmallNos2->mTouchUp = nos_up;	
	buttonSmallNos2->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonSmallNos2);

	buttonTurnLeft = createGameButton(0.21f, 1.1f, 0.08f , 0.7f, 0.001f);
	buttonTurnLeft->setTextureName(0, "assets/gui/images/turnleft.png");
	buttonTurnLeft->setDownTextureName("assets/gui/images/turnleftdown.png");
	buttonTurnLeft->mTouchOn = turnleft_down;
	buttonTurnLeft->mTouchUp = turnleft_up;
	buttonTurnLeft->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonTurnLeft);

	buttonTurnRight = createGameButton(0.21f, 1.1f, 0.92f , 0.7f, 0.001f);
	buttonTurnRight->setTextureName(0, "assets/gui/images/turnright.png");
	buttonTurnRight->setDownTextureName("assets/gui/images/turnrightdown.png");
	buttonTurnRight->mTouchOn = turnright_down;
	buttonTurnRight->mTouchUp = turnright_up;
	buttonTurnRight->mDisableDepth = true;
	engine::getInstance()->mGuiManager->addComponent(buttonTurnRight);


	progressBarNitro = new progressBar(0.3, 0.035 + addOffset, 0.4, 0.05, 0.001f);
	progressBarNitro->setMax(20.0f);
	engine::getInstance()->mGuiManager->addComponent(progressBarNitro);


	imagePopUpBack = new image(0.3f, 0.2f, 0.4f, 0.6f, 0.005f );
	imagePopUpBack->setTextureName(0, "assets/gui/images/gamemenuback.png");
	imagePopUpBack->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(imagePopUpBack);


	
	buttonResume = createButton(0.12f, 3.2f, 0.5f, 0.4f, 0.0005f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonResume->mText = guiStrings::getString(25);
	buttonResume->mEnabledOnPause = true;
	buttonResume->mClick = resume_click;

	buttonExit = createButton(0.12f, 3.2f, 0.5f, 0.6f, 0.0005f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonExit->mText = guiStrings::getString(26);
	buttonExit->mEnabledOnPause = true;
	buttonExit->mClick = exit_click;

	buttonRestart = createButton(0.12f, 3.2f, 0.5f, 0.6f, 0.0005f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonRestart->mText = guiStrings::getString(80);
	buttonRestart->mEnabledOnPause = true;
	buttonRestart->mClick = restart_click;


	

	disable();
}

void gameMenu::onLanguageChanged()
{
	buttonResume->mText = guiStrings::getString(25);
	buttonExit->mText = guiStrings::getString(26);
	buttonRestart->mText = guiStrings::getString(80);
}

void gameMenu::enable()
{
	if (!mEnabled)
	{
		mNosHandled = false;
#ifdef SCREEN_SHOT_MODE
		if (gScreenShotMode == 1|| gScreenShotMode == 5)		
		return;
#endif

		updateGameMenuComponents();

		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		mEnabled = true;


		buttonPause->mVisible = true;		
		buttonCamera->mVisible = true;

	

		progressBarNitro->mVisible = true;
		buttonBrake->mDown = false;
		
		gameLevel currentLevel;
		if (app->mGameModeManager->mCurrentGameMode == CAREER_RACE_MODE)
			currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

		imageSpeedBack->mVisible = true;

		if (app->mGameModeManager->mCurrentGameMode != CAREER_RACE_MODE || currentLevel.mChallengeType != ChallengeType_TUTORIAL)
		{
			imageTimeBack->mVisible = true;

			if (app->mGameModeManager->mCurrentGameMode == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
			{
				imageReverseTimeBack->mVisible = true;
			}
			else
			{
				imagePosBack->mVisible = true;
			}			
		}
	
		

	}
}

void gameMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;

		buttonPause->mVisible = false;		
		buttonBrake->mVisible = false;
		buttonSmallBrake1->mVisible = false;
		buttonSmallBrake2->mVisible = false;
		buttonSmallNos1->mVisible = false;
		buttonSmallNos2->mVisible = false;
		buttonNos->mVisible = false;
		imageSpeedBack->mVisible = false;
		imageTimeBack->mVisible = false;
		imageReverseTimeBack->mVisible = false;
		progressBarNitro->mVisible = false;
		imagePosBack->mVisible = false;
		buttonCamera->mVisible = false;
		buttonTurnRight->mVisible = false;
		buttonTurnLeft->mVisible = false;

		buttonResume->mVisible = false;
		buttonExit->mVisible = false;
		buttonRestart->mVisible = false;
		imagePopUpBack->mVisible = false;

		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		buttonBrake->mDown = false;
		buttonSmallBrake1->mDown = false;
		buttonSmallBrake2->mDown = false;
		app->mUserCar->getVehicle()->setBrake(0.0f);

	}
}

void gameMenu::back()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (!app->mPaused)
		pause_click();
}


