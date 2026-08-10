
#include "garageMenu.h"
#include "../UltimateRaceApp.h"
#include "../actor/carFactory.h"
#include <sstream>


void colorEnable();
void driving_Tapped();
void updateCarInfo();
void lamp_Tapped();


void playnext_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PlayMenu);
    
    int type = app->mProfile->mActiveCar;
    if (app->mProfile->mCarInfos[type].mLocked == 1)
    {
        app->mProfile->mActiveCar = app->mProfile->mUnlockedActiveCar;
        app->mUserCar->setCarModel((CAR_MODEL)app->mProfile->mActiveCar);
        app->mUserCar->dirty = true;
        updateCarInfo();
    }
    
    
    app->mProfile->saveProfile();
}

void unlock_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int ind = app->mProfile->mActiveCar;

	if (app->mProfile->mCarInfos[ind].mPrice <= app->mProfile->mGold &&
			app->mProfile->mCarInfos[ind].mGemPrice <= app->mProfile->mGem)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGold -= app->mProfile->mCarInfos[ind].mPrice;
		app->mProfile->mGem -= app->mProfile->mCarInfos[ind].mGemPrice;
		app->mProfile->mCarInfos[ind].mLocked = 0;
		app->mProfile->mUnlockedActiveCar = app->mProfile->mActiveCar;

		men->buttonUnlockCar->mVisible = false;

		std::stringstream ss2;
		ss2 <<  app->mProfile->mGold;
		men->labelGold->mText = ss2.str();

		app->mProfile->saveProfile();

		updateCarInfo();
	}
	else
	{
		// send message to user
		engine::getInstance()->mSoundManager->playSound(1);
	}
}




void updateCarInfo()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	int ind = app->mProfile->mActiveCar;
	std::stringstream ss;

	int price = app->mProfile->getCarPrice(ind);
	ss << price;

	float w, h;





	men->mFont->getTextSize(app->mProfile->mCarInfos[ind].mModelName, &w, &h);
	float x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelCarInfo->mLeft = x;
	men->labelCarInfo->mText = app->mProfile->mCarInfos[ind].mModelName;

	men->mFont->getTextSize(ss.str(), &w, &h);
	x = 0.5 - (w /  (float)men->mWidth) * 0.5;
	men->labelCarPrice->mLeft = x;
	men->labelCarPrice->mText = ss.str();

	float halfw = ((0.08 * (float)men->mHeight) / (float)men->mWidth) * 0.75;
	men->resizeImage(0.08, 1.0, x - halfw, 0.87, men->imageCarPrice);

	if (app->mProfile->mCarInfos[ind].mLocked == 1)
	{
		men->buttonUnlockCar->mVisible = true;


		if (app->mProfile->mCarInfos[ind].mGemPrice > 0)
		{
			
			men->labelCarGemPrice->mVisible = true;
			men->imageCarGemPrice->mVisible = true;

			std::stringstream sunldist;
			sunldist << app->mProfile->mCarInfos[ind].mGemPrice;


			men->labelCarGemPrice->mText = sunldist.str();

			men->mFont->getTextSize(sunldist.str(), &w, &h);
			x = 0.475 - (w /  (float)men->mWidth) * 0.5;
			men->labelCarGemPrice->mLeft = x;

			if (app->mProfile->mCarInfos[ind].mGemPrice > app->mProfile->mGem )
			{
				men->labelCarGemPrice->setTextColor(1.0f, 0.25f, 0.0f, 0.8f);
				men->labelCarGemPrice->setDownTextColor(1.0f, 0.25f, 0.0f, 0.8f);
			}
			else
			{
				men->labelCarGemPrice->setTextColor(men->mTextColor[0], men->mTextColor[1], men->mTextColor[2], men->mTextColor[3]);
				men->labelCarGemPrice->setDownTextColor(men->mTextColor[0], men->mTextColor[1], men->mTextColor[2], men->mTextColor[3]);
			}
		}
		else
		{
			men->labelCarGemPrice->mVisible = false;
			men->imageCarGemPrice->mVisible = false;
		}
		



		if (app->mProfile->mCarInfos[ind].mPrice > app->mProfile->mGold )
		{
			men->labelCarPrice->setTextColor(1.0f, 0.25f, 0.0f, 0.8f);
			men->labelCarPrice->setDownTextColor(1.0f, 0.25f, 0.0f, 0.8f);
		}
		else
		{
			men->labelCarPrice->setTextColor(men->mTextColor[0], men->mTextColor[1], men->mTextColor[2], men->mTextColor[3]);
			men->labelCarPrice->setDownTextColor(men->mTextColor[0], men->mTextColor[1], men->mTextColor[2], men->mTextColor[3]);
		}

	}
	else
	{
		men->buttonUnlockCar->mVisible = false;
		men->labelCarGemPrice->mVisible = false;
		men->imageCarGemPrice->mVisible = false;

		men->labelCarPrice->setTextColor(men->mTextColor[0], men->mTextColor[1], men->mTextColor[2], men->mTextColor[3]);
		men->labelCarPrice->setDownTextColor(men->mTextColor[0], men->mTextColor[1], men->mTextColor[2], men->mTextColor[3]);
	}

	std::stringstream ss2;
	ss2 <<  app->mProfile->mGold;
	men->labelGold->mText = ss2.str();

	std::stringstream ss3;
	ss3<<  app->mProfile->mGem;
	men->labelGem->mText = ss3.str();

	float upgradedSpeed = (((float)app->mProfile->mCarInfos[ind].mMaxSpeedUpgradePoints / 10.0f)) * (float)SPEED_PER_LEVEL;
	men->progressBarMaxSpeed->resize(0.29, 0.16, 0.3 * ((carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + 10.0f * (float)SPEED_PER_LEVEL) / 430.0f), 0.04);
	men->progressBarMaxSpeed->setMax(carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + 10.0f * (float)SPEED_PER_LEVEL);
	men->progressBarMaxSpeed->setValue((carFactory::getBaseMaxSpeed((CAR_MODEL)ind) + upgradedSpeed));

	float upgradedAcc = (((float)app->mProfile->mCarInfos[ind].mAccelerationUpgradePoints / 10.0f)) * (float)ACC_PER_LEVEL;
	men->progressBarAcceleration->resize(0.29, 0.23, 0.3 * ((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)ind) - 10.0f * (float)ACC_PER_LEVEL)) / 4.0f), 0.04);
	men->progressBarAcceleration->setMax((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)ind) - 10.0f * (float)ACC_PER_LEVEL)));
	men->progressBarAcceleration->setValue((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)ind) - upgradedAcc)));

	float upgradedHand = (((float)app->mProfile->mCarInfos[ind].mHandlingUpgradePoints / 10.0f)) * (float)HAND_PER_LEVEL;
	men->progressBarHandling->resize(0.29, 0.3, 0.3 * ((carFactory::getBaseHandling((CAR_MODEL)ind) + 10.0f * (float)HAND_PER_LEVEL) / 1.563f), 0.04);
	men->progressBarHandling->setMax((carFactory::getBaseHandling((CAR_MODEL)ind) + 10.0f * (float)HAND_PER_LEVEL));
	men->progressBarHandling->setValue((carFactory::getBaseHandling((CAR_MODEL)ind) + upgradedHand));

	float upgradedNitro = (((float)app->mProfile->mCarInfos[ind].mNitroUpgradePoints / 10.0f)) * (float)NITRO_PER_LEVEL;
	men->progressBarNitro->resize(0.29, 0.37, 0.3 * ((carFactory::getBaseNitro((CAR_MODEL)ind) + 10.0f * (float)NITRO_PER_LEVEL) / 50.0f), 0.04);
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


	if (app->mProfile->mCarInfos[ind].mLocked == 1)
	{
		men->tapButtonDriving->mTapped = true;
		driving_Tapped();

		men->tapButtonColor->mEnabled = false;
		men->tapButtonPlate->mEnabled = false;
		men->tapButtonLamp->mEnabled = false;
		men->buttonUpgrade->mEnabled = false;

	}
	else
	{
		men->tapButtonColor->mEnabled = true;
		men->tapButtonPlate->mEnabled = true;
		men->buttonUpgrade->mEnabled = true;
		men->tapButtonLamp->mEnabled = true;


	}



}

