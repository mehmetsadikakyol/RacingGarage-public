
#include "snapShotMenu.h"
#include "../UltimateRaceApp.h"




void ssBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::GarageMenu);

	app->mProfile->saveProfile();

}

void share_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqShare = 1;

}

snapShotMenu::snapShotMenu(int w, int h):
baseMenu(w, h)
{

}

void snapShotMenu::createComponents()
{

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = ssBack_click;

	buttonShare = createButton(0.15f, 1.0f, 0.9f, 0.1f, 0.07f,  "assets/gui/images/snapshot.png", "assets/gui/images/snapshotdown.png");
	buttonShare->mClick = share_click;

	disable();
}

void snapShotMenu::onLanguageChanged()
{




}

void snapShotMenu::enable()
{
	if (!mEnabled)
	{
		mEnabled = true;
		buttonBack->mVisible = true;
		buttonShare->mVisible = true;
	}
}

void snapShotMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonShare->mVisible = false;
	}
}

void snapShotMenu::back()
{
	ssBack_click();
}

