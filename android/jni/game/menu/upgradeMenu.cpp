
#include "UpgradeMenu.h"
#include "../UltimateRaceApp.h"
#include "../actor/carFactory.h"
#include <sstream>



void upgradeBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::GarageMenu);

	app->mProfile->saveProfile();

}



void refreshComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	upgradeMenu* men = dynamic_cast<upgradeMenu*>(app->mGui->getMenu(gui::UpgradeMenu));

	int ind = app->mUserCar->getCarModel();


	float upgradedSpeed = (((float)app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints / 10.0f)) * (float)SPEED_PER_LEVEL;
	men->progressBarMaxSpeed->resize(0.375, 0.135, 0.36 * ((carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + 10.0f * (float)SPEED_PER_LEVEL) / 430.0f), 0.06);
	men->progressBarMaxSpeed->setMax(carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + 10.0f * (float)SPEED_PER_LEVEL);
	men->progressBarMaxSpeed->setValue((carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + upgradedSpeed));

	float upgradedAcc = (((float)app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints / 10.0f)) * (float)ACC_PER_LEVEL;
	men->progressBarAcceleration->resize(0.375, 0.225, 0.36 * ((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)ind) - 10.0f * (float)ACC_PER_LEVEL)) / 4.0f), 0.06);
	men->progressBarAcceleration->setMax((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)ind) - 10.0f * (float)ACC_PER_LEVEL)));
	men->progressBarAcceleration->setValue((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)ind) - upgradedAcc)));

	float upgradedHand = (((float)app->mProfile->mCarInfos[ind].mHandlingUpgradePoints / 10.0f)) * (float)HAND_PER_LEVEL;
	men->progressBarHandling->resize(0.375, 0.315, 0.36 * ((carFactory::getBaseHandling((CAR_MODEL)ind) + 10.0f * (float)HAND_PER_LEVEL) / 1.563f), 0.06);
	men->progressBarHandling->setMax((carFactory::getBaseHandling((CAR_MODEL)ind) + 10.0f * (float)HAND_PER_LEVEL));
	men->progressBarHandling->setValue((carFactory::getBaseHandling((CAR_MODEL)ind) + upgradedHand));

	float upgradedNitro = (((float)app->mProfile->mCarInfos[ind].mNitroUpgradePoints / 10.0f)) * (float)NITRO_PER_LEVEL;
	men->progressBarNitro->resize(0.375, 0.405, 0.36 * ((carFactory::getBaseNitro((CAR_MODEL)ind) + 10.0f * (float)NITRO_PER_LEVEL) / 50.0f), 0.06);
	men->progressBarNitro->setMax((carFactory::getBaseNitro((CAR_MODEL)ind) + 10.0f * (float)NITRO_PER_LEVEL));
	men->progressBarNitro->setValue((carFactory::getBaseNitro((CAR_MODEL)ind) + upgradedNitro));

	if (app->mProfile->mCarInfos[ind].mNitroUpgradePoints == 100)
	{
		men->progressBarNitro->setFillColor(0.8f, 0.9f, 1.0f, 1.0f);
	}
	else
	{
		men->progressBarNitro->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);
	}

	if (app->mProfile->mCarInfos[ind].mHandlingUpgradePoints == 100)
	{
		men->progressBarHandling->setFillColor(0.8f, 0.9f, 1.0f, 1.0f);
	}
	else
	{
		men->progressBarHandling->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);
	}

	if (app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints == 100)
	{
		men->progressBarMaxSpeed->setFillColor(0.8f, 0.9f, 1.0f, 1.0f);
	}
	else
	{
		men->progressBarMaxSpeed->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);
	}

	if (app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints == 100)
	{
		men->progressBarAcceleration->setFillColor(0.8f, 0.9f, 1.0f, 1.0f);
	}
	else
	{
		men->progressBarAcceleration->setFillColor(0.0f, 0.5f, 1.0f, 1.0f);
	}

	std::stringstream sMaxSpeed;
	sMaxSpeed << (float)(carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + upgradedSpeed);
	sMaxSpeed << " km/h";

	men->labelMaxSpeedVal->mText = sMaxSpeed.str();

	std::stringstream sHandling;
	sHandling << (float)(carFactory::getBaseHandling((CAR_MODEL)ind) + upgradedHand);
	sHandling << " Gs";

	men->labelHandlingVal->mText = sHandling.str();

	std::stringstream sAcc;
	sAcc << (float)(carFactory::getBaseAcceleration((CAR_MODEL)ind) - upgradedAcc);
	sAcc << " s";

	men->labelAccelerationVal->mText = sAcc.str();

	std::stringstream sNitro;
	sNitro << (float)(carFactory::getBaseNitro((CAR_MODEL)ind) + upgradedNitro);
	sNitro << " km/h";

	men->labelNitroVal->mText = sNitro.str();

	std::stringstream ss2;
	ss2 <<  app->mProfile->mGold;
	men->labelGold->mText = ss2.str();

	std::stringstream ss3;
	ss3 <<  app->mProfile->mGem;
	men->labelGem->mText = ss3.str();

	// MAX SPEED
	if (app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints >= 100)
	{
		men->buttonUpgradeMaxSpeed->mVisible = false;
		men->labelMaxSpeedGold->mVisible = false;
		men->imageMaxSpeedGold->mVisible = false;
		men->labelMaxSpeedNextVal->mVisible = false;


	}
	else
	{

		std::stringstream priceMaxSpeed;
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		priceMaxSpeed <<  price;

		men->labelMaxSpeedGold->mText = priceMaxSpeed.str();

		std::stringstream sMaxSpeedNext;
		sMaxSpeedNext << ">> ";
		sMaxSpeedNext << (carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + upgradedSpeed) + SPEED_PER_LEVEL;
		sMaxSpeedNext << " km/h";

		men->labelMaxSpeedNextVal->mText =  sMaxSpeedNext.str();

	}

	// ACCELERATION
	if (app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints >= 100)
	{
		men->buttonUpgradeAcceleration->mVisible = false;
		men->labelAccGold->mVisible = false;
		men->imageAccGold->mVisible = false;

		men->labelAccNextVal->mVisible = false;


	}
	else
	{

		std::stringstream priceMaxAcc;
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		priceMaxAcc <<  price;

		men->labelAccGold->mText = priceMaxAcc.str();

		std::stringstream sAccNext;
		sAccNext << ">> ";
		sAccNext << (carFactory::getBaseAcceleration((CAR_MODEL)ind) - upgradedAcc) - ACC_PER_LEVEL;
		sAccNext << " s";

		men->labelAccNextVal->mText =  sAccNext.str();

	}

	// HANDLING
	if (app->mProfile->mCarInfos[ind].mHandlingUpgradePoints >= 100)
	{
		men->buttonUpgradeHandling->mVisible = false;


		men->labelHandlingGold->mVisible = false;
		men->imageHandlingGold->mVisible = false;

		men->labelHandlingNextVal->mVisible = false;


	}
	else
	{

		std::stringstream priceHandling;
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mHandlingUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		priceHandling <<  price;

		men->labelHandlingGold->mText = priceHandling.str();

		std::stringstream sHandlingNext;
		sHandlingNext << ">> ";
		sHandlingNext << (carFactory::getBaseHandling((CAR_MODEL)ind) + upgradedHand) + HAND_PER_LEVEL;
		sHandlingNext << " km/h";

		men->labelHandlingNextVal->mText =  sHandlingNext.str();

	}

	// NITRO
	if (app->mProfile->mCarInfos[ind].mNitroUpgradePoints >= 100)
	{
		men->buttonUpgradeNitro->mVisible = false;

		men->labelNitroGold->mVisible = false;
		men->imageNitroGold->mVisible = false;

		men->labelNitroNextVal->mVisible = false;


	}
	else
	{

		std::stringstream priceNitro;
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mNitroUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		priceNitro <<  price;

		men->labelNitroGold->mText = priceNitro.str();

		std::stringstream sNitroNext;
		sNitroNext << ">> ";
		sNitroNext << (carFactory::getBaseNitro((CAR_MODEL)ind) + upgradedNitro) + NITRO_PER_LEVEL;
		sNitroNext << " km/h";

		men->labelNitroNextVal->mText =  sNitroNext.str();

	}

	if (app->mProfile->getPerfectCarCount() >= 1 && app->mProfile->mAchivementStatus[11] == 0)
	{
		app->mProfile->mAchivementStatus[11] = 1;
		app->reqCheckAchivements = 1;
	}
	if (app->mProfile->getPerfectCarCount() >= 3 && app->mProfile->mAchivementStatus[12] == 0)
	{
		app->mProfile->mAchivementStatus[12] = 1;
		app->reqCheckAchivements = 1;
	}
	
}