void getInfoFromProfile()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int type = app->mUserCar->getCarModel();

	int indx =  app->mProfile->mCarInfos[type].mSelectedColorIndex;
	men->mColorIndex = indx;
	men->mNeonColorIndex = app->mProfile->mCarInfos[type].mSelectedNeonColorIndex;

	men->buttonPreviousCar->mEnabled = true;
	men->buttonNextCar->mEnabled = true;

	int order = app->mProfile->getCarOrder(type);
	if (order == 0)
		men->buttonPreviousCar->mEnabled = false;
	if (order == (int)MAX_MODEL_NUMBER - 1)
		men->buttonNextCar->mEnabled = false;
	
}

void nextCar_click()
{
	
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));



	if (app->mUserCar->nextCar())
	{
		engine::getInstance()->mSoundManager->playSound(0);
		getInfoFromProfile();


		int type = app->mUserCar->getCarModel();

		app->mProfile->mActiveCar = type;
		if (app->mProfile->mCarInfos[type].mLocked == 0)
			app->mProfile->mUnlockedActiveCar = type;

		int r,g,b;
		int index = app->mProfile->mCarInfos[type].mColorIndices[men->mColorIndex];
		
		app->mCarColors->getColor(index, &r, &g, &b);
		app->mUserCar->setColor(r, g, b);

		app->mProfile->mCarInfos[type].mSelectedNeonColorIndex = men->mNeonColorIndex;
		app->mUserCar->getCarGraphics()->setNeonColor( app->mCarColors->getNeonColor(men->mNeonColorIndex));

		app->mPlateEditTextCheckRequest = 1;

		if (men->tapButtonColor->mTapped)
			colorEnable();
		else if (men->tapButtonLamp->mTapped)
			colorEnable();

		updateCarInfo();

		app->mProfile->saveProfile();
	}
}

void previousCar_click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));


	if (app->mUserCar->previousCar())
	{
		engine::getInstance()->mSoundManager->playSound(0);
		getInfoFromProfile();

		int type = app->mUserCar->getCarModel();

		app->mProfile->mActiveCar = type;
		if (app->mProfile->mCarInfos[type].mLocked == 0)
			app->mProfile->mUnlockedActiveCar = type;

		int r,g,b;
		int index = app->mProfile->mCarInfos[type].mColorIndices[men->mColorIndex];

		app->mCarColors->getColor(index, &r, &g, &b);
		app->mUserCar->setColor(r, g, b);
		
		app->mProfile->mCarInfos[type].mSelectedNeonColorIndex = men->mNeonColorIndex;
		app->mUserCar->getCarGraphics()->setNeonColor( app->mCarColors->getNeonColor(men->mNeonColorIndex));


		app->mPlateEditTextCheckRequest = 1;

		if (men->tapButtonColor->mTapped)
			colorEnable();
		else if (men->tapButtonLamp->mTapped)
			colorEnable();

		updateCarInfo();

		app->mProfile->saveProfile();
	}
}

void garageBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::MainMenu);


	int type = app->mProfile->mActiveCar;
	if (app->mProfile->mCarInfos[type].mLocked == 1)
	{
		app->mProfile->mActiveCar = app->mProfile->mUnlockedActiveCar;
		app->mUserCar->setCarModel((CAR_MODEL)app->mProfile->mActiveCar);
		app->mUserCar->dirty = true;
		updateCarInfo();
	}


	app->mProfile->saveProfile();

}

void snapShot_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::SnapShotMenu);

	app->mProfile->saveProfile();

}

void purchase_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::PurchaseMenu);

	app->mProfile->saveProfile();

}

void colorWindow0_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	if (men->tapButtonColor->mTapped == true)
		men->mColorIndex = 0;
	else
		men->mNeonColorIndex = 0;

	colorEnable();
}
void colorWindow1_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	if (men->tapButtonColor->mTapped == true)
		men->mColorIndex = 1;
	else
		men->mNeonColorIndex = 1;
	colorEnable();
}
void colorWindow2_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	if (men->tapButtonColor->mTapped == true)
		men->mColorIndex = 2;
	else
		men->mNeonColorIndex = 2;
	colorEnable();
}
void colorWindow3_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);
	if (men->tapButtonColor->mTapped == true)
		men->mColorIndex = 3;
	else
		men->mNeonColorIndex = 3;
	colorEnable();
}
void colorWindow4_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	int type = app->mUserCar->getCarModel();

	if (men->tapButtonColor->mTapped == true)
	{
		if (app->mProfile->mCarInfos[type].mUnlockedColors[4] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mColorIndex = 4;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else
	{
		if (app->mProfile->mCarInfos[type].mUnlockedNeonColors[4] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mNeonColorIndex = 4;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}

	
}
void colorWindow5_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	int type = app->mUserCar->getCarModel();

	if (men->tapButtonColor->mTapped == true)
	{
		if (app->mProfile->mCarInfos[type].mUnlockedColors[5] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mColorIndex = 5;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else
	{
		if (app->mProfile->mCarInfos[type].mUnlockedNeonColors[5] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mNeonColorIndex = 5;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
}
void colorWindow6_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	int type = app->mUserCar->getCarModel();

	if (men->tapButtonColor->mTapped == true)
	{
		if (app->mProfile->mCarInfos[type].mUnlockedColors[6] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mColorIndex = 6;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else
	{
		if (app->mProfile->mCarInfos[type].mUnlockedNeonColors[6] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mNeonColorIndex = 6;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
}
void colorWindow7_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	int type = app->mUserCar->getCarModel();

	if (men->tapButtonColor->mTapped == true)
	{
		if (app->mProfile->mCarInfos[type].mUnlockedColors[7] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mColorIndex = 7;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
	else
	{
		if (app->mProfile->mCarInfos[type].mUnlockedNeonColors[7] == 1)
		{
			engine::getInstance()->mSoundManager->playSound(0);
			men->mNeonColorIndex = 7;
			colorEnable();
		}
		else
		{
			// send message to user
			engine::getInstance()->mSoundManager->playSound(1);
		}
	}
}

void colorUnlock0_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int type = app->mUserCar->getCarModel();

	if (1 <= app->mProfile->mGem)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGem -= 1;

		if (men->tapButtonColor->mTapped == true)
		{
			app->mProfile->mCarInfos[type].mUnlockedColors[4] = 1;
		}
		else
		{
			app->mProfile->mCarInfos[type].mUnlockedNeonColors[4] = 1;
		}

		std::stringstream ss2;
		ss2 <<  app->mProfile->mGem;
		men->labelGem->mText = ss2.str();

		app->mProfile->saveProfile();

		colorEnable();
	}
	else
	{
		// send message to user
		engine::getInstance()->mSoundManager->playSound(1);
	}
}
void colorUnlock1_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int type = app->mUserCar->getCarModel();

	if (1 <= app->mProfile->mGem)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGem -= 1;

		if (men->tapButtonColor->mTapped == true)
		{
			app->mProfile->mCarInfos[type].mUnlockedColors[5] = 1;
		}
		else
		{
			app->mProfile->mCarInfos[type].mUnlockedNeonColors[5] = 1;
		}

		std::stringstream ss2;
		ss2 <<  app->mProfile->mGem;
		men->labelGem->mText = ss2.str();

		app->mProfile->saveProfile();

		colorEnable();
	}
	else
	{
		// send message to user
		engine::getInstance()->mSoundManager->playSound(1);
	}
}
void colorUnlock2_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int type = app->mUserCar->getCarModel();

	if (1 <= app->mProfile->mGem)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGem -= 1;

		if (men->tapButtonColor->mTapped == true)
		{
			app->mProfile->mCarInfos[type].mUnlockedColors[6] = 1;
		}
		else
		{
			app->mProfile->mCarInfos[type].mUnlockedNeonColors[6] = 1;
		}

		std::stringstream ss2;
		ss2 <<  app->mProfile->mGem;
		men->labelGem->mText = ss2.str();

		app->mProfile->saveProfile();

		colorEnable();
	}
	else
	{
		// send message to user
		engine::getInstance()->mSoundManager->playSound(1);
	}
}
void colorUnlock3_Click()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int type = app->mUserCar->getCarModel();

	if (1 <= app->mProfile->mGem)
	{
		engine::getInstance()->mSoundManager->playSound(0);
		app->mProfile->mGem -= 1;

		if (men->tapButtonColor->mTapped == true)
		{
			app->mProfile->mCarInfos[type].mUnlockedColors[7] = 1;
		}
		else
		{
			app->mProfile->mCarInfos[type].mUnlockedNeonColors[7] = 1;
		}

		std::stringstream ss2;
		ss2 <<  app->mProfile->mGem;
		men->labelGem->mText = ss2.str();

		app->mProfile->saveProfile();

		colorEnable();
	}
	else
	{
		// send message to user
		engine::getInstance()->mSoundManager->playSound(1);
	}
}
void colorDisable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	for (int i = 0; i < 8; i++)
	{
		men->imageColors[i]->mVisible = false;
		men->imageColorWindows[i]->mVisible = false;
		men->imageColorSelectedWindows[i]->mVisible = false;

		if (i < 4)
		{
			men->buttonUnlockColors[i]->mVisible = false;	
			men->imageGemUnlockColors[i]->mVisible = false;	
			
		}
	}

	men->imageOffColor->mVisible = false;	
	
}



void colorEnable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));
	int type = app->mUserCar->getCarModel();
	
	if (men->tapButtonColor->mTapped == true)
	{
		int r,g,b;
		int index = app->mProfile->mCarInfos[type].mColorIndices[men->mColorIndex];

		app->mCarColors->getColor(index, &r, &g, &b);
		app->mUserCar->setColor(r, g, b);

		// rollback
		for (int i = 0; i <8; i++)
		{
			int indexR = app->mProfile->mCarInfos[type].mColorIndices[i];

			if (indexR >= 0 && indexR <= 24)
			{
				int lr,lg,lb;

				app->mCarColors->getColor(indexR, &lr, &lg, &lb);
				men->imageColors[i]->mColor[0] = (float)lr / 16.0f;
				men->imageColors[i]->mColor[1] = (float)lg / 16.0f;
				men->imageColors[i]->mColor[2] = (float)lb / 16.0f;
				men->imageColors[i]->mVisible = true;

				//LOGE("colorindex : %i   indexR : %i ",men->mColorIndex , indexR);
				if (i == men->mColorIndex)
				{
					men->imageColorSelectedWindows[i]->mVisible = true;
					men->imageColorWindows[i]->mVisible = false;
				}
				else
				{
					men->imageColorSelectedWindows[i]->mVisible = false;
					men->imageColorWindows[i]->mVisible = true;
				}

				if (i >= 4)
				{
					if (app->mProfile->mCarInfos[type].mUnlockedColors[i] == 0)
					{
						men->buttonUnlockColors[i - 4]->mVisible = true;
						men->imageGemUnlockColors[i - 4]->mVisible = true;
						
					}		
					else
					{
						men->buttonUnlockColors[i - 4]->mVisible = false;
						men->imageGemUnlockColors[i - 4]->mVisible = false;
					}
				}

			}
		}

		men->imageOffColor->mVisible = false;	
	}
	else
	{
		app->mProfile->mCarInfos[type].mSelectedNeonColorIndex = men->mNeonColorIndex;
		app->mUserCar->getCarGraphics()->setNeonColor( app->mCarColors->getNeonColor(men->mNeonColorIndex));


		// rollback
		for (int i = 0; i <8; i++)
		{
			
			vec4 color = app->mCarColors->getNeonColor(i);
				
			men->imageColors[i]->mColor[0] = color.x;
			men->imageColors[i]->mColor[1] = color.y;
			men->imageColors[i]->mColor[2] = color.z;
			men->imageColors[i]->mVisible = true;

			if (i == men->mNeonColorIndex)
			{
				men->imageColorSelectedWindows[i]->mVisible = true;
				men->imageColorWindows[i]->mVisible = false;
			}
			else
			{
				men->imageColorSelectedWindows[i]->mVisible = false;
				men->imageColorWindows[i]->mVisible = true;
			}

			if (i >= 4)
			{
				if (app->mProfile->mCarInfos[type].mUnlockedNeonColors[i] == 0)
				{
					men->buttonUnlockColors[i - 4]->mVisible = true;
					men->imageGemUnlockColors[i - 4]->mVisible = true;
				}			
				else
				{
					men->buttonUnlockColors[i - 4]->mVisible = false;
					men->imageGemUnlockColors[i - 4]->mVisible = false;
				}
			}
			
		}

		men->imageOffColor->mVisible = true;
		
	}
	

}

