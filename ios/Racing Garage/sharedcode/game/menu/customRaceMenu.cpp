
#include "customRaceMenu.h"
#include "../UltimateRaceApp.h"
#include "../careerFactory.h"
#include <sstream>

#define LEVELSPERCAREER 20

void updateCustomRaceComponents(bool onlylangchanged)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	customRaceMenu* men = dynamic_cast<customRaceMenu*>(app->mGui->getMenu(gui::CustomRaceMenu));

	float w, h, x;


	if (app->mGameModeManager->mDayNight == 0)	
	{
		men->labelCareer->mText =  guiStrings::getString(127);
		men->buttonPreviousCareer->mEnabled = false;
		men->buttonNextCareer->mEnabled = true;
	}
	else
	{
		app->mGameModeManager->mDayNight = 1;
		men->labelCareer->mText =  guiStrings::getString(128);
		men->buttonPreviousCareer->mEnabled = true;
		men->buttonNextCareer->mEnabled = false;
	}

	men->mFont->getTextSize(men->labelCareer->mText , &w, &h);
	x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelCareer->mLeft = x;

	if (app->mGameModeManager->mCurrentTrackDirection == 0)	
	{
		men->labelDirection->mText =  guiStrings::getString(129);
		men->buttonPreviousDirection->mEnabled = false;
		men->buttonNextDirection->mEnabled = true;
	}
	else
	{
		app->mGameModeManager->mCurrentTrackDirection = 1;
		men->labelDirection->mText =  guiStrings::getString(99);
		men->buttonPreviousDirection->mEnabled = true;
		men->buttonNextDirection->mEnabled = false;
	}

	men->mFont->getTextSize(men->labelDirection->mText , &w, &h);
	x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelDirection->mLeft = x;


	for (int i = 0; i < 4; i ++)
		men->imageStages[i]->mVisible = false;

	


	men->buttonNextLevel->mEnabled = true;
	men->buttonPreviousLevel->mEnabled = true;
	std::stringstream sss;
	if (app->mGameModeManager->mCurrentTrackIndex == SceneName_CHICAGO)
	{
		sss << "Chicago";
		men->buttonPreviousLevel->mEnabled = false;
	}
	else if (app->mGameModeManager->mCurrentTrackIndex == SceneName_ROME)
	{
		sss << "Rome";
	}
	else if (app->mGameModeManager->mCurrentTrackIndex == SceneName_LONDON)
	{
		sss << "London";
	}
	else if (app->mGameModeManager->mCurrentTrackIndex== SceneName_SAHARA)
	{
		sss << "Sahara";
		men->buttonNextLevel->mEnabled = false;
	}
	else
	{
		app->mGameModeManager->mCurrentTrackIndex = SceneName_CHICAGO;
		sss << "Chicago";
		men->buttonPreviousLevel->mEnabled = false;
	}

	if (!onlylangchanged)
		men->imageStages[app->mGameModeManager->mCurrentTrackIndex]->mVisible = true;

	
	men->labelInfo->mText = sss.str();

	men->mFont->getTextSize(sss.str(), &w, &h);
	x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelInfo->mLeft = x;

	
}


void customRaceStart_click()
{
	
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	customRaceMenu* men = dynamic_cast<customRaceMenu*>(app->mGui->getMenu(gui::CustomRaceMenu));

	app->mCurrentGameMode = RANDOM_RACE_MODE;

	engine::getInstance()->mSoundManager->playSound(0);

	app->mGameModeManager->setRestartActive(false);
	app->mCurrentStatus = UltimateRaceApp::LoadLevelStatus;



}

void customraceBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PlayMenu);

	app->mProfile->saveProfile();

}



void nexttrack_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (app->mGameModeManager->mCurrentTrackIndex < 3)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mGameModeManager->mCurrentTrackIndex ++;
		updateCustomRaceComponents(false);
	}
}

void previoustrack_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (app->mGameModeManager->mCurrentTrackIndex > 0)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mGameModeManager->mCurrentTrackIndex --;
		updateCustomRaceComponents(false);
	}
}


void previousdn_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mGameModeManager->mDayNight == 1)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mGameModeManager->mDayNight = 0;
		updateCustomRaceComponents(false);
	}

}

