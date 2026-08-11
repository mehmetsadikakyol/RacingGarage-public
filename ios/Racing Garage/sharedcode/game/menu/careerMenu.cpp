
#include "careerMenu.h"
#include "../UltimateRaceApp.h"
#include "../careerFactory.h"
#include <sstream>

#define LEVELSPERCAREER 20

void updateCareerComponents(bool onlylangchanged)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	careerMenu* men = dynamic_cast<careerMenu*>(app->mGui->getMenu(gui::CareerMenu));

	float w, h;
	std::stringstream ss;
	ss << guiStrings::getString(47);
	ss << (app->mCurrentCareerLevel) % LEVELSPERCAREER + 1;
	men->labelStage->mText = ss.str();

	men->mFont->getTextSize(ss.str(), &w, &h);
	float x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelStage->mLeft = x;

	std::stringstream ssc;
	int c = app->mCurrentCareerLevel / LEVELSPERCAREER;
	if (c > 4)	
		c = 4;
	ssc << guiStrings::getString(89 + c);
	men->labelCareer->mText = ssc.str();

	
	men->mFont->getTextSize(ssc.str(), &w, &h);
	x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelCareer->mLeft = x;
	
	men->buttonPreviousLevel->mEnabled = true;
	men->buttonNextLevel->mEnabled = true;

	int l = app->mCurrentCareerLevel / LEVELSPERCAREER;
	if (l * LEVELSPERCAREER == app->mCurrentCareerLevel )
	{
		men->buttonPreviousLevel->mEnabled = false;
	}
	if ((app->mCurrentCareerLevel) / LEVELSPERCAREER != (app->mCurrentCareerLevel + 1) / LEVELSPERCAREER || app->mCurrentCareerLevel == app->mProfile->mUnlockedCareerLevel )
	{
		men->buttonNextLevel->mEnabled = false;
	}

	int s = app->mProfile->mUnlockedCareerLevel / LEVELSPERCAREER;
	if (s > 4)	
		s = 4;

	men->buttonPreviousCareer->mEnabled = true;
	men->buttonNextCareer->mEnabled = true;
	if (s == c)
	{
		men->buttonNextCareer->mEnabled = false;
	}
	if (c == 0)
	{
		men->buttonPreviousCareer->mEnabled = false;
	}

	for (int i = 0; i < 4; i ++)
		men->imageStages[i]->mVisible = false;

	
	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	if (!onlylangchanged)
		men->imageStages[(int)currentLevel.mSceneName]->mVisible = true;

	std::stringstream sss;
	if (currentLevel.mSceneName == SceneName_CHICAGO)
	{
		sss << "Chicago ";
	}
	else if (currentLevel.mSceneName == SceneName_ROME)
	{
		sss << "Rome ";
	}
	else if (currentLevel.mSceneName == SceneName_LONDON)
	{
		sss << "London ";
	}
	else if (currentLevel.mSceneName == SceneName_SAHARA)
	{
		sss << "Sahara ";
	}
	
	if (currentLevel.mTrackDirection == TrackDirection_REVERSE)
	{
		sss << guiStrings::getString(99);
		sss << " ";
	}

	sss << ": ";

	if (currentLevel.mChallengeType == ChallengeType_TUTORIAL)
	{
		sss << guiStrings::getString(94);
	}
	else if (currentLevel.mChallengeType == ChallengeType_CLASSIC)
	{
		sss << guiStrings::getString(95);
	}
	else if (currentLevel.mChallengeType == ChallengeType_DUEL)
	{
		sss << guiStrings::getString(96);
	}
	else if (currentLevel.mChallengeType == ChallengeType_ELIMINATION)
	{
		sss << guiStrings::getString(97);
	}
	else if (currentLevel.mChallengeType == ChallengeType_KNOCKDOWN)
	{
		sss << guiStrings::getString(98);
	}
	else if (currentLevel.mChallengeType == ChallengeType_CHAOS)
	{
		sss << guiStrings::getString(108);
	}
	else if (currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
	{
		sss << guiStrings::getString(109);
	}

	
	men->labelInfo->mText = sss.str();

	men->mFont->getTextSize(sss.str(), &w, &h);
	x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelInfo->mLeft = x;


}

void careerBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PlayMenu);

	app->mProfile->saveProfile();

}

void careerStart_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mCurrentGameMode = CAREER_RACE_MODE;

	if (app->mCurrentCareerLevel == 0)
	{
		app->mProfile->mControlType = 0;
	}
	engine::getInstance()->mSoundManager->playSound(0);


	app->mGameModeManager->setRestartActive(false);
	app->mCurrentStatus = UltimateRaceApp::LoadLevelStatus;

}

