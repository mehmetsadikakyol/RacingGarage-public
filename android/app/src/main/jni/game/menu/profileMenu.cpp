
#include "profileMenu.h"
#include "../UltimateRaceApp.h"
#include "../../msA/Util/flags.h"
#include <sstream>





void sensplus_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mSensitivity < 5)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mSensitivity ++;
		app->mProfile->saveProfile();
		men->progressSensitivity->setValue(app->mProfile->mSensitivity + 5);

		men->buttonMinus->mEnabled = true;
		if (app->mProfile->mSensitivity >= 5)
			men->buttonPlus->mEnabled = false;
	}
	else
	{
		engine::getInstance()->mSoundManager->playSound(1);
	}



}

void sensminus_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mSensitivity > -5)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mSensitivity --;
		app->mProfile->saveProfile();
		men->progressSensitivity->setValue(app->mProfile->mSensitivity + 5);

		men->buttonPlus->mEnabled = true;
		if (app->mProfile->mSensitivity <= -5)
			men->buttonMinus->mEnabled = false;
	}
	else
	{
		engine::getInstance()->mSoundManager->playSound(1);
	}

}


void touch_Tapped()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mControlType == 0)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mControlType = 1;
		app->mProfile->saveProfile();
		men->tapButtonControlTilt->mTapped = false;
	}
}

void tilt_Tapped()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mControlType == 1)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mControlType = 0;
		app->mProfile->saveProfile();
		men->tapButtonControlTouch->mTapped = false;
	}

}



void graphigh_Tapped()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mGraphicsQuality == 0)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGraphicsQuality = 1;
		app->mProfile->saveProfile();
		men->tapButtonGraphicsLow->mTapped = false;
	}
}

void graplow_Tapped()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mGraphicsQuality == 1)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGraphicsQuality = 0;
		app->mProfile->saveProfile();
		men->tapButtonGraphicsHigh->mTapped = false;
	}
}

void soundoff_Tapped()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mSound == 1)
	{
		engine::getInstance()->mSoundManager->stopAllSounds();
		app->mProfile->mSound = 0;
		app->mProfile->saveProfile();
		men->tapButtonSoundOn->mTapped = false;
		engine::getInstance()->mSoundManager->setEnabled(false);
	}
}

void soundon_Tapped()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if (app->mProfile->mSound == 0)
	{
		app->mProfile->mSound = 1;
		app->mProfile->saveProfile();
		men->tapButtonSoundOff->mTapped = false;
		engine::getInstance()->mSoundManager->setEnabled(true);
		engine::getInstance()->mSoundManager->playSound(2);
	}
}

void langMinus_Click()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if(guiStrings::getCurrentLang() == 1)
	{
		app->changeLang("EN");
		engine::getInstance()->mSoundManager->playSound(0);
		men->buttonLangPre->mEnabled = false;
		men->buttonLangNext->mEnabled = true;
	}
	
	men->labelCurrentLanguage->mText = guiStrings::getLang();
}

void langPlus_Click()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	profileMenu* men = dynamic_cast<profileMenu*>(app->mGui->getMenu(gui::ProfileMenu));

	if(guiStrings::getCurrentLang() == 0)
	{
		app->changeLang("TR");
		engine::getInstance()->mSoundManager->playSound(0);
		men->buttonLangNext->mEnabled = false;
		men->buttonLangPre->mEnabled = true;
	}
	

	men->labelCurrentLanguage->mText = guiStrings::getLang();
}




void profileBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::MainMenu);

	app->mProfile->saveProfile();

	app->mDriverEditTextVisibilityRequest = 2;

}



profileMenu::profileMenu(int w, int h):
baseMenu(w, h)
{

}

