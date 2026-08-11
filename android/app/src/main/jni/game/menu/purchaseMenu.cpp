
#include "purchaseMenu.h"
#include "../UltimateRaceApp.h"
#include "../../msA/Util/profileRepository.h"




void purchaseBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->mGui->setMenu(gui::GarageMenu);

	app->mProfile->saveProfile();

}

void wv_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	purchaseMenu* men = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));

	profileRepository::setAdd3Ready(0);
	men->buttonWVideo->mEnabled = false;
	men->labelWVideo->mEnabled = false;
	men->labelWVideoVal->mEnabled = false;

	// todo where gold plus
    engine::getInstance()->mSoundManager->stopSound(2);
	app->reqWatchVideo = 1;

}

void like_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	purchaseMenu* men = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));

	if (men->mLikeReason == 0)
	{
        men->mLikeOperation = 1;
		app->reqLikeFace = 1;
	}
	else
	{
        men->mLikeOperation = 2;
		app->reqRateUs = 1;
	}
	
}

void gold1_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqGold1 = 1;
    
    /*purchaseMenu* men = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));
    men->buttonPurchaseGold1->mEnabled = false;
    men->labelPur1->mEnabled = false;
    men->labelPurVal1->mEnabled = false;*/
}

void gold2_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqGold2 = 1;
}

void gold3_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqGold3 = 1;
}

void gold4_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqGold4 = 1;
}

void gem1_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqGem1 = 1;
}

void gem2_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	app->reqGem2 = 1;
}


purchaseMenu::purchaseMenu(int w, int h):
baseMenu(w, h)
{
    mLikeOperation = -1;
}

void purchaseMenu::createComponents()
{

	buttonBack = createButton(0.15f, 1.0f, 0.08f, 0.1f, 0.07f,  "assets/gui/images/back.png", "assets/gui/images/backdown.png");
	buttonBack->mClick = purchaseBack_click;


	buttonPurchaseGold1 = createButton(0.3f, 1.0f, 0.2f, 0.65f, 0.11f,  "assets/gui/images/pur1.png", "assets/gui/images/pur1down.png");
	buttonPurchaseGold1->mDisabledTextureName = "assets/gui/images/pur1disabled.png";
	buttonPurchaseGold1->mClick = gold1_click;

	labelPur1 = createLabel(mSmallFont, 0.2, 0.58, guiStrings::getString(77), true);
	labelPurVal1 = createLabel(mSmallFont, 0.2, 0.72, "50000", true);

	buttonPurchaseGold2 = createButton(0.3f, 1.0f, 0.4f, 0.65f, 0.11f,  "assets/gui/images/pur1.png", "assets/gui/images/pur1down.png");
	buttonPurchaseGold2->mDisabledTextureName = "assets/gui/images/pur1disabled.png";
	buttonPurchaseGold2->mClick = gold2_click;

	labelPur2 = createLabel(mSmallFont, 0.4, 0.58, guiStrings::getString(77), true);
	labelPurVal2 = createLabel(mSmallFont, 0.4, 0.72, "100000", true);

	buttonPurchaseGold3 = createButton(0.3f, 1.0f, 0.6f, 0.65f, 0.11f,  "assets/gui/images/pur1.png", "assets/gui/images/pur1down.png");
	buttonPurchaseGold3->mDisabledTextureName = "assets/gui/images/pur1disabled.png";
	buttonPurchaseGold3->mClick = gold3_click;

	labelPur3 = createLabel(mSmallFont, 0.6, 0.58, guiStrings::getString(77), true);
	labelPurVal3 = createLabel(mSmallFont, 0.6, 0.72, "250000", true);


	buttonPurchaseGold4 = createButton(0.3f, 1.0f, 0.8f, 0.65f, 0.11f,  "assets/gui/images/pur1.png", "assets/gui/images/pur1down.png");
	buttonPurchaseGold4->mDisabledTextureName = "assets/gui/images/pur1disabled.png";
	buttonPurchaseGold4->mClick = gold4_click;

	labelPur4 = createLabel(mSmallFont, 0.8, 0.58, guiStrings::getString(77), true);
	labelPurVal4 = createLabel(mSmallFont, 0.8, 0.72, "750000", true);

	buttonPurchaseGem1 = createButton(0.3f, 1.0f, 0.6f, 0.3f, 0.11f,  "assets/gui/images/pur2.png", "assets/gui/images/pur2down.png");
	buttonPurchaseGem1->mDisabledTextureName = "assets/gui/images/pur2disabled.png";
	buttonPurchaseGem1->mClick = gem1_click;

	labelPur5 = createLabel(mSmallFont, 0.6, 0.23, guiStrings::getString(77), true);
	labelPurVal5 = createLabel(mSmallFont, 0.6, 0.37, "25", true);

	buttonPurchaseGem2 = createButton(0.3f, 1.0f, 0.8f, 0.3f, 0.11f,  "assets/gui/images/pur2.png", "assets/gui/images/pur2down.png");
	buttonPurchaseGem2->mDisabledTextureName = "assets/gui/images/pur2disabled.png";
	buttonPurchaseGem2->mClick = gem2_click;

	labelPur6 = createLabel(mSmallFont, 0.8, 0.23, guiStrings::getString(77), true);
	labelPurVal6 = createLabel(mSmallFont, 0.8, 0.37, "50", true);

	buttonFlike = createButton(0.3f, 1.0f, 0.2f, 0.3f, 0.11f,  "assets/gui/images/flike.png", "assets/gui/images/flikedown.png");
	buttonFlike->mDisabledTextureName = "assets/gui/images/flikedisabled.png";
	buttonFlike->mClick = like_click;

	labelFlike = createLabel(mSmallFont, 0.2, 0.23, guiStrings::getString(75), true);
	labelFlikeVal = createLabel(mSmallFont, 0.225, 0.37, "5000", true);

	labelFree1 = createLabel(mFont, 0.2, 0.15, guiStrings::getString(78));
	labelFree1->setDownTextColor(1.0, 1.0, 0.4, 1.0);
	labelFree1->setTextColor(1.0, 1.0, 0.4, 1.0);


	buttonWVideo = createButton(0.3f, 1.0f, 0.4f, 0.3f, 0.11f,  "assets/gui/images/wv.png", "assets/gui/images/wvdown.png");
	buttonWVideo->mDisabledTextureName = "assets/gui/images/wvdisabled.png";
	buttonWVideo->mClick = wv_click;

	labelWVideo = createLabel(mSmallFont, 0.4, 0.23, guiStrings::getString(76), true);
	labelWVideoVal = createLabel(mSmallFont, 0.425, 0.37, "500", true);

	labelFree2 = createLabel(mFont, 0.4, 0.15, guiStrings::getString(78));
	labelFree2->setDownTextColor(1.0, 1.0, 0.4, 1.0);
	labelFree2->setTextColor(1.0, 1.0, 0.4, 1.0);

	disable();
}

