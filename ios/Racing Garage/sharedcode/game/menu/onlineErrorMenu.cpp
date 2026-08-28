
#include "onlineErrorMenu.h"
#include "../UltimateRaceApp.h"




void onlineErrorBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::OnlineMenu);

	app->mProfile->saveProfile();

}



onlineErrorMenu::onlineErrorMenu(int w, int h):
baseMenu(w, h)
{

}

void onlineErrorMenu::createComponents()
{

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = onlineErrorBack_click;

	buttonErrorOk = createButton(0.12f, 2.8f, 0.5f, 0.85f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonErrorOk->mText = guiStrings::getString(27);
	buttonErrorOk->mClick = onlineErrorBack_click;



	labelErrorLine1 = createLabel(mFont, 0.5, 0.42, guiStrings::getString(120));
	labelErrorLine2 = createLabel(mFont, 0.5, 0.54, guiStrings::getString(121));

	

	disable();
}

void onlineErrorMenu::onLanguageChanged()
{

	buttonErrorOk->mText = guiStrings::getString(27);

	labelErrorLine1->mText = guiStrings::getString(120);
	labelErrorLine2->mText = guiStrings::getString(121);

	float w, h, x;


	mFont->getTextSize(labelErrorLine1->mText, &w, &h);
	x = 0.5 - (w /  (float)mWidth) * 0.5;
	labelErrorLine1->mLeft = x;

	mFont->getTextSize(labelErrorLine2->mText, &w, &h);
	x = 0.5 - (w /  (float)mWidth) * 0.5;
	labelErrorLine2->mLeft = x;

}

void onlineErrorMenu::enable()
{
	if (!mEnabled)
	{
		mEnabled = true;
		buttonBack->mVisible = true;
		buttonErrorOk->mVisible = true;	
		labelErrorLine1->mVisible = true;
		labelErrorLine2->mVisible = true;
		
	}
}

void onlineErrorMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonErrorOk->mVisible = false;
		labelErrorLine1->mVisible = false;
		labelErrorLine2->mVisible = false;
	}
}

void onlineErrorMenu::back()
{
	onlineErrorBack_click();
}

