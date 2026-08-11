
#include "scoreCalculater.h"
#include "UltimateRaceApp.h"
#include "careerFactory.h"


int scoreCalculater::getTotalGoldScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int totalGold = 0;

	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE ||
		app->mGameModeManager->getGameMode() == RANDOM_RACE_MODE || 
		(app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && 
		(currentLevel.mChallengeType == ChallengeType_CLASSIC || currentLevel.mChallengeType == ChallengeType_DUEL || currentLevel.mChallengeType == ChallengeType_ELIMINATION || currentLevel.mChallengeType == ChallengeType_CHAOS)))
	{
		totalGold += getPlacementScore();
	}
	if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_TUTORIAL)
	{
		totalGold += getTutorialScore();
	}
	if (app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
	{
		totalGold += getTimeLapScore();
	}

	totalGold += getDriftScore();

	totalGold += getKnockOutScore();

	totalGold += getNearMissScore();

	totalGold += getPerfectrunScore();

	

	return totalGold;
}

int scoreCalculater::getTotalGemScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	return app->mGameModeManager->mGemsCollected;

}

int scoreCalculater::getTotalMedalScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int medals = 0;

	if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE)
	{
		if (app->mGameModeManager->mRaceCompleted)
		{

			if (app->mGameModeManager->mCompleteOrder == 1)
			{
				if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_DUEL)
				{
					medals = 1;
				}
				
				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				{
					medals = 2;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				{
					medals = 3;
				}
			}

			else if (app->mGameModeManager->mCompleteOrder == 2)
			{

				if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				{
					medals = 1;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				{
					medals = 2;
				}
			}


			else if (app->mGameModeManager->mCompleteOrder == 3)
			{

				if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				{
					medals = 1;
				}
			}
		}
	}
	
	return medals;

}


int scoreCalculater::getTutorialScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int tutGold = 0;

	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	if (currentLevel.mChallengeType == ChallengeType_TUTORIAL && app->mGameModeManager->getGameMode() == CAREER_RACE_MODE)
	{
		if (app->mGameModeManager->mCompleteOrder == 1)
		{
			tutGold = 100;	
		}
	}

	return tutGold;

}

int scoreCalculater::getTimeLapScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int timeGold = 0;

	int achivement = app->mCurrentCareerLevel / 20;
	if (achivement > 4)
		achivement = 4;

	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	if (currentLevel.mChallengeType == ChallengeType_AGAINST_TIME && app->mGameModeManager->getGameMode() == CAREER_RACE_MODE)
	{
		if (app->mGameModeManager->mCompleteOrder == 1)
		{
			timeGold = 500;	
		}
	}

	timeGold = timeGold + (timeGold * achivement) / 4;

	return timeGold;

}

int scoreCalculater::getPlacementScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	int placeGold = 0;

	gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);

	int achivement = app->mCurrentCareerLevel / 20;
	if (achivement > 4)
		achivement = 4;

	if (app->mGameModeManager->getGameMode() == RANDOM_RACE_MODE)
	{
		achivement = app->mProfile->mUnlockedCareerLevel / 20;
		if (achivement > 4)
			achivement = 4;
	}
	

	if (app->mGameModeManager->getGameMode() == ONLINE_RACE_MODE)
	{
		if (app->mGameModeManager->mRaceCompleted)
		{

			if (app->mGameModeManager->mCompleteOrder == 1)
			{
				if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_DUEL)
				{
					placeGold = 750;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				{
					placeGold = 1000;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				{
					placeGold = 1250;
				}
			}

			else if (app->mGameModeManager->mCompleteOrder == 2)
			{

				if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_DUEL)
				{
					placeGold = 100;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				{
					placeGold = 400;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				{
					placeGold = 500;
				}
			}


			else if (app->mGameModeManager->mCompleteOrder == 3)
			{
				if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CLASSIC)
				{
					placeGold = 200;
				}

				else if (app->mGameModeManager->mCurrentOnlineChallengeType == OnlineChallengeType_CHAOS)
				{
					placeGold = 250;
				}
			}

			else
			{
				placeGold = 100;				
			}
		}
	}
	

	else if (app->mGameModeManager->mRaceCompleted)
	{

		if (app->mGameModeManager->mCompleteOrder == 1)
		{
			placeGold = 500;	
		}
		else if (app->mGameModeManager->mCompleteOrder == 2)
		{
			placeGold = 300;
			if (app->mNumberOfRaceCars == 1 && currentLevel.mChallengeType == ChallengeType_DUEL && app->mGameModeManager->getGameMode() == CAREER_RACE_MODE)
				placeGold = 100;
		}
		else if (app->mGameModeManager->mCompleteOrder == 3)
			placeGold = 200;
		else
			placeGold = 100;

		if (app->mGameModeManager->mCompleteOrder == -1)
			placeGold = 0;


		if (currentLevel.mChallengeType == ChallengeType_ELIMINATION && app->mGameModeManager->getGameMode() == CAREER_RACE_MODE && app->mGameModeManager->mCompleteOrder > 1)
		{
			if (app->mGameModeManager->mUserFinishedLapCount == 1)
			{
				placeGold = 100;
			}
			else if (app->mGameModeManager->mUserFinishedLapCount == 2)
			{
				placeGold = 200;
			}
			else if (app->mGameModeManager->mUserFinishedLapCount == 3)
			{
				placeGold = 300;
			}

		}

		placeGold = placeGold + (placeGold * achivement) / 4;
		

	}
	
	return placeGold;
}

int scoreCalculater::getDriftScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	return app->mGameModeManager->mTotalDriftLenght / 10;
}

int scoreCalculater::getKnockOutScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	return app->mGameModeManager->mKnockOutCount * 25;
}



int scoreCalculater::getNearMissScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	return app->mGameModeManager->mNearMissCount * 10;
}

int scoreCalculater::getPerfectrunScore()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	return app->mGameModeManager->mPerfectRunCount * 50;
}