void purchaseMenu::onLanguageChanged()
{
	if (mLikeReason == 0)
		labelFlike->mText = guiStrings::getString(75);
	else
		labelFlike->mText = guiStrings::getString(87);

	float w, h;
	mSmallFont->getTextSize(labelFlike->mText, &w, &h);
	float x = 0.2 - (w /  (float)mWidth) * 0.5;
	labelFlike->mLeft = x;

	labelWVideo->mText = guiStrings::getString(76);
	refreshLabel(0.2f, labelFlike);
	refreshLabel(0.4f, labelWVideo);

	labelPur1->mText = guiStrings::getString(77);
	labelPur2->mText = guiStrings::getString(77);
	labelPur3->mText = guiStrings::getString(77);
	labelPur4->mText = guiStrings::getString(77);
	labelPur5->mText = guiStrings::getString(77);
	labelPur6->mText = guiStrings::getString(77);
	labelFree1->mText = guiStrings::getString(78);
	labelFree2->mText = guiStrings::getString(78);

	refreshLabel(0.2f, labelFree1);
	refreshLabel(0.4f, labelFree2);


}

void purchaseMenu::enable()
{
	if (!mEnabled)
	{
        mLikeOperation = -1;
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		mEnabled = true;
		buttonBack->mVisible = true;
		buttonPurchaseGold1->mVisible = true;
		buttonPurchaseGold2->mVisible = true;
		buttonPurchaseGold3->mVisible = true;
		buttonPurchaseGold4->mVisible = true;
		buttonPurchaseGem1->mVisible = true;
		buttonPurchaseGem2->mVisible = true;
		labelPur1->mVisible = true;
		labelPurVal1->mVisible = true;
		labelPur2->mVisible = true;
		labelPurVal2->mVisible = true;
		labelPur3->mVisible = true;
		labelPurVal3->mVisible = true;
		labelPur4->mVisible = true;
		labelPurVal4->mVisible = true;
		labelPur5->mVisible = true;
		labelPurVal5->mVisible = true;
		labelPur6->mVisible = true;
		labelPurVal6->mVisible = true;
		buttonFlike->mVisible = true;
		buttonWVideo->mVisible = true;
		labelFlike->mVisible = true;
		labelFlikeVal->mVisible = true;
		labelWVideo->mVisible = true;
		labelWVideoVal->mVisible = true;
		labelFree1->mVisible = true;
		labelFree2->mVisible = true;


		if (app->mProfile->mFacebookLiked == 0 && profileRepository::getMarketReady() == 1)
		{
			buttonFlike->mEnabled = true;
			labelFlike->mEnabled = true;
			labelFlikeVal->mEnabled = true;
			mLikeReason = 0;
			labelFlike->mText = guiStrings::getString(75);
		}
#ifdef IS_OSX
		else if(app->mProfile->mRatedUs == 0 && profileRepository::getMarketReady() == 1 && app->mProfile->mTotalRaceCount > 10)
#else 
		else if(app->mProfile->mRatedUs == 0 && profileRepository::getMarketReady() == 1)
#endif
		{
			buttonFlike->mEnabled = true;
			labelFlike->mEnabled = true;
			labelFlikeVal->mEnabled = true;
			mLikeReason = 1;
			labelFlike->mText = guiStrings::getString(87);
		}
		else
		{
			buttonFlike->mEnabled = false;
			labelFlike->mEnabled = false;
			labelFlikeVal->mEnabled = false;
			mLikeReason = 0;
			labelFlike->mText = guiStrings::getString(75);
		}


		

		float w, h;
		mSmallFont->getTextSize(labelFlike->mText, &w, &h);
		float x = 0.2 - (w /  (float)mWidth) * 0.5;
		labelFlike->mLeft = x;

		if (profileRepository::getAdd3Ready() == 0)
		{
			buttonWVideo->mEnabled = false;
			labelWVideo->mEnabled = false;
			labelWVideoVal->mEnabled = false;
		}
		else
		{
			buttonWVideo->mEnabled = true;
			labelWVideo->mEnabled = true;
			labelWVideoVal->mEnabled = true;
		}

		if (profileRepository::getMarketReady() == 0)
		{
			buttonPurchaseGold1->mEnabled = false;
			buttonPurchaseGold2->mEnabled = false;
			buttonPurchaseGold3->mEnabled = false;
			buttonPurchaseGold4->mEnabled = false;
			buttonPurchaseGem1->mEnabled = false;
			buttonPurchaseGem2->mEnabled = false;
			labelPur1->mEnabled = false;
			labelPurVal1->mEnabled = false;
			labelPur2->mEnabled = false;
			labelPurVal2->mEnabled = false;
			labelPur3->mEnabled = false;
			labelPurVal3->mEnabled = false;
			labelPur4->mEnabled = false;
			labelPurVal4->mEnabled = false;
			labelPur5->mEnabled = false;
			labelPurVal5->mEnabled = false;
			labelPur6->mEnabled = false;
			labelPurVal6->mEnabled = false;
		}
		else
		{
			buttonPurchaseGold1->mEnabled = true;
			buttonPurchaseGold2->mEnabled = true;
			buttonPurchaseGold3->mEnabled = true;
			buttonPurchaseGold4->mEnabled = true;
			buttonPurchaseGem1->mEnabled = true;
			buttonPurchaseGem2->mEnabled = true;
			labelPur1->mEnabled = true;
			labelPurVal1->mEnabled = true;
			labelPur2->mEnabled = true;
			labelPurVal2->mEnabled = true;
			labelPur3->mEnabled = true;
			labelPurVal3->mEnabled = true;
			labelPur4->mEnabled = true;
			labelPurVal4->mEnabled = true;
			labelPur5->mEnabled = true;
			labelPurVal5->mEnabled = true;
			labelPur6->mEnabled = true;
			labelPurVal6->mEnabled = true;
		}
	}
}

