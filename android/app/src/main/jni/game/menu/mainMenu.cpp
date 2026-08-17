
#include "mainMenu.h"
#include "../UltimateRaceApp.h"
#include "../../msA/Util/profileRepository.h"




void signin_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqSignOperation = 1;
}

void signout_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqSignOperation = 2;
}




void play_click()
{

	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PlayMenu);
    
    app->reqBanner = 2;
}

void play_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelPlay->mDownOverrided = true;
	men->buttonPlay->mDownOverrided = true;
}

void play_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelPlay->mDownOverrided = false;
	men->buttonPlay->mDownOverrided = false;
}

void profile_click()
{

	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::ProfileMenu);

	app->mDriverEditTextVisibilityRequest = 1;
    
    app->reqBanner = 2;
}

void profile_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelProfile->mDownOverrided = true;
	men->buttonProfile->mDownOverrided = true;
}

void profile_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelProfile->mDownOverrided = false;
	men->buttonProfile->mDownOverrided = false;
}

void garage_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::GarageMenu);
    
    app->reqBanner = 2;
}

void garage_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelGarage->mDownOverrided = true;
	men->buttonGarage->mDownOverrided = true;
}

void garage_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelGarage->mDownOverrided = false;
	men->buttonGarage->mDownOverrided = false;
}


void highscores_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (app->mSignedIn == 1)
		app->reqHighScores = 1;
	else
		app->reqSignOperation = 1;

}

void highscores_down()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelHighScores->mDownOverrided = true;
	men->buttonHighScores->mDownOverrided = true;
}

void highscores_up()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	men->labelHighScores->mDownOverrided = false;
	men->buttonHighScores->mDownOverrided = false;
}

void moreapps_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
	app->reqMoreapps = 1;

	men->mMoreAppsReady = false;

	//men->buttonMoreApps->mVisible = false;
}



void gotobonus_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::DayBonusMenu);

	app->reqBanner = 2;
}

void gotopurchase_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PurchaseMenu);

	app->reqBanner = 2;
}

void installfreeyes_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->buttonYes->mVisible = false;
	men->buttonNo->mVisible = false;
	men->imagePopUpBack->mVisible = false;
	men->exitInfo->mVisible = false;

	app->reqExit = 3;
}

void installfreeno_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->reqExit = 2;
}

void exitfromgame_click()
{
	
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	//only chartoost
	if ( profileRepository::getAdd2Ready() == 1)
	{
		men->buttonYes->mClick = installfreeyes_click;

		men->buttonNo->mClick = installfreeno_click;

		men->exitInfo->mText = guiStrings::getString(124);

		float w, h;
		men->mFont->getTextSize(men->exitInfo->mText, &w, &h);
		float x = 0.5 - (w /  (float)men->mWidth) * 0.5;
		men->exitInfo->mLeft = x;


	}
	else
	{
		installfreeno_click();
	}
	
}




void dontexitfromgame_click()
{
	engine::getInstance()->resume();

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->buttonYes->mVisible = false;
	men->buttonNo->mVisible = false;
	men->imagePopUpBack->mVisible = false;
	men->exitInfo->mVisible = false;
}

void askForExit()
{
	engine::getInstance()->pause();

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	mainMenu* men = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));

	men->buttonYes->mVisible = true;
	men->buttonNo->mVisible = true;
	men->imagePopUpBack->mVisible = true;
	men->exitInfo->mVisible = true;
}


mainMenu::mainMenu(int w, int h):
baseMenu(w, h)
{
	mMoreAppsReady = false;
	buttonSignIn = NULL;
}

