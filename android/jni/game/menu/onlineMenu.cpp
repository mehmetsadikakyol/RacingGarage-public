
#include "onlineMenu.h"
#include "../UltimateRaceApp.h"
#include <sstream>


void updateOnlineComponents(/*bool onlylangchanged*/)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));


	men->buttonPreviousMode->mEnabled = true;
	men->buttonNextMode->mEnabled = true;


	if (men->mCurrentMode == OnlineChallengeType_DUEL)
	{
		men->labelMode->mText = guiStrings::getString(96);
		men->buttonPreviousMode->mEnabled = false;

		{
			std::stringstream ss;
			ss <<  guiStrings::getString(117);
			ss <<  2;
			men->labelRacers->mText = ss.str();
		}
		{
			std::stringstream ss;	
			ss <<  "X ";
			ss <<  1;
			ss <<  guiStrings::getString(118);
			men->labelPrize->mText = ss.str();
		}
	}
	else if (men->mCurrentMode == OnlineChallengeType_CLASSIC)
	{
		men->labelMode->mText = guiStrings::getString(95);
#ifdef IS_OSX
        men->buttonNextMode->mEnabled = false;
#endif
		{
			std::stringstream ss;
			ss <<  guiStrings::getString(117);
			ss <<  4;
			men->labelRacers->mText = ss.str();
		}
		{
			std::stringstream ss;	
			ss <<  "X ";
			ss <<  2;
			ss <<  guiStrings::getString(118);
			men->labelPrize->mText = ss.str();
		}
	}
	else if (men->mCurrentMode == OnlineChallengeType_CHAOS)
	{
		men->labelMode->mText = guiStrings::getString(108);
		men->buttonNextMode->mEnabled = false;

		{
			std::stringstream ss;
			ss <<  guiStrings::getString(117);
			ss <<  8;
			men->labelRacers->mText = ss.str();
		}
		{
			std::stringstream ss;			
			ss <<  "X ";
			ss <<  3;
			ss <<  guiStrings::getString(118);
			men->labelPrize->mText = ss.str();
		}

	}

	float w, h;

	men->mFont->getTextSize(men->labelMode->mText, &w, &h);
	float x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelMode->mLeft = x;


}

void invite_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));


	if (app->mSignedIn == 0)
	{
		app->reqSignOperation = 1;
		return;
	}

	app->prepareNewOnline();

	app->reqInvite = 1;
	app->mParticipantMode = UltimateRaceApp::ParticipantModeInvite;
	app->mCurrentOnlineChallengeType = men->mCurrentMode;

	engine::getInstance()->mSoundManager->playSound(0);

}

void automatch_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));

#ifndef IS_PC
	if (app->mSignedIn == 0)
	{
		app->reqSignOperation = 1;
		return;
	}
#endif
	app->prepareNewOnline();

	app->reqAutoMatch = 1;
	app->mParticipantMode = UltimateRaceApp::ParticipantModeAuto;

	app->mAutoMatchTimer = 60.0f;
	if (men->mCurrentMode == OnlineChallengeType_CHAOS)
		app->mAutoMatchTimer = 90.0f;


	app->mCurrentOnlineChallengeType = men->mCurrentMode;
	engine::getInstance()->mSoundManager->playSound(0);

	
}

void previousmode_click()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));

	if (men->mCurrentMode > OnlineChallengeType_DUEL)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		men->mCurrentMode = (OnlineChallengeType)(men->mCurrentMode - 1);
		updateOnlineComponents();
	}
}

void nextmode_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));
#ifndef IS_OSX
    if (men->mCurrentMode < OnlineChallengeType_CHAOS)
#else
    if (men->mCurrentMode < OnlineChallengeType_CLASSIC)
#endif
	{
		engine::getInstance()->mSoundManager->playSound(0);
		men->mCurrentMode = (OnlineChallengeType)(men->mCurrentMode + 1);
		updateOnlineComponents();
	}
}

void onlineBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PlayMenu);

	app->mProfile->saveProfile();

}

void handleInvites_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));
	app->reqHandleInvites = 1;
	engine::getInstance()->mSoundManager->playSound(0);

	men->imageInvites->mVisible = false;
	men->mOnlineInvites = 0;
}