void profileMenu::createComponents()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	float voffset = -0.04f;

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = profileBack_click;

	labelGraphics = new label(0.2, 0.18 + voffset, guiStrings::getString(11));
	labelGraphics->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGraphics->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGraphics->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGraphics);

	tapButtonGraphicsHigh = createTapButton(0.12f, 2.52f, 0.63f, 0.22f + voffset, 0.09f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	tapButtonGraphicsHigh->mText = guiStrings::getString(15);
	tapButtonGraphicsHigh->mTapped = false;
	tapButtonGraphicsHigh->mTouchDown = graphigh_Tapped;

	tapButtonGraphicsLow = createTapButton(0.12f, 2.5f, 0.81f, 0.22f + voffset, 0.11f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	tapButtonGraphicsLow->mText = guiStrings::getString(16);
	tapButtonGraphicsLow->mTapped = false;
	tapButtonGraphicsLow->mTouchDown = graplow_Tapped;


	labelSound = new label(0.2, 0.33 + voffset, guiStrings::getString(10));
	labelSound->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelSound->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelSound->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelSound);


	tapButtonSoundOn = createTapButton(0.12f, 2.5f, 0.63f, 0.37f + voffset, 0.09f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	tapButtonSoundOn->mText = guiStrings::getString(13);
	tapButtonSoundOn->mTapped = false;
	tapButtonSoundOn->mTouchDown = soundon_Tapped;

	tapButtonSoundOff = createTapButton(0.12f, 2.5f, 0.81f, 0.37f + voffset, 0.11f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	tapButtonSoundOff->mText = guiStrings::getString(14);
	tapButtonSoundOff->mTapped = false;
	tapButtonSoundOff->mTouchDown = soundoff_Tapped;



	labelControl = new label(0.2, 0.48 + voffset, guiStrings::getString(81));
	labelControl->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelControl->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelControl->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelControl);


	tapButtonControlTilt = createTapButton(0.12f, 2.5f, 0.63f, 0.53f + voffset, 0.09f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	tapButtonControlTilt->mText = guiStrings::getString(82);
	tapButtonControlTilt->mTapped = false;
	tapButtonControlTilt->mTouchDown = tilt_Tapped;

	tapButtonControlTouch = createTapButton(0.12f, 2.5f, 0.81f, 0.53f + voffset, 0.11f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	tapButtonControlTouch->mText = guiStrings::getString(83);
	tapButtonControlTouch->mTapped = false;
	tapButtonControlTouch->mTouchDown = touch_Tapped;


	labelSensitivity = new label(0.2, 0.63 + voffset, guiStrings::getString(84));
	labelSensitivity->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelSensitivity->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelSensitivity->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelSensitivity);

	progressSensitivity = new progressBar(0.58, 0.625, 0.28, 0.04, 0.001f);
	progressSensitivity->setMax(10);
	progressSensitivity->setValue(app->mProfile->mSensitivity + 5);
	engine::getInstance()->mGuiManager->addComponent(progressSensitivity);


	buttonPlus = createButton(0.1f, 1.0f, 0.925f, 0.645f, 0.07f,  "assets/gui/images/plus.png", "assets/gui/images/plusdown.png");
	buttonPlus->setDisabledTextureName("assets/gui/images/plusdis.png");
	buttonPlus->mClick = sensplus_click;

	buttonMinus = createButton(0.1f, 1.0f, 0.515f, 0.645f, 0.07f,  "assets/gui/images/minus.png", "assets/gui/images/minusdown.png");
	buttonMinus->setDisabledTextureName("assets/gui/images/minusdis.png");
	buttonMinus->mClick = sensminus_click;



	
	labelLanguage = new label(0.2, 0.78 + voffset, guiStrings::getString(12));
	labelLanguage->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelLanguage->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelLanguage->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelLanguage);

	labelCurrentLanguage = new label(0.71, 0.78 + voffset, guiStrings::getLang());
	labelCurrentLanguage->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCurrentLanguage->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCurrentLanguage->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelCurrentLanguage);

	buttonLangNext = createButton(0.2f, 1.0f, 0.85f, 0.82f + voffset, 0.25f,  "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonLangNext->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonLangNext->mClick = langPlus_Click;

	buttonLangPre = createButton(0.2f, 1.0f, 0.6f, 0.82f + voffset, 0.25f,  "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonLangPre->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonLangPre->mClick = langMinus_Click;


	disable();
}

void profileMenu::onLanguageChanged()
{

	labelSound->mText = guiStrings::getString(10);
	labelGraphics->mText = guiStrings::getString(11);
	labelLanguage->mText = guiStrings::getString(12);
	tapButtonSoundOn->mText = guiStrings::getString(13);
	tapButtonSoundOff->mText = guiStrings::getString(14);
	tapButtonGraphicsHigh->mText = guiStrings::getString(15);
	tapButtonGraphicsLow->mText = guiStrings::getString(16);
	labelControl->mText = guiStrings::getString(81);
	tapButtonControlTilt->mText = guiStrings::getString(82);
	tapButtonControlTouch->mText = guiStrings::getString(83);
	labelSensitivity->mText = guiStrings::getString(84);
	

}

void profileMenu::enable()
{
	if (!mEnabled)
	{
		mEnabled = true;
		buttonBack->mVisible = true;		
		labelSound->mVisible = true;
		labelGraphics->mVisible = true;
		labelLanguage->mVisible = true;
		labelCurrentLanguage->mVisible = true;
		buttonLangNext->mVisible = true;
		buttonLangPre->mVisible = true;		
		tapButtonSoundOff->mVisible = true;
		tapButtonSoundOn->mVisible = true;
		tapButtonGraphicsHigh->mVisible = true;
		tapButtonGraphicsLow->mVisible = true;
		labelControl->mVisible = true;
		tapButtonControlTilt->mVisible = true;
		tapButtonControlTouch->mVisible = true;
		labelSensitivity->mVisible = true;
		progressSensitivity->mVisible = true;
		buttonPlus->mVisible = true;
		buttonMinus->mVisible = true;


		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		if(app->mProfile->mSound == 1)
		{
			soundon_Tapped();
			tapButtonSoundOn->mTapped = true;
			tapButtonSoundOff->mTapped = false;
		}
		else
		{
			soundoff_Tapped();
			tapButtonSoundOff->mTapped = true;
			tapButtonSoundOn->mTapped = false;
		}

		if(app->mProfile->mGraphicsQuality == 1)
		{
			graphigh_Tapped();
			tapButtonGraphicsHigh->mTapped = true;
			tapButtonGraphicsLow->mTapped = false;
		}
		else
		{
			graplow_Tapped();
			tapButtonGraphicsLow->mTapped = true;
			tapButtonGraphicsHigh->mTapped = false;
		}

		if(app->mProfile->mControlType == 1)
		{
			touch_Tapped();
			tapButtonControlTouch->mTapped = true;
			tapButtonControlTilt->mTapped = false;
		}
		else
		{
			tilt_Tapped();
			tapButtonControlTilt->mTapped = true;
			tapButtonControlTouch->mTapped = false;
		}

		if (guiStrings::getCurrentLang() == 1)
		{
			buttonLangNext->mEnabled = false;
			buttonLangPre->mEnabled = true;
		}
		else
		{
			buttonLangNext->mEnabled = true;
			buttonLangPre->mEnabled = false;
		}
		
		if (app->mProfile->mSensitivity >= 5)
			buttonPlus->mEnabled = false;

		if (app->mProfile->mSensitivity <= -5)
			buttonMinus->mEnabled = false;
		progressSensitivity->setValue(app->mProfile->mSensitivity + 5);

	}
}

void profileMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;	
		labelSound->mVisible = false;
		labelGraphics->mVisible = false;
		labelLanguage->mVisible = false;
		labelCurrentLanguage->mVisible = false;
		buttonLangNext->mVisible = false;
		buttonLangPre->mVisible = false;		
		tapButtonSoundOff->mVisible = false;
		tapButtonSoundOn->mVisible = false;
		tapButtonGraphicsHigh->mVisible = false;
		tapButtonGraphicsLow->mVisible = false;
		labelControl->mVisible = false;
		tapButtonControlTilt->mVisible = false;
		tapButtonControlTouch->mVisible = false;
		labelSensitivity->mVisible = false;
		progressSensitivity->mVisible = false;
		buttonPlus->mVisible = false;
		buttonMinus->mVisible = false;




	}
}

void profileMenu::update()
{
	
}

void profileMenu::back()
{
	profileBack_click();
}