void upgrademaxspeed_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	int ind = app->mUserCar->getCarModel();

	if (app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints < 100)
	{
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints += 10;
			engine::getInstance()->mSoundManager->playSound(0);
		}
		else
		{
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else if(app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints == 100)
	{



	}

	refreshComponents();
}


void upgradeacc_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	int ind = app->mUserCar->getCarModel();

	if (app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints < 100)
	{
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints += 10;
			engine::getInstance()->mSoundManager->playSound(0);
		}
		else
		{
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else if(app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints == 100)
	{



	}

	refreshComponents();

}

void upgradehandling_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	int ind = app->mUserCar->getCarModel();

	if (app->mProfile->mCarInfos[ind].mHandlingUpgradePoints < 100)
	{
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mHandlingUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mCarInfos[ind].mHandlingUpgradePoints += 10;
			engine::getInstance()->mSoundManager->playSound(0);
		}
		else
		{
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else if(app->mProfile->mCarInfos[ind].mHandlingUpgradePoints == 100)
	{


	}

	refreshComponents();

}


void upgradenitro_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	int ind = app->mUserCar->getCarModel();

	if (app->mProfile->mCarInfos[ind].mNitroUpgradePoints < 100)
	{
		float base = (app->mProfile->mCarInfos[ind].mPrice * 3.0) / 100.0f;
		float per = app->mProfile->mCarInfos[ind].mPrice / 100.0f;
		float lvl = (float)(app->mProfile->mCarInfos[ind].mNitroUpgradePoints) / 10.0f;
		int price = base + per * lvl;

		if (app->mProfile->mGold >= price)
		{
			app->mProfile->mGold -= price;
			app->mProfile->mCarInfos[ind].mNitroUpgradePoints += 10;
			engine::getInstance()->mSoundManager->playSound(0);
		}
		else
		{
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else if(app->mProfile->mCarInfos[ind].mNitroUpgradePoints == 100)
	{


	}

	refreshComponents();

}


upgradeMenu::upgradeMenu(int w, int h):
baseMenu(w, h)
{

}

void upgradeMenu::createComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	std::stringstream ss2;
	ss2 <<  app->mProfile->mGold;

	labelGold = new label(0.75, 0.02, ss2.str());
	labelGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGold);

	imageGold = createImage(0.08, 1.0, 0.7, 0.05, 0.02, "assets/gui/images/gold.png");

	std::stringstream ss3;
	ss3 <<  app->mProfile->mGem;

	labelGem = new label(0.55, 0.02, ss3.str());
	labelGem->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGem);

	imageGem = createImage(0.08, 1.0, 0.5, 0.05, 0.02, "assets/gui/images/gem.png");

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = upgradeBack_click;

	labelMaxSpeed = new label(0.15, 0.13, guiStrings::getString(19));
	labelMaxSpeed->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeed->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeed->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelMaxSpeed);

	labelAcceleration = new label(0.15, 0.22, guiStrings::getString(20));
	labelAcceleration->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAcceleration->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAcceleration->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelAcceleration);

	labelHandling = new label(0.15, 0.31, guiStrings::getString(21));
	labelHandling->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandling->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandling->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelHandling);

	labelNitro = new label(0.15, 0.4, guiStrings::getString(22));
	labelNitro->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitro->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitro->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelNitro);


	int type = app->mUserCar->getCarModel();

	float upgradedSpeed = (((float)app->mProfile->mCarInfos[type].mMaxSpeedUpgradePoints / 10.0f)) * (float)SPEED_PER_LEVEL;
	progressBarMaxSpeed = new progressBar(0.375, 0.135, 0.36 * ((carFactory::getBaseMaxSpeed((CAR_MODEL)type) + 50.0f) / 430.0f), 0.06, 0.001f);
	progressBarMaxSpeed->setMax(carFactory::getBaseMaxSpeed((CAR_MODEL)type) + 50.0f);
	progressBarMaxSpeed->setValue((carFactory::getBaseMaxSpeed((CAR_MODEL)type) + upgradedSpeed));
	engine::getInstance()->mGuiManager->addComponent(progressBarMaxSpeed);

	float upgradedAcc = (((float)app->mProfile->mCarInfos[type].mAccelerationUpgradePoints / 10.0f)) * (float)ACC_PER_LEVEL;
	progressBarAcceleration = new progressBar(0.375, 0.225, 0.36 * ((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)type) - 1.0f)) / 4.0f), 0.06, 0.001f);
	progressBarAcceleration->setMax((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)type) - 1.0f)));
	progressBarAcceleration->setValue((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)type) - upgradedAcc)));
	engine::getInstance()->mGuiManager->addComponent(progressBarAcceleration);

	float upgradedHand = (((float)app->mProfile->mCarInfos[type].mHandlingUpgradePoints / 10.0f)) * (float)HAND_PER_LEVEL;
	progressBarHandling = new progressBar(0.375, 0.315, 0.36 * ((carFactory::getBaseHandling((CAR_MODEL)type) + 0.275f) / 1.563f), 0.06, 0.001f);
	progressBarHandling->setMax((carFactory::getBaseHandling((CAR_MODEL)type) + 0.275f));
	progressBarHandling->setValue((carFactory::getBaseHandling((CAR_MODEL)type) + upgradedHand));
	engine::getInstance()->mGuiManager->addComponent(progressBarHandling);

	float upgradedNitro = (((float)app->mProfile->mCarInfos[type].mNitroUpgradePoints / 10.0f)) * (float)NITRO_PER_LEVEL;
	progressBarNitro = new progressBar(0.375, 0.405, 0.36 * ((carFactory::getBaseNitro((CAR_MODEL)type) + 25.0f) / 50.0f), 0.06, 0.001f);
	progressBarNitro->setMax((carFactory::getBaseNitro((CAR_MODEL)type) + 25.0f));
	progressBarNitro->setValue((carFactory::getBaseNitro((CAR_MODEL)type) + upgradedNitro));
	engine::getInstance()->mGuiManager->addComponent(progressBarNitro);



	std::stringstream sMaxSpeed;
	sMaxSpeed << (float)(carFactory::getBaseMaxSpeed((CAR_MODEL)type) + upgradedSpeed);
	sMaxSpeed << " km/h";

	labelMaxSpeedVal = new label(0.75, 0.13, sMaxSpeed.str());
	labelMaxSpeedVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedVal->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelMaxSpeedVal);

	std::stringstream sMaxSpeedNext;
	sMaxSpeedNext << (float)(carFactory::getBaseMaxSpeed((CAR_MODEL)type) + upgradedSpeed) + (float)SPEED_PER_LEVEL;
	sMaxSpeedNext << " km/h";

	labelMaxSpeedNextVal = new label(0.13, 0.91, sMaxSpeedNext.str());
	labelMaxSpeedNextVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedNextVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedNextVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelMaxSpeedNextVal);


	std::stringstream sAcc;
	sAcc << (float)(carFactory::getBaseAcceleration((CAR_MODEL)type) - upgradedAcc);
	sAcc << " s";

	labelAccelerationVal = new label(0.75, 0.22, sAcc.str());
	labelAccelerationVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccelerationVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccelerationVal->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelAccelerationVal);

	std::stringstream sAccNext;
	sAccNext << (float)(carFactory::getBaseAcceleration((CAR_MODEL)type) - upgradedAcc) - (float)ACC_PER_LEVEL;
	sAccNext << " s";

	labelAccNextVal = new label(0.33, 0.91, sAccNext.str());
	labelAccNextVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccNextVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccNextVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelAccNextVal);


	std::stringstream sHandling;
	sHandling << (float)(carFactory::getBaseHandling((CAR_MODEL)type) + upgradedHand);
	sHandling << " Gs";

	labelHandlingVal = new label(0.75, 0.31, sHandling.str());
	labelHandlingVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingVal->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelHandlingVal);

	std::stringstream sHandlingNext;
	sHandlingNext << (float)(carFactory::getBaseHandling((CAR_MODEL)type) + upgradedHand) + (float)HAND_PER_LEVEL;
	sHandlingNext << " Gs";

	labelHandlingNextVal = new label(0.53, 0.91, sHandlingNext.str());
	labelHandlingNextVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingNextVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingNextVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelHandlingNextVal);



	std::stringstream sNitro;
	sNitro << (float)(carFactory::getBaseNitro((CAR_MODEL)type) + upgradedNitro);
	sNitro << " km/h";

	labelNitroVal = new label(0.75, 0.4, sNitro.str());
	labelNitroVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroVal->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelNitroVal);

	std::stringstream sNitroNext;
	sNitroNext << (float)(carFactory::getBaseNitro((CAR_MODEL)type) + upgradedNitro) + (float)NITRO_PER_LEVEL;
	sNitroNext << " km/h";

	labelNitroNextVal = new label(0.73, 0.91, sNitroNext.str());
	labelNitroNextVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroNextVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroNextVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelNitroNextVal);



	buttonUpgradeMaxSpeed = createButton(0.32f, 1.0f, 0.2f, 0.76f, 0.11f,  "assets/gui/images/powupmaxspeed.png", "assets/gui/images/powupmaxspeeddown.png");
	buttonUpgradeMaxSpeed->mClick = upgrademaxspeed_click;


	buttonUpgradeAcceleration = createButton(0.32f, 1.0f, 0.4f, 0.76f, 0.10f,  "assets/gui/images/powupacc.png", "assets/gui/images/powupaccdown.png");
	buttonUpgradeAcceleration->mClick = upgradeacc_click;

	buttonUpgradeHandling = createButton(0.32f, 1.0f, 0.6f, 0.76f, 0.09f,  "assets/gui/images/powuphandling.png", "assets/gui/images/powuphandlingdown.png");
	buttonUpgradeHandling->mClick = upgradehandling_click;


	buttonUpgradeNitro = createButton(0.32f, 1.0f, 0.8f, 0.76f, 0.08f,  "assets/gui/images/powupnitro.png", "assets/gui/images/powupnitrodown.png");
	buttonUpgradeNitro->mClick = upgradenitro_click;

	std::stringstream priceMaxSpeed;
	priceMaxSpeed <<  87500;

	labelMaxSpeedGold = new label(0.18, 0.54, priceMaxSpeed.str());
	labelMaxSpeedGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelMaxSpeedGold);

	imageMaxSpeedGold = createImage(0.08, 1.0, 0.145, 0.57, 0.02, "assets/gui/images/gold.png");

	std::stringstream priceAcc;
	priceAcc <<  87500;

	labelAccGold = new label(0.38, 0.54, priceAcc.str());
	labelAccGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelAccGold);

	imageAccGold = createImage(0.08, 1.0, 0.345, 0.57, 0.02, "assets/gui/images/gold.png");


	std::stringstream priceHandling;
	priceHandling <<  87500;

	labelHandlingGold = new label(0.58, 0.54, priceHandling.str());
	labelHandlingGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelHandlingGold);

	imageHandlingGold = createImage(0.08, 1.0, 0.545, 0.57, 0.02, "assets/gui/images/gold.png");

	std::stringstream priceNitro;
	priceNitro <<  87500;

	labelNitroGold = new label(0.78, 0.54, priceNitro.str());
	labelNitroGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelNitroGold);

	imageNitroGold = createImage(0.08, 1.0, 0.745, 0.57, 0.02, "assets/gui/images/gold.png");

	disable();
}

