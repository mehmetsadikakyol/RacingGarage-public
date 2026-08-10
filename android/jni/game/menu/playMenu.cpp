
#include "playMenu.h"
#include "../UltimateRaceApp.h"




void playBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::MainMenu);

	app->mProfile->saveProfile();

}

void career_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::CareerMenu);

}

void randomrace_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::CustomRaceMenu);

}

void online_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::OnlineMenu);

}



playMenu::playMenu(int w, int h):
baseMenu(w, h)
{

}

void playMenu::createComponents()
{

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = playBack_click;


	buttonCareer = createButton(0.32f, 1.0f, 0.2f, 0.525f, 0.11f,  "assets/gui/images/career.png", "assets/gui/images/careerdown.png");
	buttonCareer->mClick = career_click;

	buttonRandomRace = createButton(0.32f, 1.0f, 0.5f, 0.525f, 0.10f,  "assets/gui/images/randomrace.png", "assets/gui/images/randomracedown.png");
	buttonRandomRace->mClick = randomrace_click;

	buttonOnline = createButton(0.32f, 1.0f, 0.8f, 0.525f, 0.09f,  "assets/gui/images/online.png", "assets/gui/images/onlinedown.png");
	buttonOnline->mClick = online_click;

	labelCareer = createLabel(mFont, 0.2, 0.315, guiStrings::getString(43));

	labelRandomRace = createLabel(mFont, 0.5, 0.315, guiStrings::getString(44));

	labelOnline = createLabel(mFont, 0.8, 0.315, guiStrings::getString(45));


	disable();
}

void playMenu::onLanguageChanged()
{

	labelCareer->mText = guiStrings::getString(43);

	labelRandomRace->mText = guiStrings::getString(44);

	labelOnline->mText = guiStrings::getString(45);


}

void playMenu::enable()
{
	if (!mEnabled)
	{
		mEnabled = true;
		buttonBack->mVisible = true;
		buttonCareer->mVisible = true;
		buttonRandomRace->mVisible = true;
		buttonOnline->mVisible = true;
		labelCareer->mVisible = true;
		labelRandomRace->mVisible = true;
		labelOnline->mVisible = true;
	}
}

void playMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonCareer->mVisible = false;
		buttonRandomRace->mVisible = false;
		buttonOnline->mVisible = false;
		labelCareer->mVisible = false;
		labelRandomRace->mVisible = false;
		labelOnline->mVisible = false;
	}
}

void playMenu::back()
{
	playBack_click();
}

