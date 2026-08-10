
#include "gameEndMenu.h"
#include "../UltimateRaceApp.h"
#include "../scoreCalculater.h"
#include "../careerFactory.h"
#include "../../msA/Util/profileRepository.h"
#include <sstream>



void gameEndBack_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameEndMenu* men = dynamic_cast<gameEndMenu*>(app->mGui->getMenu(gui::GameEndMenu));



	app->mProfile->mGold += scoreCalculater::getTotalGoldScore();
	app->mProfile->mGem += scoreCalculater::getTotalGemScore();
	app->mProfile->mOnlineMedals += scoreCalculater::getTotalMedalScore();
	app->mProfile->mTotalDistanceTraveled += app->mUserCar->getVehicle()->getDistanceTraveled();
	

	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	bool achivementIncreased = false;
	if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && app->mCurrentCareerLevel == app->mProfile->mUnlockedCareerLevel)
	{
		if ((app->mGameModeManager->mCompleteOrder == 1 && currentLevel.mChallengeType == ChallengeType_CLASSIC) ||
			(app->mGameModeManager->mCompleteOrder == 1 && currentLevel.mChallengeType == ChallengeType_DUEL)||
			(app->mGameModeManager->mCompleteOrder == 1 && currentLevel.mChallengeType == ChallengeType_ELIMINATION)||
			(app->mGameModeManager->mCompleteOrder == 1 && currentLevel.mChallengeType == ChallengeType_CHAOS)||
			(app->mGameModeManager->mCompleteOrder == 1 && currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
			)
		{
			app->mProfile->mUnlockedCareerLevel ++;
			if (app->mProfile->mUnlockedCareerLevel < 99)
				app->mCurrentCareerLevel ++;

			if ((app->mProfile->mUnlockedCareerLevel / 20) != ((app->mProfile->mUnlockedCareerLevel - 1) / 20))
			{
				achivementIncreased = true;
			}
			
		}
	}
	if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && app->mGameModeManager->mCompleteOrder == 1 && currentLevel.mChallengeType == ChallengeType_TUTORIAL)	
	{		
		app->mCurrentCareerLevel ++;
	}

	if (app->mGameModeManager->mRaceCompleted && app->mGameModeManager->mCompleteOrder == 1)
	{
		// ignore tutorial
		if (app->mGameModeManager->mCurrentGameMode != CAREER_RACE_MODE || currentLevel.mChallengeType != ChallengeType_TUTORIAL)
		{
			if (app->mGameModeManager->mCompleteTime < app->mProfile->mBestLapTime)
			{
				app->mProfile->mBestLapTime = app->mGameModeManager->mCompleteTime;
			}
		}
	}
	

	// total race
	app->mProfile->mTotalRaceCount ++;


	// update achivements
	{
   
        
        if (app->mProfile->mBestDriftDistance >= 100.0f && app->mProfile->mAchivementStatus[5] == 0)
        {
            app->mProfile->mAchivementStatus[5] = 1;
        }
        if (app->mProfile->mBestDriftDistance >= 250.0f && app->mProfile->mAchivementStatus[6] == 0)
        {
            app->mProfile->mAchivementStatus[6] = 1;
        }
        if (app->mGameModeManager->mCompleteTime <= 90.0f && app->mProfile->mAchivementStatus[7] == 0)
		{
			app->mProfile->mAchivementStatus[7] = 1;
		}
		if (app->mGameModeManager->mCompleteTime <= 80.0f && app->mProfile->mAchivementStatus[8] == 0)
		{
			app->mProfile->mAchivementStatus[8] = 1;
		}
		if (app->mProfile->mTotalDistanceTraveled >= 100.0f && app->mProfile->mAchivementStatus[9] == 0)
		{
			app->mProfile->mAchivementStatus[9] = 1;
		}
		if (app->mProfile->mTotalDistanceTraveled >= 250.0f && app->mProfile->mAchivementStatus[10] == 0)
		{
			app->mProfile->mAchivementStatus[10] = 1;
		}
        if (app->mProfile->getPerfectCarCount() >= 1 && app->mProfile->mAchivementStatus[11] == 0)
        {
            app->mProfile->mAchivementStatus[11] = 1;
        }
        if (app->mProfile->getPerfectCarCount() >= 3 && app->mProfile->mAchivementStatus[12] == 0)
        {
            app->mProfile->mAchivementStatus[12] = 1;
        }
		if (app->mProfile->mOnlineMedals >= 10 && app->mProfile->mAchivementStatus[13] == 0)
		{
			app->mProfile->mAchivementStatus[13] = 1;
		}
		if (app->mProfile->mOnlineMedals >= 25 && app->mProfile->mAchivementStatus[14] == 0)
		{
			app->mProfile->mAchivementStatus[14] = 1;
		}


        
        for (int i = 5; i < 15; i++)
		{
			if (app->mProfile->mAchivementStatus[i] == 1)
			{
				app->reqCheckAchivements = 1;
			}			
		}
		
		
	}

	app->mProfile->saveProfile();

	app->reqBanner = 2;

	if (achivementIncreased)
	{
		app->mGui->setMenu(gui::AchivementCompletedMenu);
	}
	else
	{
		app->mGui->setMenu(gui::GarageMenu);

		app->showInterAdsIfCorrect(0);
	}

}

void updateGameEndComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	gameEndMenu* men = dynamic_cast<gameEndMenu*>(app->mGui->getMenu(gui::GameEndMenu));


	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	// placement
	if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE ||
		app->mGameModeManager->getGameMode() == RANDOM_RACE_MODE || 
		(app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && 
		(currentLevel.mChallengeType == ChallengeType_CLASSIC || currentLevel.mChallengeType == ChallengeType_DUEL || currentLevel.mChallengeType == ChallengeType_ELIMINATION  || currentLevel.mChallengeType == ChallengeType_CHAOS)))
	{
		men->labeldataheader1->mText = guiStrings::getString(39);

		std::stringstream ss;
		ss <<  scoreCalculater::getPlacementScore();

		men->labeldata1->mText = ss.str();

		std::stringstream ssp;
		if (app->mGameModeManager->mCompleteOrder >= 1 && app->mGameModeManager->mCompleteOrder <= 8)
		{
			ssp << app->mGameModeManager->mCompleteOrder;
		}
		else
		{
			ssp << "-";
		}
		
		men->buttonCup->mText = ssp.str();
	}
	else if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
	{
		men->labeldataheader1->mText = guiStrings::getString(102);

		std::stringstream ss;
		ss <<  scoreCalculater::getTutorialScore();

		men->labeldata1->mText = ss.str();
	}
	else if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
	{
		men->labeldataheader1->mText = guiStrings::getString(110);

		std::stringstream ss;
		ss <<  scoreCalculater::getTimeLapScore();

		men->labeldata1->mText = ss.str();
	}
	


	// drift
	{

		std::stringstream ss;
		ss <<  scoreCalculater::getDriftScore();

		men->labeldata2->mText = ss.str();
	}

	// near miss
	{
		std::stringstream ss;
		ss <<  scoreCalculater::getNearMissScore();

		men->labeldata3->mText = ss.str();
	}

	// perfect run
	{
		std::stringstream ss;
		ss <<  scoreCalculater::getPerfectrunScore();

		men->labeldata4->mText = ss.str();
	}
	//knock out
	{
		std::stringstream ss;
		ss <<  scoreCalculater::getKnockOutScore();

		men->labeldata6->mText = ss.str();
	}

	
	// gems
	{

		std::stringstream ss;
		if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE)
		{
			ss <<  scoreCalculater::getTotalMedalScore();
			men->labeldataheader5->mText = guiStrings::getString(119);
		}
		else
		{
			ss <<  scoreCalculater::getTotalGemScore();
			men->labeldataheader5->mText = guiStrings::getString(42);
		}

		men->labeldata5->mText = ss.str();
	}

	{
		std::stringstream ss;
		ss <<  scoreCalculater::getTotalGoldScore();
		men->labelGold->mText = ss.str();

	}
	{
		std::stringstream ss;
		if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE)
		{
			ss <<  scoreCalculater::getTotalMedalScore();
		}
		else
		{
			ss <<  scoreCalculater::getTotalGemScore();
		}
		
		men->labelGem->mText = ss.str();

	}

}



gameEndMenu::gameEndMenu(int w, int h):
baseMenu(w, h)
{

}


void rateus_click()
{
	engine::getInstance()->mSoundManager->playSound(0);

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	gameEndBack_click();

	app->mProfile->mRatedUs += 1.0;
	app->mProfile->saveProfile();

	app->reqRateUs = 1;
}