onlineMenu::onlineMenu(int w, int h):
baseMenu(w, h)
{
	mCurrentMode = OnlineChallengeType_DUEL;
	mOnlineInvites = 0;
}

void onlineMenu::createComponents()
{

	imageInvites = createImage(0.16, 1.0, 0.9, 0.2, 0.02, "assets/gui/images/message.png");
	imageInvites->mClick = handleInvites_click;

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mDisabledTextureName = "assets/gui/images/backdisabled.png";
	buttonBack->mClick = onlineBack_click;



	buttonAutoMatch = createButton(0.13f, 4.0f, 0.3f, 0.7f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonAutoMatch->mText = guiStrings::getString(115);
	buttonAutoMatch->mDisabledTextureName = "assets/gui/images/squaredisabled.png";
	buttonAutoMatch->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);
	buttonAutoMatch->mClick = automatch_click;


	buttonInviteFriends = createButton(0.13f, 4.0f, 0.7f, 0.7f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonInviteFriends->mText = guiStrings::getString(116);
	buttonInviteFriends->mDisabledTextureName = "assets/gui/images/squaredisabled.png";
	buttonInviteFriends->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);
	buttonInviteFriends->mClick = invite_click;

    
    buttonStart = createButton(0.13f, 4.0f, 0.5f, 0.7f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
    buttonStart->mText = guiStrings::getString(46);
    buttonStart->mDisabledTextureName = "assets/gui/images/squaredisabled.png";
    buttonStart->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);
    buttonStart->mClick = invite_click;

	labelMode  = createLabel(mFont, 0.5, 0.2, "Duel");


	 
	labelRacers = new label(0.35, 0.32, "Racers : 2");
	labelRacers->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelRacers->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelRacers->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelRacers);

	labelPrize = new label(0.395, 0.44, "X Reward");
	labelPrize->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelPrize->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelPrize->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelPrize);

	imageMedal = createImage(0.08, 1.0, 0.36, 0.48, 0.02, "assets/gui/images/medal.png");

	buttonNextMode = createButton(0.25f, 1.0f, 0.75f, 0.2f, 0.08f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextMode->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextMode->mClick = nextmode_click;

	buttonPreviousMode = createButton(0.25f, 1.0f, 0.25f, 0.2f, 0.08f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousMode->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousMode->mClick = previousmode_click;

	updateOnlineComponents();

	disable();
}

void onlineMenu::onLanguageChanged()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	onlineMenu* men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));

	updateOnlineComponents();

	men->buttonAutoMatch->mText = guiStrings::getString(115);
	men->buttonInviteFriends->mText = guiStrings::getString(116);
    men->buttonStart->mText = guiStrings::getString(46);
	
}

void onlineMenu::enable()
{
	if (!mEnabled)
	{
		mEnabled = true;
		buttonBack->mVisible = true;
#ifndef IS_OSX
		buttonAutoMatch->mVisible = true;
		buttonInviteFriends->mVisible = true;
#else
        buttonStart->mVisible = true;
#endif
		buttonPreviousMode->mVisible = true;
		buttonNextMode->mVisible = true;
		labelMode->mVisible = true;
		labelRacers->mVisible = true;
		labelPrize->mVisible = true;
		imageMedal->mVisible = true;

		if (mOnlineInvites > 0)
			imageInvites->mVisible = true;
	}
}

void onlineMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonAutoMatch->mVisible = false;
		buttonInviteFriends->mVisible = false;
		buttonPreviousMode->mVisible = false;
		buttonNextMode->mVisible = false;
		labelMode->mVisible = false;
		labelRacers->mVisible = false;
		labelPrize->mVisible = false;
		imageMedal->mVisible = false;
		imageInvites->mVisible = false;
        buttonStart->mVisible = false;
	}
}

void onlineMenu::back()
{
	//if (mOnlineStatus != ONLINE_OPPONENT_FOUND && mOnlineStatus != ONLINE_SEARCHING)
		onlineBack_click();
}

void onlineMenu::update()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	//if (mOnlineStatus == ONLINE_SEARCHING)
	{
		
	}
	
}