void plateDisable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	
	app->mPlateEditTextVisibilityRequest = 2;


}

void plateEnable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->mPlateEditTextVisibilityRequest = 1;

}



void drivingDisable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	men->labelMaxSpeed->mVisible = false;
	men->labelAcceleration->mVisible = false;
	men->labelHandling->mVisible = false;
	men->labelNitro->mVisible = false;

	men->progressBarMaxSpeed->mVisible = false;
	men->progressBarAcceleration->mVisible = false;
	men->progressBarHandling->mVisible = false;
	men->progressBarNitro->mVisible = false;

	men->buttonUpgrade->mVisible = false;

	men->labelMaxSpeedVal->mVisible = false;
	men->labelAccelerationVal->mVisible = false;
	men->labelHandlingVal->mVisible = false;
	men->labelNitroVal->mVisible = false;


}

void drivingEnable()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	men->labelMaxSpeed->mVisible = true;
	men->labelAcceleration->mVisible = true;
	men->labelHandling->mVisible = true;
	men->labelNitro->mVisible = true;

	men->progressBarMaxSpeed->mVisible = true;
	men->progressBarAcceleration->mVisible = true;
	men->progressBarHandling->mVisible = true;
	men->progressBarNitro->mVisible = true;

	men->buttonUpgrade->mVisible = true;

	int ind = app->mProfile->mActiveCar;


	men->labelMaxSpeedVal->mVisible = true;
	men->labelAccelerationVal->mVisible = true;
	men->labelHandlingVal->mVisible = true;
	men->labelNitroVal->mVisible = true;

}