void gameEndMenu::createComponents()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	labelGold = new label(0.7, 0.88, "0");
	labelGold->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGold->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGold);

	imageGold = createImage(0.08, 1.0, 0.65, 0.92, 0.02, "assets/gui/images/gold.png");

	labelGem = new label(0.55, 0.88, "0");
	labelGem->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labelGem->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labelGem);

	imageGem = createImage(0.08, 1.0, 0.51, 0.92, 0.02, "assets/gui/images/gem.png");
	imageMedal = createImage(0.08, 1.0, 0.52, 0.93, 0.02, "assets/gui/images/medal.png");

	buttonBack = createButton(0.12f, 3.0f, /*0.34f*/0.85f, 0.92f, 0.07f,  "assets/gui/images/squareblue.png", "assets/gui/images/squaredown.png");
	buttonBack->mText = guiStrings::getString(24);
	buttonBack->setTextColor(0.6, 0.8, 1.2, mTextColor[3]);
	buttonBack->setDownTextColor(0.8, 1.0, 1.4, mDownTextColor[3]);

	buttonBack->mClick = gameEndBack_click;

	/*buttonRateUs = createButton(0.12f, 3.0f, 0.24f, 0.8f, 0.07f,  "assets/gui/images/square.png", "assets/gui/images/squaredown.png");
	buttonRateUs->mText = guiStrings::getString(87);
	buttonRateUs->mClick = rateus_click;*/

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	float adveroffset = 0.1f;

	labeldataheader1= new label(0.15, 0.1 + adveroffset, guiStrings::getString(39));


	labeldataheader1->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader1->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader1->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader1);

	labeldata1 = new label(0.7, 0.1 + adveroffset, "0");
	labeldata1->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata1->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata1->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata1);

	imagedata1 = createImage(0.08, 1.0, 0.65, 0.14 + adveroffset, 0.02, "assets/gui/images/gold.png");

	buttonCup = createButton(0.22f, 1.0f, 0.83f, 0.12f + adveroffset, 0.02f,  "assets/gui/images/cup.png", "assets/gui/images/cup.png");
	buttonCup->setTextColor(1.0, 1.0, 1.0, 1.0);
	buttonCup->setDownTextColor(1.0, 1.0, 1.0, 1.0);
	buttonCup->mText = "2";
	buttonCup->mClick = NULL;
	

	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader2= new label(0.15, 0.21 + adveroffset, guiStrings::getString(40));
	labeldataheader2->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader2->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader2->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader2);

	labeldata2 = new label(0.7, 0.21 + adveroffset, "0");
	labeldata2->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata2->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata2->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata2);

	imagedata2 = createImage(0.08, 1.0, 0.65, 0.25 + adveroffset, 0.02, "assets/gui/images/gold.png");


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader3= new label(0.15, 0.32 + adveroffset, guiStrings::getString(37));
	labeldataheader3->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader3->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader3->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader3);

	labeldata3 = new label(0.7, 0.32 + adveroffset, "0");
	labeldata3->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata3->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata3->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata3);

	imagedata3 = createImage(0.08, 1.0, 0.65, 0.36 + adveroffset, 0.02, "assets/gui/images/gold.png");


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader4= new label(0.15, 0.43 + adveroffset, guiStrings::getString(38));
	labeldataheader4->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader4->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader4->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader4);

	labeldata4 = new label(0.7, 0.43 + adveroffset, "0");
	labeldata4->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata4->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata4->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata4);

	imagedata4 = createImage(0.08, 1.0, 0.65, 0.47 + adveroffset, 0.02, "assets/gui/images/gold.png");


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader6= new label(0.15, 0.54 + adveroffset, guiStrings::getString(132));
	labeldataheader6->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader6->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader6->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader6);

	labeldata6 = new label(0.7, 0.54 + adveroffset, "0");
	labeldata6->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata6->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata6->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata6);

	imagedata6 = createImage(0.08, 1.0, 0.65, 0.58 + adveroffset, 0.02, "assets/gui/images/gold.png");


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	labeldataheader5= new label(0.15, 0.65 + adveroffset, guiStrings::getString(42));
	labeldataheader5->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader5->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldataheader5->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldataheader5);

	labeldata5 = new label(0.55, 0.65 + adveroffset, "0");
	labeldata5->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata5->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	labeldata5->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(labeldata5);

	imagedata5 = createImage(0.08, 1.0, 0.51, 0.69 + adveroffset, 0.02, "assets/gui/images/gem.png");
	imagedata5_2 = createImage(0.08, 1.0, 0.52, 0.70 + adveroffset, 0.02, "assets/gui/images/medal.png");


	//////////////////////////////////////////////////////////////////////////////////////////////////////////////
	disable();
}

