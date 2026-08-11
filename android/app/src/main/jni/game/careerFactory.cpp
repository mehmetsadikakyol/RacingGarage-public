
#include "careerFactory.h"
#include "carColors.h"


std::vector<gameLevel> gGameLevels;
#define MAX_CAREER_LEVELS 100

extern carColors* gcarColors;

void careerFactory::init()
{
	for (int c = 0;  c < 100; c ++)
	{
		gameLevel currentLevel;

		int r = rand() % 4;
		int r2 = rand() % 4;
		int r3 = rand() % 2;

		int baseSpeed = 220 + c * 2;
		int baseAcc = 4.2 - (float)c * 0.02;

		int achivement = c / 20;
		if (achivement > 4)
			achivement = 4;

		if ( c % 20 == 0)
		{
			if (c / 20 == 0)
				currentLevel.mChallengeType = ChallengeType_TUTORIAL;			
			else
				currentLevel.mChallengeType = ChallengeType_CLASSIC;
			

			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;	
			currentLevel.mSceneName = SceneName_SAHARA;
			
		}
		else if ( c % 20 == 1)
		{
			currentLevel.mSceneName = SceneName_ROME;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;					
		}
		else if ( c % 20 == 2)
		{
			currentLevel.mSceneName = SceneName_SAHARA;
			currentLevel.mChallengeType = ChallengeType_CHAOS;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 3)
		{
			currentLevel.mSceneName = SceneName_CHICAGO;
			currentLevel.mChallengeType = ChallengeType_DUEL;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 4)
		{
			currentLevel.mSceneName = SceneName_LONDON;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 5)
		{
			currentLevel.mSceneName = SceneName_ROME;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 6)
		{
			currentLevel.mSceneName = SceneName_SAHARA;
			currentLevel.mChallengeType = ChallengeType_ELIMINATION;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 7)
		{
			currentLevel.mSceneName = SceneName_CHICAGO;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 8)
		{
			currentLevel.mSceneName = SceneName_LONDON;
			currentLevel.mChallengeType = ChallengeType_DUEL;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 9)
		{
			currentLevel.mSceneName = SceneName_CHICAGO;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 10)
		{
			currentLevel.mSceneName = SceneName_ROME;
			currentLevel.mChallengeType = ChallengeType_CHAOS;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 11)
		{
			currentLevel.mSceneName = SceneName_SAHARA;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 12)
		{
			currentLevel.mSceneName = SceneName_ROME;
			currentLevel.mChallengeType = ChallengeType_DUEL;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 13)
		{
			currentLevel.mSceneName = SceneName_LONDON;
			currentLevel.mChallengeType = ChallengeType_AGAINST_TIME;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
			currentLevel.mTimeGap = 92 - achivement * 7;
		}
		else if ( c % 20 == 14)
		{
			currentLevel.mSceneName = SceneName_ROME;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 15)
		{
			currentLevel.mSceneName = SceneName_CHICAGO;
			currentLevel.mChallengeType = ChallengeType_ELIMINATION;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 16)
		{
			currentLevel.mSceneName = SceneName_LONDON;
			currentLevel.mChallengeType = ChallengeType_CHAOS;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 17)
		{
			currentLevel.mSceneName = SceneName_SAHARA;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}
		else if ( c % 20 == 18)
		{
			currentLevel.mSceneName = SceneName_LONDON;
			currentLevel.mChallengeType = ChallengeType_CLASSIC;
			currentLevel.mTrackDirection = TrackDirection_REVERSE;
			currentLevel.mEnvironmentType = EnvironmentType_NIGHT;
		}
		else if ( c % 20 == 19)
		{
			currentLevel.mSceneName = SceneName_CHICAGO;
			currentLevel.mChallengeType = ChallengeType_DUEL;
			currentLevel.mTrackDirection = TrackDirection_NORMAL;
			currentLevel.mEnvironmentType = EnvironmentType_DAY;
		}

		if (currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{
			currentLevel.mNumberOfRaceCars = 0;
			currentLevel.mNumberOfTrafficCars = 0;	
		}
		else if (currentLevel.mChallengeType == ChallengeType_CLASSIC)
		{
			currentLevel.mNumberOfRaceCars = 3;
			currentLevel.mNumberOfTrafficCars = 2;	
		}
		else if (currentLevel.mChallengeType == ChallengeType_DUEL)
		{
			currentLevel.mNumberOfRaceCars = 1;
			currentLevel.mNumberOfTrafficCars = 3;
		}
		else if (currentLevel.mChallengeType == ChallengeType_ELIMINATION)
		{
			currentLevel.mNumberOfRaceCars = 3;
			currentLevel.mNumberOfTrafficCars = 2;	
		}
		else if (currentLevel.mChallengeType == ChallengeType_CHAOS)
		{
			currentLevel.mNumberOfRaceCars = 7;
			currentLevel.mNumberOfTrafficCars = 1;	
		}
		else if (currentLevel.mChallengeType == ChallengeType_AGAINST_TIME)
		{
			currentLevel.mNumberOfRaceCars = 0;
			currentLevel.mNumberOfTrafficCars = 4;	
		}

		
		
		
		
		std::vector<int> cars;

		
		cars.push_back(1);
		
		cars.push_back(3);
		cars.push_back(4);
		cars.push_back(5);
		
		cars.push_back(7);
		cars.push_back(8);
		cars.push_back(9);
		cars.push_back(10);
		cars.push_back(11);
		cars.push_back(12);
		cars.push_back(13);
		cars.push_back(14);
		cars.push_back(15);
	
		if (achivement == 0)	
		{
			cars.push_back(0);
			cars.push_back(6);
			cars.push_back(16);
			cars.push_back(2);
		}
		if (achivement == 1)	
		{			
			cars.push_back(6);
			cars.push_back(16);
			cars.push_back(2);

			cars.push_back(11);
		}
		if (achivement == 2)	
		{		
			cars.push_back(16);
			cars.push_back(2);

			cars.push_back(11);
			cars.push_back(14);

		}
		if (achivement == 3)	
		{		
			cars.push_back(2);

			cars.push_back(11);
			cars.push_back(14);
			cars.push_back(1);
		}
		if (achivement == 4)	
		{
			cars.push_back(11);
			cars.push_back(14);
			cars.push_back(1);
			cars.push_back(9);
		}

		std::vector<int> colors;

		for (int rr = 0; rr < 25; rr++)
		{
			colors.push_back(rr);	
		}

		std::vector<int> neoncolors;

		for (int rr = 1; rr < 8; rr++)
		{
			neoncolors.push_back(rr);
		}

		for (int i = 0; i < currentLevel.mNumberOfRaceCars; i++)
		{
			raceCarInfo rci;
			
			int rin, in, r, g, b;
			rin = rand() % colors.size();
			in = colors[rin];
			colors.erase(colors.begin() + rin, colors.begin() + rin + 1);

			gcarColors->getColor(in, &r, &g, &b);
			vec4 col;
			col.x = (float)r / 16.0f;
			col.y = (float)g / 16.0f;
			col.z = (float)b / 16.0f;
			col.w = 0.4f;

			rin = rand() % cars.size();
			int type = cars[rin];
			cars.erase(cars.begin() + rin, cars.begin() + rin + 1);

			rin = rand() % neoncolors.size();
			in = neoncolors[rin];
			neoncolors.erase(neoncolors.begin() + rin, neoncolors.begin() + rin + 1);

			rci.mCarTypeIndex = type;
			rci.mColor = col;
			rci.mNeonColor = gcarColors->getNeonColor(in);

			float speedRan = rand() % 30 /*+ 10*/;
			speedRan /= 10.0f;



			float accRan = rand() % 50 + 10;
			accRan /= 10.0f;
			
			if (currentLevel.mChallengeType == ChallengeType_DUEL)
			{
				speedRan += 2.5f;
				accRan += 2.5f;
			}
			if (currentLevel.mChallengeType == ChallengeType_CHAOS)
			{
				speedRan -= 1.0f;
				accRan -= 1.0f;
			}

			float achivementf = achivement;
			

			speedRan += achivementf * 1.5;
			accRan += achivementf * 1.5;

			rci.mMaxSpeed = baseSpeed * ((100.0f + speedRan) / 100.0f);
			rci.mAcceleration = baseAcc * ((100.0f - accRan) / 100.0f);
			
			rci.mHandling = 1.0;
			rci.mMaxNitro = 20.0f + c / 10;

			currentLevel.mRaceCars.push_back(rci);
		}

		gGameLevels.push_back(currentLevel);
	}

}

gameLevel careerFactory::getLevel(int index)
{
	if (index < 0)
	{
		index = 0;
	}
	if (index > MAX_CAREER_LEVELS - 1)
	{
		index = MAX_CAREER_LEVELS - 1;
	}	
	
	return gGameLevels[index];
}