void purchaseMenu::disable()
{
	if (mEnabled)
	{
        mLikeOperation = -1;
		mEnabled = false;
		buttonBack->mVisible = false;
		buttonPurchaseGold1->mVisible = false;
		buttonPurchaseGold2->mVisible = false;
		buttonPurchaseGold3->mVisible = false;
		buttonPurchaseGold4->mVisible = false;
		buttonPurchaseGem1->mVisible = false;
		buttonPurchaseGem2->mVisible = false;
		labelPur1->mVisible = false;
		labelPurVal1->mVisible = false;
		labelPur2->mVisible = false;
		labelPurVal2->mVisible = false;
		labelPur3->mVisible = false;
		labelPurVal3->mVisible = false;
		labelPur4->mVisible = false;
		labelPurVal4->mVisible = false;
		labelPur5->mVisible = false;
		labelPurVal5->mVisible = false;
		labelPur6->mVisible = false;
		labelPurVal6->mVisible = false;
		buttonFlike->mVisible = false;
		buttonWVideo->mVisible = false;
		labelFlike->mVisible = false;
		labelFlikeVal->mVisible = false;
		labelWVideo->mVisible = false;
		labelWVideoVal->mVisible = false;
		labelFree1->mVisible = false;
		labelFree2->mVisible = false;

	}
}

void purchaseMenu::back()
{
	purchaseBack_click();
}