void nextlevel_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	
	if (app->mCurrentCareerLevel < app->mProfile->mUnlockedCareerLevel &&
	(app->mCurrentCareerLevel) / LEVELSPERCAREER == (app->mCurrentCareerLevel + 1) / LEVELSPERCAREER )
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mCurrentCareerLevel ++;
		updateCareerComponents(false);
	}
	else
	{
		engine::getInstance()->mSoundManager->playSound(1);
	}
}

void previouslevel_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	
	int l = app->mCurrentCareerLevel / LEVELSPERCAREER;
	
	if (l * LEVELSPERCAREER != app->mCurrentCareerLevel)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mCurrentCareerLevel --;
		updateCareerComponents(false);
	}
	else
	{
		engine::getInstance()->mSoundManager->playSound(1);
	}
}


void previouscareer_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	int c = app->mCurrentCareerLevel / LEVELSPERCAREER;
	if (c > 0)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mCurrentCareerLevel = (c - 1) * LEVELSPERCAREER;
		updateCareerComponents(false);
	}
	else
	{
		engine::getInstance()->mSoundManager->playSound(1);
	}

}

void nextcareer_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	int c = app->mCurrentCareerLevel / LEVELSPERCAREER;
	if (c < 4)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mCurrentCareerLevel = (c + 1) * LEVELSPERCAREER;
		updateCareerComponents(false);
	}
	else
	{
		engine::getInstance()->mSoundManager->playSound(1);
	}

}

careerMenu::careerMenu(int w, int h):
baseMenu(w, h)
{

}

void careerMenu::createComponents()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	imageStages[0] = createImage(0.3, 1.5, 0.5, 0.5, 0.02, "assets/gui/images/city_0.jpg");
	imageStages[1] = createImage(0.3, 1.5, 0.5, 0.5, 0.02, "assets/gui/images/city_1.jpg");
	imageStages[2] = createImage(0.3, 1.5, 0.5, 0.5, 0.02, "assets/gui/images/city_2.jpg");
	imageStages[3] = createImage(0.3, 1.5, 0.5, 0.5, 0.02, "assets/gui/images/city_3.jpg");

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = careerBack_click;

	buttonStart = createButton(0.12f, 3.0f, 0.5f, 0.88f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonStart->mText = guiStrings::getString(46);
	buttonStart->mClick = careerStart_click;

	std::stringstream ss;
	ss << guiStrings::getString(47);
	ss << (app->mCurrentCareerLevel + 1);
	labelStage  = createLabel(mFont, 0.5, 0.3, ss.str());


	labelInfo  = createLabel(mFont, 0.5, 0.7, "Chicago Reverse : Elemination");

	buttonNextLevel = createButton(0.25f, 1.0f, 0.75f, 0.5f, 0.08f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextLevel->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextLevel->mClick = nextlevel_click;

	buttonPreviousLevel = createButton(0.25f, 1.0f, 0.25f, 0.5f, 0.08f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousLevel->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousLevel->mClick = previouslevel_click;

	std::stringstream ssc;
	int c = app->mCurrentCareerLevel / LEVELSPERCAREER;
	if (c > 4)	
		c = 4;
	
	ssc << guiStrings::getString(89 + c);
	
	
	labelCareer  = createLabel(mFont, 0.5, 0.15, ssc.str());

	buttonNextCareer = createButton(0.25f, 1.0f, 0.75f, 0.15f, 0.08f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextCareer->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextCareer->mClick = nextcareer_click;

	buttonPreviousCareer = createButton(0.25f, 1.0f, 0.25f, 0.15f, 0.08f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousCareer->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousCareer->mClick = previouscareer_click;


	disable();
}

void careerMenu::onLanguageChanged()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	buttonStart->mText = guiStrings::getString(46);

	updateCareerComponents(true);


}

void careerMenu::enable()
{
	if (!mEnabled)
	{
		
		mEnabled = true;
		buttonBack->mVisible = true;
		buttonStart->mVisible = true;
		labelStage->mVisible = true;
		labelCareer->mVisible = true;
		buttonNextLevel->mVisible = true;
		buttonPreviousLevel->mVisible = true;
		buttonPreviousCareer->mVisible = true;
		buttonNextCareer->mVisible = true;
		labelInfo->mVisible = true;
		imageStages[0]->mVisible = true;

		updateCareerComponents(false);
	}
}

void careerMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonStart->mVisible = false;
		labelStage->mVisible = false;
		labelCareer->mVisible = false;
		buttonNextLevel->mVisible = false;
		buttonPreviousLevel->mVisible = false;
		buttonPreviousCareer->mVisible = false;
		buttonNextCareer->mVisible = false;
		labelInfo->mVisible = false;
		for (int i = 0; i < 4; i ++)
			imageStages[i]->mVisible = false;
	}
}

void careerMenu::back()
{
	careerBack_click();
}