void color_Tapped()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	

	men->tapButtonPlate->mTapped = false;
	men->tapButtonDriving->mTapped = false;
	men->tapButtonLamp->mTapped = false;

	colorEnable();

	plateDisable();
	drivingDisable();


}

void lamp_Tapped()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);



	men->tapButtonPlate->mTapped = false;
	men->tapButtonDriving->mTapped = false;
	men->tapButtonColor->mTapped = false;

	colorEnable();

	plateDisable();
	drivingDisable();


}


void plate_Tapped()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	men->tapButtonColor->mTapped = false;
	men->tapButtonDriving->mTapped = false;
	men->tapButtonLamp->mTapped = false;

	plateEnable();

	colorDisable();
	drivingDisable();
	
}




void driving_Tapped()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	garageMenu* men = dynamic_cast<garageMenu*>(app->mGui->getMenu(gui::GarageMenu));

	engine::getInstance()->mSoundManager->playSound(0);

	
	men->tapButtonPlate->mTapped = false;
	men->tapButtonColor->mTapped = false;
	men->tapButtonLamp->mTapped = false;

	drivingEnable();

	plateDisable();
	colorDisable();
	
}

void upgrade_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::UpgradeMenu);

	app->mProfile->saveProfile();
}

garageMenu::garageMenu(int w, int h):
baseMenu(w, h)
{
	 mColorIndex = 0;
	 mNeonColorIndex = 0;
}