void nextdn_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mGameModeManager->mDayNight == 0)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mGameModeManager->mDayNight = 1;
		updateCustomRaceComponents(false);
	}
}

void previousdir_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mGameModeManager->mCurrentTrackDirection == 1)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mGameModeManager->mCurrentTrackDirection = 0;
		updateCustomRaceComponents(false);
	}

}

void nextdir_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mGameModeManager->mCurrentTrackDirection == 0)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mGameModeManager->mCurrentTrackDirection = 1;
		updateCustomRaceComponents(false);
	}
}

customRaceMenu::customRaceMenu(int w, int h):
	baseMenu(w, h)
{

}

void customRaceMenu::createComponents()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	imageStages[0] = createImage(0.3, 1.5, 0.5, 0.54, 0.02, "assets/gui/images/city_0.jpg");
	imageStages[1] = createImage(0.3, 1.5, 0.5, 0.54, 0.02, "assets/gui/images/city_1.jpg");
	imageStages[2] = createImage(0.3, 1.5, 0.5, 0.54, 0.02, "assets/gui/images/city_2.jpg");
	imageStages[3] = createImage(0.3, 1.5, 0.5, 0.54, 0.02, "assets/gui/images/city_3.jpg");

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = customraceBack_click;

	buttonStart = createButton(0.12f, 3.0f, 0.5f, 0.88f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonStart->mText = guiStrings::getString(46);
	buttonStart->mClick = customRaceStart_click;




	labelInfo  = createLabel(mFont, 0.5, 0.74, "Chicago");

	buttonNextLevel = createButton(0.25f, 1.0f, 0.75f, 0.54f, 0.08f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextLevel->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextLevel->mClick = nexttrack_click;

	buttonPreviousLevel = createButton(0.25f, 1.0f, 0.25f, 0.54f, 0.08f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousLevel->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousLevel->mClick = previoustrack_click;


	




	labelCareer  = createLabel(mFont, 0.5, 0.12, guiStrings::getString(127));

	buttonNextCareer = createButton(0.16f, 1.0f, 0.65f, 0.12f, 0.08f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextCareer->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextCareer->mClick = nextdn_click;

	buttonPreviousCareer = createButton(0.16f, 1.0f, 0.35f, 0.12f, 0.08f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousCareer->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousCareer->mClick = previousdn_click;

	labelDirection  = createLabel(mFont, 0.5, 0.28, guiStrings::getString(129));

	buttonNextDirection = createButton(0.16f, 1.0f, 0.65f, 0.28f, 0.075f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextDirection->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextDirection->mClick = nextdir_click;

	buttonPreviousDirection = createButton(0.16f, 1.0f, 0.35f, 0.28f, 0.075f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousDirection->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousDirection->mClick = previousdir_click;


	disable();
}

void customRaceMenu::onLanguageChanged()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	buttonStart->mText = guiStrings::getString(46);

	updateCustomRaceComponents(true);


}

void customRaceMenu::enable()
{
	if (!mEnabled)
	{

		mEnabled = true;
		buttonBack->mVisible = true;
		buttonStart->mVisible = true;
		labelCareer->mVisible = true;
		buttonNextLevel->mVisible = true;
		buttonPreviousLevel->mVisible = true;
		buttonPreviousCareer->mVisible = true;
		buttonNextCareer->mVisible = true;
		labelInfo->mVisible = true;
		imageStages[0]->mVisible = true;
		buttonPreviousDirection->mVisible = true;
		buttonNextDirection->mVisible = true;
		labelDirection->mVisible = true;

		updateCustomRaceComponents(false);
	}
}

void customRaceMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonStart->mVisible = false;
		labelCareer->mVisible = false;
		buttonNextLevel->mVisible = false;
		buttonPreviousLevel->mVisible = false;
		buttonPreviousCareer->mVisible = false;
		buttonNextCareer->mVisible = false;
		labelInfo->mVisible = false;
		buttonPreviousDirection->mVisible = false;
		buttonNextDirection->mVisible = false;
		labelDirection->mVisible = false;

		for (int i = 0; i < 4; i ++)
			imageStages[i]->mVisible = false;
	}
}

void customRaceMenu::back()
{
	customraceBack_click();
}