void upgradeMenu::onLanguageChanged()
{
	labelMaxSpeed->mText = guiStrings::getString(19);
	labelAcceleration->mText = guiStrings::getString(20);
	labelHandling->mText = guiStrings::getString(21);
	labelNitro->mText = guiStrings::getString(22);

}

void upgradeMenu::enable()
{
	if (!mEnabled)
	{


		mEnabled = true;
		buttonBack->mVisible = true;

		imageGold->mVisible = true;
		labelGold->mVisible = true;
		imageGem->mVisible = true;
		labelGem->mVisible = true;


		labelMaxSpeed->mVisible = true;
		labelAcceleration->mVisible = true;
		labelHandling->mVisible = true;
		labelNitro->mVisible = true;

		progressBarMaxSpeed->mVisible = true;
		progressBarAcceleration->mVisible = true;
		progressBarHandling->mVisible = true;
		progressBarNitro->mVisible = true;

		labelMaxSpeedVal->mVisible = true;
		labelAccelerationVal->mVisible = true;
		labelHandlingVal->mVisible = true;
		labelNitroVal->mVisible = true;

		buttonUpgradeMaxSpeed->mVisible = true;
		buttonUpgradeAcceleration->mVisible = true;
		buttonUpgradeHandling->mVisible = true;
		buttonUpgradeNitro->mVisible = true;
		
		labelMaxSpeedNextVal->mVisible = true;
		labelAccNextVal->mVisible = true;
		labelHandlingNextVal->mVisible = true;
		labelNitroNextVal->mVisible = true;



		labelMaxSpeedGold->mVisible = true;
		imageMaxSpeedGold->mVisible = true;
		labelAccGold->mVisible = true;
		imageAccGold->mVisible = true;
		labelHandlingGold->mVisible = true;
		imageHandlingGold->mVisible = true;
		labelNitroGold->mVisible = true;
		imageNitroGold->mVisible = true;

		refreshComponents();
	}
}

void upgradeMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;
		buttonBack->mVisible = false;

		imageGold->mVisible = false;
		labelGold->mVisible = false;
		imageGem->mVisible = false;
		labelGem->mVisible = false;

		labelMaxSpeed->mVisible = false;
		labelAcceleration->mVisible = false;
		labelHandling->mVisible = false;
		labelNitro->mVisible = false;

		progressBarMaxSpeed->mVisible = false;
		progressBarAcceleration->mVisible = false;
		progressBarHandling->mVisible = false;
		progressBarNitro->mVisible = false;

		labelMaxSpeedVal->mVisible = false;
		labelAccelerationVal->mVisible = false;
		labelHandlingVal->mVisible = false;
		labelNitroVal->mVisible = false;

		buttonUpgradeMaxSpeed->mVisible = false;
		buttonUpgradeAcceleration->mVisible = false;
		buttonUpgradeHandling->mVisible = false;
		buttonUpgradeNitro->mVisible = false;

		labelMaxSpeedNextVal->mVisible = false;
		labelAccNextVal->mVisible = false;
		labelHandlingNextVal->mVisible = false;
		labelNitroNextVal->mVisible = false;


		labelMaxSpeedGold->mVisible = false;
		imageMaxSpeedGold->mVisible = false;
		labelAccGold->mVisible = false;
		imageAccGold->mVisible = false;
		labelHandlingGold->mVisible = false;
		imageHandlingGold->mVisible = false;
		labelNitroGold->mVisible = false;
		imageNitroGold->mVisible = false;


	}
}


void upgradeMenu::back()
{
	upgradeBack_click();
}