void garageMenu::createComponents()
{



	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);



	buttonNextCar = createButton(0.25f, 1.0f, 0.85f, 0.62f, 0.08f, "assets/gui/images/next.png", "assets/gui/images/nextdown.png");
	buttonNextCar->setDisabledTextureName("assets/gui/images/nextdisabled.png");
	buttonNextCar->mClick = nextCar_click;

	buttonPreviousCar = createButton(0.25f, 1.0f, 0.15f, 0.62f, 0.08f, "assets/gui/images/prev.png", "assets/gui/images/prevdown.png");
	buttonPreviousCar->setDisabledTextureName("assets/gui/images/prevdisabled.png");
	buttonPreviousCar->mClick = previousCar_click;

	getInfoFromProfile();

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = garageBack_click;

	buttonSnapShot = createButton(0.15f, 1.0f, 0.9f, 0.1f, 0.07f,  "assets/gui/images/snapshot.png", "assets/gui/images/snapshotdown.png");
	buttonSnapShot->mClick = snapShot_click;

	buttonPurchase = createButton(0.12f, 3.0f, 0.15f, 0.92f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonPurchase->mText = guiStrings::getString(18);
	buttonPurchase->mClick = purchase_click;

	buttonPurchaseGem = createButton(0.12f, 3.0f, 0.85f, 0.92f, 0.07f,  "assets/gui/images/squareblue.png", "assets/gui/images/squaredown.png");
	buttonPurchaseGem->mText = guiStrings::getString(24);
	buttonPurchaseGem->setTextColor(0.6, 0.8, 1.2, mTextColor[3]);
	buttonPurchaseGem->setDownTextColor(0.8, 1.0, 1.4, mDownTextColor[3]);

	buttonPurchaseGem->mClick = playnext_click;

	buttonUnlockCar = createButton(0.25f, 1.0f, 0.5f, 0.64f, 0.16f,  "assets/gui/images/lock.png", "assets/gui/images/lockdown.png");
	buttonUnlockCar->mClick = unlock_click;

	tapButtonDriving = createTapButton(0.13f, 1.8f, 0.28f, 0.075f, 0.11f,  "assets/gui/images/driving.png", "assets/gui/images/drivingdown.png");
	tapButtonDriving->updateUV(0, 0.22, 1, 0.78);
	tapButtonDriving->mTapped = false;
	tapButtonDriving->mTouchDown = driving_Tapped;

	tapButtonColor = createTapButton(0.13f, 1.8f, 0.43f, 0.075f, 0.09f,  "assets/gui/images/paint.png", "assets/gui/images/paintdown.png");
	tapButtonColor->mDisabledTextureName = "assets/gui/images/paintdisabled.png";
	tapButtonColor->updateUV(0, 0.22, 1, 0.78);
	tapButtonColor->mTapped = true;
	tapButtonColor->mTouchDown = color_Tapped;

	tapButtonPlate = createTapButton(0.13f, 1.8f, 0.58f, 0.075f, 0.08f,  "assets/gui/images/plate.png", "assets/gui/images/platedown.png");
	tapButtonPlate->mDisabledTextureName = "assets/gui/images/platedisabled.png";
	tapButtonPlate->updateUV(0, 0.22, 1, 0.78);
	tapButtonPlate->mTapped = false;
	tapButtonPlate->mTouchDown = plate_Tapped;


	tapButtonLamp = createTapButton(0.13f, 1.8f, 0.73f, 0.075f, 0.09f,  "assets/gui/images/lamp.png", "assets/gui/images/lampdown.png");
	tapButtonLamp->mDisabledTextureName = "assets/gui/images/lampdisabled.png";
	tapButtonLamp->updateUV(0, 0.22, 1, 0.78);
	tapButtonLamp->mTapped = false;
	tapButtonLamp->mTouchDown = lamp_Tapped;




	for (int i = 0; i < 8; i++)
	{
		int r,g,b;
		app->mCarColors->getColor(i, &r, &g, &b);

		float height = 0.12;

		// TODO test with galaxy mini
		if (mHeight <= 240)
			height = 0.1;

		float width = ((height * (float)mHeight)) / (float)mWidth;

		float woff= 0.012;

		imageColors[i] = new image(0.5f - (width + woff) * 4.0f + woff * 0.5+ (float)i * (width + woff), 0.23f, width, height, 0.19f + (float)i * 0.01);
		imageColors[i]->setTextureName(0, "assets/gui/images/color.png");
		imageColors[i]->mColored = true;
		imageColors[i]->mColor[0] = (float)r / 16.0f;
		imageColors[i]->mColor[1] = (float)g / 16.0f;
		imageColors[i]->mColor[2] = (float)b / 16.0f;
		engine::getInstance()->mGuiManager->addComponent(imageColors[i]);

		if (i == 0)
		{
			imageOffColor = new image(0.5f - (width + woff) * 4.0f + woff * 0.5 + width * 0.2, 0.23f + height * 0.2, width * 0.6, height * 0.6, 0.14f);
			imageOffColor->setTextureName(0, "assets/gui/images/wrongway.png");			
			engine::getInstance()->mGuiManager->addComponent(imageOffColor);
		}

		imageColorWindows[i] = new image(0.5f - (width + woff) * 4.0f + woff * 0.5+ (float)i * (width + woff), 0.23f, width, height, 0.13f + (float)i * 0.01);
		imageColorWindows[i]->setTextureName(0, "assets/gui/images/colorcerceve.png");
		engine::getInstance()->mGuiManager->addComponent(imageColorWindows[i]);

		imageColorSelectedWindows[i] = new image(0.5f - (width + woff) * 4.0f + woff * 0.5+ (float)i * (width + woff), 0.23f, width, height, 0.13f + (float)i * 0.01);
		imageColorSelectedWindows[i]->setTextureName(0, "assets/gui/images/colorcercevesecili.png");
		engine::getInstance()->mGuiManager->addComponent(imageColorSelectedWindows[i]);

		if (i == 0)
			imageColors[i]->mClick = colorWindow0_Click;
		if (i == 1)
			imageColors[i]->mClick = colorWindow1_Click;
		if (i == 2)
			imageColors[i]->mClick = colorWindow2_Click;
		if (i == 3)
			imageColors[i]->mClick = colorWindow3_Click;
		if (i == 4)
			imageColors[i]->mClick = colorWindow4_Click;
		if (i == 5)
			imageColors[i]->mClick = colorWindow5_Click;
		if (i == 6)
			imageColors[i]->mClick = colorWindow6_Click;
		if (i == 7)
			imageColors[i]->mClick = colorWindow7_Click;
	}

	for (int i = 0; i < 4; i++)
	{
		
		float height = 0.12;

		// TODO test with galaxy mini
		if (mHeight <= 240)
			height = 0.1;

		float width = ((height * (float)mHeight)) / (float)mWidth;

		float woff= 0.012;

		buttonUnlockColors[i] = new button(0.5f - (width + woff) * 4.0f + woff * 0.5+ (float)(i + 4) * (width + woff), 0.34f, width, height, 0.11f + (float)(i + 4) * 0.01, "assets/gui/images/lock.png");
		buttonUnlockColors[i]->setTextureName(0, "assets/gui/images/lock.png");
		buttonUnlockColors[i]->setDownTextureName("assets/gui/images/lockdown.png");
		engine::getInstance()->mGuiManager->addComponent(buttonUnlockColors[i]);

	
		imageGemUnlockColors[i] = createImage(0.07, 1.0, width * 0.5 + 0.5f - (width + woff) * 4.0f + woff * 0.5+ (float)(i + 4) * (width + woff), 0.23f + height * 0.5, 0.11f + (float)(i + 4) * 0.01, "assets/gui/images/gem.png");
		imageGemUnlockColors[i]->setTextureName(0, "assets/gui/images/gemsmall.png");
		engine::getInstance()->mGuiManager->addComponent(imageGemUnlockColors[i]);


		if (i == 0)
			buttonUnlockColors[i]->mClick = colorUnlock0_Click;
		if (i == 1)
			buttonUnlockColors[i]->mClick = colorUnlock1_Click;
		if (i == 2)
			buttonUnlockColors[i]->mClick = colorUnlock2_Click;
		if (i == 3)
			buttonUnlockColors[i]->mClick = colorUnlock3_Click;
	
	}

	


	

	int ind = app->mProfile->mActiveCar;
	std::stringstream ss;
	ss <<  app->mProfile->mCarInfos[ind].mPrice;




	float w, h;


	float x = 0.5 - (w /  (float)mWidth) * 0.5;

	labelCarInfo = new label(x, 0.9, app->mProfile->mCarInfos[ind].mModelName);
	labelCarInfo->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCarInfo->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCarInfo->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelCarInfo);

	mFont->getTextSize(ss.str(), &w, &h);
	x = 0.5 - (w /  (float)mWidth) * 0.5;
	labelCarPrice = new label(x, 0.84, ss.str());
	labelCarPrice->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCarPrice->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCarPrice->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelCarPrice);

	std::stringstream ss2;
	ss2 <<  app->mProfile->mGold;

	labelGold = new label(0.15, 0.79, ss2.str());
	labelGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGold);

	imageGold = createImage(0.06, 1.0, 0.1, 0.83, 0.02, "assets/gui/images/gold.png");

	std::stringstream ss3;
	ss3<<  app->mProfile->mGem;

	labelGem = new label(0.15, 0.72, ss3.str());
	labelGem->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGem);

	imageGem = createImage(0.06, 1.0, 0.1, 0.76, 0.02, "assets/gui/images/gem.png");

	float halfw = ((0.08 * (float)mHeight) / (float)mWidth) * 0.75;
	imageCarPrice = createImage(0.08, 1.0, x - halfw, 0.87, 0.02, "assets/gui/images/gold.png");


	labelMaxSpeed = new label(0.15, 0.16, guiStrings::getString(19));
	labelMaxSpeed->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeed->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeed->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelMaxSpeed);

	labelAcceleration = new label(0.15, 0.23, guiStrings::getString(20));
	labelAcceleration->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAcceleration->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAcceleration->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelAcceleration);

	labelHandling = new label(0.15, 0.3, guiStrings::getString(21));
	labelHandling->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandling->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandling->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelHandling);

	labelNitro = new label(0.15, 0.37, guiStrings::getString(22));
	labelNitro->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitro->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitro->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelNitro);


	int type = app->mUserCar->getCarModel();

	float upgradedSpeed = (((float)app->mProfile->mCarInfos[type].mMaxSpeedUpgradePoints / 10.0f)) * (float)SPEED_PER_LEVEL;
	progressBarMaxSpeed = new progressBar(0.29, 0.16, 0.3 * ((carFactory::getBaseMaxSpeed((CAR_MODEL)type) + 50.0f) / 430.0f), 0.04, 0.001f);
	progressBarMaxSpeed->setMax(carFactory::getBaseMaxSpeed((CAR_MODEL)type) + 50.0f);
	progressBarMaxSpeed->setValue((carFactory::getBaseMaxSpeed((CAR_MODEL)type) + upgradedSpeed));
	engine::getInstance()->mGuiManager->addComponent(progressBarMaxSpeed);

	float upgradedAcc = (((float)app->mProfile->mCarInfos[type].mAccelerationUpgradePoints / 10.0f)) * (float)ACC_PER_LEVEL;
	progressBarAcceleration = new progressBar(0.29, 0.23, 0.3 * ((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)type) - 1.0f)) / 4.0f), 0.04, 0.001f);
	progressBarAcceleration->setMax((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)type) - 1.0f)));
	progressBarAcceleration->setValue((6.0 - (carFactory::getBaseAcceleration((CAR_MODEL)type) - upgradedAcc)));
	engine::getInstance()->mGuiManager->addComponent(progressBarAcceleration);

	float upgradedHand = (((float)app->mProfile->mCarInfos[type].mHandlingUpgradePoints / 10.0f)) * (float)HAND_PER_LEVEL;
	progressBarHandling = new progressBar(0.29, 0.3, 0.3 * ((carFactory::getBaseHandling((CAR_MODEL)type) + 0.275f) / 1.563f), 0.04, 0.001f);
	progressBarHandling->setMax((carFactory::getBaseHandling((CAR_MODEL)type) + 0.275f));
	progressBarHandling->setValue((carFactory::getBaseHandling((CAR_MODEL)type) + upgradedHand));
	engine::getInstance()->mGuiManager->addComponent(progressBarHandling);

	float upgradedNitro = (((float)app->mProfile->mCarInfos[type].mNitroUpgradePoints / 10.0f)) * (float)NITRO_PER_LEVEL;
	progressBarNitro = new progressBar(0.29, 0.37, 0.3 * ((carFactory::getBaseNitro((CAR_MODEL)type) + 25.0f) / 50.0f), 0.04, 0.001f);
	progressBarNitro->setMax((carFactory::getBaseNitro((CAR_MODEL)type) + 25.0f));
	progressBarNitro->setValue((carFactory::getBaseNitro((CAR_MODEL)type) + upgradedNitro));
	engine::getInstance()->mGuiManager->addComponent(progressBarNitro);

	buttonUpgrade = createButton(0.12f, 2.8f, 0.82f, 0.28f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonUpgrade->mText = guiStrings::getString(23);
	buttonUpgrade->mClick = upgrade_click;


	std::stringstream sMaxSpeed;
	sMaxSpeed << (float)(carFactory::getBaseMaxSpeed((CAR_MODEL)type) + upgradedSpeed);
	sMaxSpeed << " km/h";

	labelMaxSpeedVal = new label(0.61, 0.16, sMaxSpeed.str());
	labelMaxSpeedVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelMaxSpeedVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelMaxSpeedVal);


	std::stringstream sAcc;
	sAcc << (float)(carFactory::getBaseAcceleration((CAR_MODEL)type) - upgradedAcc);
	sAcc << " s";

	labelAccelerationVal = new label(0.61, 0.23, sAcc.str());
	labelAccelerationVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccelerationVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelAccelerationVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelAccelerationVal);

	std::stringstream sHandling;
	sHandling << (float)(carFactory::getBaseHandling((CAR_MODEL)type) + upgradedHand);
	sHandling << " Gs";

	labelHandlingVal = new label(0.61, 0.3, sHandling.str());
	labelHandlingVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelHandlingVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelHandlingVal);

	std::stringstream sNitro;
	sNitro << (float)(carFactory::getBaseNitro((CAR_MODEL)type) + upgradedNitro);
	sNitro << " km/h";

	labelNitroVal = new label(0.61, 0.37, sNitro.str());
	labelNitroVal->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroVal->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelNitroVal->mFont = mSmallFont;
	engine::getInstance()->mGuiManager->addComponent(labelNitroVal);

	std::stringstream sunldist;
	sunldist << app->mProfile->mCarInfos[ind].mGemPrice;
	

	labelCarGemPrice = new label(0.47, 0.43, sunldist.str());
	labelCarGemPrice->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCarGemPrice->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelCarGemPrice->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelCarGemPrice);


	imageCarGemPrice = createImage(0.08, 1.0, 0.525, 0.465, 0.02, "assets/gui/images/gem.png");
	

	disable();
}

