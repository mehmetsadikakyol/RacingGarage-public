
#include "dayBonusMenu.h"
#include "../UltimateRaceApp.h"
#include "../scoreCalculater.h"
#include "../careerFactory.h"
#include "../../msA/Util/profileRepository.h"
#include <sstream>



void dayBonusBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	dayBonusMenu* men = dynamic_cast<dayBonusMenu*>(app->mGui->getMenu(gui::DayBonusMenu));
	
	app->mProfile->mRewardedDayCount = men->mCurrentBonusDay;
	app->mProfile->mGold += men->mCurrentBonusDay * 1000;
	app->mProfile->mGem += 1;
	
	

	app->mProfile->saveProfile();

	app->mGui->setMenu(gui::MainMenu);

}

void updateDayBonusComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	dayBonusMenu* men = dynamic_cast<dayBonusMenu*>(app->mGui->getMenu(gui::DayBonusMenu));



	std::stringstream sin;
	sin << men->mCurrentBonusDay;	
	sin << guiStrings::getString(130);

	men->labelAchivementInfo->mText = sin.str();

	// gold
	{

		std::stringstream ss;
		ss <<  1000 * men->mCurrentBonusDay;

		men->labeldata1->mText = ss.str();
	}
	

	// gems
	{

		std::stringstream ss;
		
		ss << 1;

		men->labeldata5->mText = ss.str();
	}

	

}



dayBonusMenu::dayBonusMenu(int w, int h):
baseMenu(w, h)
{

}


void dayBonusMenu::createComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	labelGold = new label(0.75, 0.88, "0");
	labelGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGold);

	imageGold = createImage(0.08, 1.0, 0.7, 0.91, 0.02, "assets/gui/images/gold.png");

	labelGem = new label(0.55, 0.88, "0");
	labelGem->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGem);

	imageGem = createImage(0.08, 1.0, 0.5, 0.91, 0.02, "assets/gui/images/gem.png");

	buttonBack = createButton(0.12f, 3.0f, 0.24f, 0.92f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonBack->mText = guiStrings::getString(27);
	buttonBack->mClick = dayBonusBack_click;

	std::stringstream sin;
	sin << guiStrings::getString(89);
	sin << guiStrings::getString(113);

	labelAchivementInfo= new label(0.15, 0.1, sin.str());

	labelAchivementInfo->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAchivementInfo->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAchivementInfo->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelAchivementInfo);

	labelAllLevelsInfo= new label(0.15, 0.24, guiStrings::getString(114));

	labelAllLevelsInfo->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAllLevelsInfo->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAllLevelsInfo->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelAllLevelsInfo);

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader1= new label(0.15, 0.38, guiStrings::getString(111));


	labeldataheader1->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader1->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader1->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader1);

	labeldata1 = new label(0.75, 0.38, "0");
	labeldata1->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata1->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata1->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata1);

	imagedata1 = createImage(0.08, 1.0, 0.7, 0.41, 0.02, "assets/gui/images/gold.png");



	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader5= new label(0.15, 0.52, guiStrings::getString(112));
	labeldataheader5->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader5->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader5->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader5);

	labeldata5 = new label(0.55, 0.52, "0");
	labeldata5->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata5->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata5->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata5);

	imagedata5 = createImage(0.08, 1.0, 0.5, 0.55, 0.02, "assets/gui/images/gem.png");


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	disable();
}

void dayBonusMenu::onLanguageChanged()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	buttonBack->mText = guiStrings::getString(27);

	labeldataheader1->mText = guiStrings::getString(111);
	
	labeldataheader5->mText = guiStrings::getString(112);
	
}

void dayBonusMenu::enable()
{
	if (!mEnabled)
	{
		labelAllLevelsInfo->mVisible = false;

		updateDayBonusComponents();
		mEnabled = true;
		labelGold->mVisible = true;
		imageGold->mVisible = true;
		labelGem->mVisible = true;
		imageGem->mVisible = true;
		buttonBack->mVisible = true;

		labelAchivementInfo->mVisible = true;

		labeldataheader1->mVisible = true;
		labeldata1->mVisible = true;
		imagedata1->mVisible = true;
	

		labeldataheader5->mVisible = true;
		labeldata5->mVisible = true;
		imagedata5->mVisible = true;

		


		
	}
}

void dayBonusMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;

		labelAllLevelsInfo->mVisible = false;

		labelGold->mVisible = false;
		imageGold->mVisible = false;
		labelGem->mVisible = false;
		imageGem->mVisible = false;
		buttonBack->mVisible = false;

		labelAchivementInfo->mVisible = false;

		labeldataheader1->mVisible = false;
		labeldata1->mVisible = false;
		imagedata1->mVisible = false;
		
		labeldataheader5->mVisible = false;
		labeldata5->mVisible = false;
		imagedata5->mVisible = false;
		
	}
}

void dayBonusMenu::back()
{
	dayBonusBack_click();
}