void mainMenu::createComponents()
{
	float h = 0.5f;
	float w = ((h * (float)mHeight) * 1.0f) / (float)mWidth;

	imageHeader = new image(0.95f - w, 0.08f, w, h, 0.1f );
	imageHeader->setTextureName(0, "assets/textures/title.png");
	engine::getInstance()->mGuiManager->addComponent(imageHeader);

	imageHeader2 = new image(0.95f - w, 0.08f, w, h, 0.09f );
	imageHeader2->setTextureName(0, "assets/textures/titleglow.png");
	imageHeader2->mBlendType = BlendType_ONE;
	engine::getInstance()->mGuiManager->addComponent(imageHeader2);

	
	buttonMoreApps = createButton(0.15f, 1.0f, 0.92 , 0.88 , 0.08f,  "assets/gui/images/freeapps.png", "assets/gui/images/freeapps.png");
	buttonMoreApps->mClick = moreapps_click;

	buttonGoToPurchaseMenu = createButton(0.11f, 1.0f, 0.93 , 0.72 , 0.08f,  "assets/gui/images/message.png", "assets/gui/images/message.png");
	buttonGoToPurchaseMenu->mClick = gotopurchase_click;

	buttonGoToBonusMenu = createButton(0.11f, 1.0f, 0.93 , 0.72 , 0.08f,  "assets/gui/images/message.png", "assets/gui/images/message.png");
	buttonGoToBonusMenu->mClick = gotobonus_click;

	float vStart = 0.22;
	float voffset = 0.18;
	float hStart = 0.12;



	labelPlay = new label(hStart + 0.08 , vStart + voffset * 0.0, guiStrings::getString(4));
	labelPlay->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelPlay->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	labelPlay->mFont = mFont;
	labelPlay->mClick = play_click;
	labelPlay->mTouchDown = play_down;
	labelPlay->mTouchUp = play_up;
	engine::getInstance()->mGuiManager->addComponent(labelPlay);

	buttonPlay = createButton(0.2f, 1.0f, hStart , vStart + voffset * 0.0 + 0.03, 0.08f,  "assets/gui/images/play.png", "assets/gui/images/playdown.png");
	buttonPlay->mClick = play_click;
	buttonPlay->mTouchDown = play_down;
	buttonPlay->mTouchUp = play_up;



	labelProfile = new label(hStart + 0.08 , vStart + voffset * 2.0, guiStrings::getString(1));
	labelProfile->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelProfile->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	labelProfile->mFont = mFont;
	labelProfile->mClick = profile_click;
	labelProfile->mTouchDown = profile_down;
	labelProfile->mTouchUp = profile_up;
	engine::getInstance()->mGuiManager->addComponent(labelProfile);

	buttonProfile = createButton(0.2f, 1.0f, hStart , vStart + voffset * 2.0 + 0.03, 0.08f,  "assets/gui/images/profile.png", "assets/gui/images/profiledown.png");
	buttonProfile->mClick = profile_click;
	buttonProfile->mTouchDown = profile_down;
	buttonProfile->mTouchUp = profile_up;

	labelGarage = new label(hStart + 0.08 , vStart + voffset * 1.0, guiStrings::getString(2));
	labelGarage->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGarage->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	labelGarage->mFont = mFont;
	labelGarage->mClick = garage_click;
	labelGarage->mTouchDown = garage_down;
	labelGarage->mTouchUp = garage_up;
	engine::getInstance()->mGuiManager->addComponent(labelGarage);

	buttonGarage = createButton(0.2f, 1.0f, hStart , vStart + voffset * 1.0 + 0.03, 0.08f,  "assets/gui/images/garage.png", "assets/gui/images/garagedown.png");
	buttonGarage->mClick = garage_click;
	buttonGarage->mTouchDown = garage_down;
	buttonGarage->mTouchUp = garage_up;


	labelHighScores = new label(hStart + 0.08, vStart + voffset * 3.0, guiStrings::getString(3));
	labelHighScores->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHighScores->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	labelHighScores->mFont = mFont;
	labelHighScores->mClick = highscores_click;
	labelHighScores->mTouchDown = highscores_down;
	labelHighScores->mTouchUp = highscores_up;
	engine::getInstance()->mGuiManager->addComponent(labelHighScores);

	buttonHighScores = createButton(0.2f, 1.0f, hStart, vStart + voffset * 3.0 + 0.03, 0.08f,  "assets/gui/images/highscores.png", "assets/gui/images/highscoresdown.png");
	buttonHighScores->mClick = highscores_click;
	buttonHighScores->mTouchDown = highscores_down;
	buttonHighScores->mTouchUp = highscores_up;

	buttonSignIn = createGameButton(0.07f, 2.5858f, 0.91f, 0.55f, 0.08f);
	buttonSignIn->setTextureName(0, "assets/gui/images/signin.png");
	buttonSignIn->setDownTextureName("assets/gui/images/signin.png");
	buttonSignIn->updateUV(0.0, 0.0,1.0, 0.3868);
	buttonSignIn->setDefaultUV(0.0, 0.0,1.0, 0.3868);
	buttonSignIn->setDownUV(0.0, 0.5,1.0, 0.8868);
	buttonSignIn->mClick = signin_click;

	buttonSignOut = createGameButton(0.07f, 2.5858f, 0.91f, 0.55f, 0.08f);
	buttonSignOut->setTextureName(0, "assets/gui/images/signout.png");
	buttonSignOut->setDownTextureName("assets/gui/images/signout.png");
	buttonSignOut->updateUV(0.0, 0.0,1.0, 0.3868);
	buttonSignOut->setDefaultUV(0.0, 0.0,1.0, 0.3868);
	buttonSignOut->setDownUV(0.0, 0.5,1.0, 0.8868);
	buttonSignOut->mClick = signout_click;


	imagePopUpBack = new image(0.3f, 0.3f, 0.4f, 0.4f, 0.005f );
	imagePopUpBack->setTextureName(0, "assets/gui/images/gamemenuback.png");
	imagePopUpBack->mEnabledOnPause = true;
	engine::getInstance()->mGuiManager->addComponent(imagePopUpBack);

	exitInfo =  createLabel(mFont, 0.5, 0.42, guiStrings::getString(123));
	exitInfo->mEnabledOnPause = true;

	buttonYes = createButton(0.12f, 2.1f, 0.58f, 0.58f, 0.0005f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonYes->mText = guiStrings::getString(125);
	buttonYes->mEnabledOnPause = true;
	buttonYes->mClick = exitfromgame_click;

	buttonNo = createButton(0.12f, 2.1f, 0.42f, 0.58f, 0.0005f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonNo->mText = guiStrings::getString(126);
	buttonNo->mEnabledOnPause = true;
	buttonNo->mClick = dontexitfromgame_click;

	

	

	engine::getInstance()->mSoundManager->playSound(2);



	disable();
}

void mainMenu::onLanguageChanged()
{	
	labelPlay->mText = guiStrings::getString(4);
	labelProfile->mText = guiStrings::getString(1);
	labelGarage->mText = guiStrings::getString(2);
	labelHighScores->mText = guiStrings::getString(3);


	exitInfo->mText = guiStrings::getString(123);
	buttonYes->mText = guiStrings::getString(125);
	buttonNo->mText = guiStrings::getString(126);

	float w, h;
	mFont->getTextSize(exitInfo->mText, &w, &h);
	float x = 0.5 - (w /  (float)mWidth) * 0.5;
	exitInfo->mLeft = x;
	
}

void mainMenu::enablePurchaseShortCutIfAvailable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	if ((app->mProfile->mPlayedDayCount >= 3 && app->mProfile->mRewardedDayCount < 3) ||
		(app->mProfile->mPlayedDayCount >= 5 && app->mProfile->mRewardedDayCount < 5) ||
        (app->mProfile->mPlayedDayCount >= 7 && app->mProfile->mRewardedDayCount < 7) ||
        (app->mProfile->mPlayedDayCount >= 10 && app->mProfile->mRewardedDayCount < 10) ||
		(app->mProfile->mPlayedDayCount >= 15 && app->mProfile->mRewardedDayCount < 15))
	{
		dayBonusMenu* men = dynamic_cast<dayBonusMenu*>(app->mGui->getMenu(gui::DayBonusMenu));
		men->mCurrentBonusDay = 3;

		if (app->mProfile->mPlayedDayCount >= 3 && app->mProfile->mRewardedDayCount < 3)
			men->mCurrentBonusDay = 3;
		else if (app->mProfile->mPlayedDayCount >= 5 && app->mProfile->mRewardedDayCount < 5)
			men->mCurrentBonusDay = 5;
		else if (app->mProfile->mPlayedDayCount >= 7 && app->mProfile->mRewardedDayCount < 7)
			men->mCurrentBonusDay = 7;
        else if (app->mProfile->mPlayedDayCount >= 10 && app->mProfile->mRewardedDayCount < 10)
            men->mCurrentBonusDay = 10;
        else if (app->mProfile->mPlayedDayCount >= 15 && app->mProfile->mRewardedDayCount < 15)
            men->mCurrentBonusDay = 15;
		
		buttonGoToBonusMenu->mVisible = true;
	}
	else if (profileRepository::getMarketReady() == 1)
	{		
	
		int facelimit = 5;
		int ratelimit = 10;

#ifdef IS_ANDROID
		facelimit = ratelimit = 0;
#endif

		if ((app->mProfile->mTotalRaceCount >= facelimit && app->mProfile->mFacebookLiked == 0) ||
			(app->mProfile->mTotalRaceCount >= ratelimit && app->mProfile->mRatedUs == 0))
		{
			buttonGoToPurchaseMenu->mVisible = true;
		}

		
	}
}

void mainMenu::enable()
{
	if (!mEnabled)
	{
	    UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		app->reqBanner = 1;

		mEnabled = true;

		//if (mMoreAppsReady)
			buttonMoreApps->mVisible = true;
		
		enablePurchaseShortCutIfAvailable();

		imageHeader->mVisible = true;
		imageHeader2->mVisible = true;
		labelPlay->mVisible = true;
		buttonPlay->mVisible = true;
		labelProfile->mVisible = true;
		buttonProfile->mVisible = true;
		labelGarage->mVisible = true;
		buttonGarage->mVisible = true;
		buttonHighScores->mVisible = true;
		labelHighScores->mVisible = true;

#ifndef IS_OSX
      
        
        if (app->mSignedIn == 0)
        {
            buttonSignIn->mVisible = true;
        }
        else
        {
            buttonSignOut->mVisible = true;
        }
#endif
	
		
	}
}

void mainMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;

		buttonGoToBonusMenu->mVisible = false;
		buttonGoToPurchaseMenu->mVisible = false;
		buttonMoreApps->mVisible = false;
		imageHeader->mVisible = false;
		imageHeader2->mVisible = false;
		labelPlay->mVisible = false;
		buttonPlay->mVisible = false;
		buttonProfile->mVisible = false;
		labelProfile->mVisible = false;
		buttonGarage->mVisible = false;
		labelGarage->mVisible = false;
		buttonHighScores->mVisible = false;
		labelHighScores->mVisible = false;
		buttonSignIn->mVisible = false;
		buttonSignOut->mVisible = false;

		imagePopUpBack->mVisible = false;
		exitInfo->mVisible = false;
		buttonYes->mVisible = false;
		buttonNo->mVisible = false;

	
	}
}

void mainMenu::back()
{

}