void gameEndMenu::onLanguageChanged()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	buttonBack->mText = guiStrings::getString(24);

	if (app->mGameModeManager->getGameMode() == RANDOM_RACE_MODE || app->mGameModeManager->getGameMode() == CAREER_RACE_MODE)
		labeldataheader1->mText = guiStrings::getString(39);
	else
		labeldataheader1->mText = guiStrings::getString(41);

	labeldataheader2->mText = guiStrings::getString(40);
	labeldataheader3->mText = guiStrings::getString(37);
	labeldataheader4->mText = guiStrings::getString(38);
	labeldataheader5->mText = guiStrings::getString(42);
	labeldataheader6->mText = guiStrings::getString(132);
	//buttonRateUs->mText = guiStrings::getString(87);
}

void gameEndMenu::enable()
{
	if (!mEnabled)
	{
		
		renderer::getInstance()->mBloomEnabled = true;

		updateGameEndComponents();
		mEnabled = true;
		labelGold->mVisible = true;
		imageGold->mVisible = true;
		labelGem->mVisible = true;
		imageGem->mVisible = true;
		buttonBack->mVisible = true;

		labeldataheader1->mVisible = true;
		labeldata1->mVisible = true;
		imagedata1->mVisible = true;
		labeldataheader2->mVisible = true;
		labeldata2->mVisible = true;
		imagedata2->mVisible = true;
		labeldataheader3->mVisible = true;
		labeldata3->mVisible = true;
		imagedata3->mVisible = true;
		labeldataheader4->mVisible = true;
		labeldata4->mVisible = true;
		imagedata4->mVisible = true;
		labeldataheader6->mVisible = true;
		labeldata6->mVisible = true;
		imagedata6->mVisible = true;
		labeldataheader5->mVisible = true;
		labeldata5->mVisible = true;
		imagedata5->mVisible = true;

		imageMedal->mVisible = true;		
		imagedata5_2->mVisible = true;
		buttonCup->mVisible = true;

		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

		app->reqBanner = 1;

		if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && (currentLevel.mChallengeType == ChallengeType_TUTORIAL ||  currentLevel.mChallengeType == ChallengeType_AGAINST_TIME))
		{
			buttonCup->mVisible = false;
		}
	

		
		if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE )
		{
			app->reqDisconnect = 1;
			app->mParticipantMode = UltimateRaceApp::ParticipantModeInvite;
		}

		
		if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{
			labeldataheader3->mVisible = false;
			labeldata3->mVisible = false;
			imagedata3->mVisible = false;
			labeldataheader4->mVisible = false;
			labeldata4->mVisible = false;
			imagedata4->mVisible = false;
			labeldataheader6->mVisible = false;
			labeldata6->mVisible = false;
			imagedata6->mVisible = false;
			labeldataheader5->mVisible = false;
			labeldata5->mVisible = false;
			imagedata5->mVisible = false;

			labelGem->mVisible = false;
			imageGem->mVisible = false;
		}

		if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE)
		{
			imagedata5->mVisible = false;
			imageGem->mVisible = false;			
		}
		else
		{
			imageMedal->mVisible = false;		
			imagedata5_2->mVisible = false;
		}
		
		/*if (app->mProfile->mRatedUs < 2.5)
		{
			buttonRateUs->mVisible = true;
		}
		else
		{
			buttonRateUs->mVisible = false;
		}*/


	}
}

void gameEndMenu::disable()
{
	if (mEnabled)
	{

		mEnabled = false;
		labelGold->mVisible = false;
		imageGold->mVisible = false;
		labelGem->mVisible = false;
		imageGem->mVisible = false;
		imageMedal->mVisible = false;
		buttonBack->mVisible = false;
		imagedata5_2->mVisible = false;

		labeldataheader1->mVisible = false;
		labeldata1->mVisible = false;
		imagedata1->mVisible = false;
		labeldataheader2->mVisible = false;
		labeldata2->mVisible = false;
		imagedata2->mVisible = false;
		labeldataheader3->mVisible = false;
		labeldata3->mVisible = false;
		imagedata3->mVisible = false;
		labeldataheader4->mVisible = false;
		labeldata4->mVisible = false;
		imagedata4->mVisible = false;
		labeldataheader6->mVisible = false;
		labeldata6->mVisible = false;
		imagedata6->mVisible = false;
		labeldataheader5->mVisible = false;
		labeldata5->mVisible = false;
		imagedata5->mVisible = false;
		//buttonRateUs->mVisible = false;
		buttonCup->mVisible = false;
	}
}

void gameEndMenu::back()
{
	gameEndBack_click();
}