void garageMenu::onLanguageChanged()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	buttonPurchase->mText = guiStrings::getString(18);
	labelMaxSpeed->mText = guiStrings::getString(19);
	labelAcceleration->mText = guiStrings::getString(20);
	labelHandling->mText = guiStrings::getString(21);
	labelNitro->mText = guiStrings::getString(22);
	buttonUpgrade->mText = guiStrings::getString(23);
	buttonPurchaseGem->mText = guiStrings::getString(24);


}


void garageMenu::enable()
{
	if (!mEnabled)
	{
		getInfoFromProfile();

		updateCarInfo();

		mEnabled = true;

		tapButtonColor->mVisible = true;
		tapButtonDriving->mVisible = true;
		tapButtonPlate->mVisible = true;
		tapButtonLamp->mVisible = true;
		buttonNextCar->mVisible = true;
		buttonPreviousCar->mVisible = true;
		buttonBack->mVisible = true;
		buttonSnapShot->mVisible = true;
		labelCarInfo->mVisible = true;
		labelCarPrice->mVisible = true;
		imageCarPrice->mVisible = true;

		labelGold->mVisible = true;
		imageGold->mVisible = true;
		buttonPurchase->mVisible = true;

		labelGem->mVisible = true;
		imageGem->mVisible = true;
		buttonPurchaseGem->mVisible = true;

		tapButtonDriving->mTapped = true;
		driving_Tapped();

		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		int ind = app->mProfile->mActiveCar;
		if (app->mProfile->mCarInfos[ind].mLocked == 1)
		{
			buttonUnlockCar->mVisible = true;
			if (app->mProfile->mCarInfos[ind].mGemPrice > 0)
			{
				labelCarGemPrice->mVisible = true;
				imageCarGemPrice->mVisible = true;
			}
			
		}
		else
		{
			buttonUnlockCar->mVisible = false;
			labelCarGemPrice->mVisible = false;
			imageCarGemPrice->mVisible = false;
		}

		buttonPreviousCar->mEnabled = true;
		buttonNextCar->mEnabled = true;

		int order = app->mProfile->getCarOrder(app->mProfile->mActiveCar);
		if (order == 0)
			buttonPreviousCar->mEnabled = false;
		if (order == (int)MAX_MODEL_NUMBER - 1)
			buttonNextCar->mEnabled = false;
	}
}

void garageMenu::disable()
{
	if (mEnabled)
	{
		mEnabled = false;

		tapButtonColor->mVisible = false;
		labelCarGemPrice->mVisible = false;
		imageCarGemPrice->mVisible = false;
		tapButtonDriving->mVisible = false;
		tapButtonPlate->mVisible = false;
		tapButtonLamp->mVisible = false;
		buttonNextCar->mVisible = false;
		buttonPreviousCar->mVisible = false;
		buttonBack->mVisible = false;
		buttonSnapShot->mVisible = false;
		labelCarInfo->mVisible = false;
		labelCarPrice->mVisible = false;
		buttonUnlockCar->mVisible = false;
		imageCarPrice->mVisible = false;

		labelGold->mVisible = false;
		imageGold->mVisible = false;
		buttonPurchase->mVisible = false;

		labelGem->mVisible = false;
		imageGem->mVisible = false;
		buttonPurchaseGem->mVisible = false;

		colorDisable();
		plateDisable();
		drivingDisable();
		
	}
}

void garageMenu::back()
{
	garageBack_click();
}


