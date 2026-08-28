#pragma once

#include "../msA/Engine/engine.h"
#include "gamelevel.h"
#include "actor/car.h"
#include "actor/Racecar.h"
#include "actor/trafficCar.h"
#include <vector>


#define CHEK_POINT_PART_COUNT 90

class poolMessage
{
public:
	float mTime;
	car* mCar;
	
	int mTrackIndex;
	int mLane;
	std::string mReason;
};

enum GameMode
{
	RANDOM_RACE_MODE			= 0,
	CAREER_RACE_MODE			= 1,	
	ONLINE_RACE_MODE			= 2,
	GAME_MODE_COUNT				= 3,

};

class gameMessage
{
public:
	gameMessage();
	std::string mMessage;
	float mTime;
	int mCount;
	int mMessageType;
};

class gameModeManager 
{
	
public:

	gameModeManager();

	void load();

	void update(float dt);
	
	void render();

	void setGameMode(GameMode mode);

	GameMode getGameMode();

	void prepareRace();

	void calculateOrders();

	bool isFrontOf(car* c1, car* c2);

	void setCrashView(bool val);

	bool getCrashView();

	void setKnockOutView(bool val);

	bool getKnockOutView();

	float mPhyPauseTimer;

	int mTimerCounter;

	image* createImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName, bool colored = false);

	void addGameMessage(std::string message, int mMesType  = -1, float timeMultiplier = 1.0f);

	void addPoolMessage(poolMessage message);

	vec2 calculateCarPosOnMinimap(vec3 pos);

	void prepareScreenShotRace();

	void prepareCareerRace();

	void prepareMultiplayerRace();

	void prepareRandomRace();

	void setRestartActive(bool val);

	bool isRestartActive();

	void startRace();

	float mRaceTimer;

	int mTutorialTimer;

	float mPreRaceTimer;


	int mLapTrackCount;

	int mCheckPointPart;
	float mTimeToReachCheckPoint;

	bool mGameEndViewEnabled;

	bool mOnlineGoldsGiven;

	

public:
	bool mRaceStarted;
	bool mRaceCompleted;
	int mCompleteOrder;
	float mCompleteTime;
	float mEleminationCompleteTimes[3];

	int mNearMissCount;
	int mKnockOutCount;
	int mPerfectRunCount;
	int mGemsCollected;
	float mDriftLenght;
	float mDriftStopTime;
	float mTotalDriftLenght;
	int mCheckPointCount;

	bool mWinnerAnnounced;
	float mWinnerAnnounceTimer;

	

	GameMode mCurrentGameMode;

	OnlineChallengeType mCurrentOnlineChallengeType;

	int mDayNight;
	int mCurrentTrackIndex;
	int mCurrentTrackDirection;

	int mUserFinishedLapCount;

	bool mTiltLeftEnabled;
	bool mTiltRightEnabled;
	bool mNitroEnabled;
	bool mBrakeEnabled;

	bool mTiltLeftOk;
	bool mTiltRightOk;
	bool mNitroOk;
	bool mBrakeOk;

	float mCrashViewTimer;
	float mKnockOutTimer;
private:
	

	gameLevel mCurrentLevel;

	bool mRestartActive;

	std::vector<int> getSelectableCars();
	std::vector<int> getSelectableColors();
	std::vector<int> getSelectableNeonColors();

	void loadRaceCars(gameLevel cl);
	
	void loadTrafficCars();

	void loadMultiPlayerCars();

	void addRaceAndTrafficCarsToPhy();

	void addUserCarToPhy();

	void setUserCarLimits();

	void setRaceAndTrafficCarLimits(gameLevel cl);

	void finalizeInit();
	

	std::vector<gameMessage> mGameMessages;

	std::vector<poolMessage> mCarsToPool;

	bool mNearMissDetected;
	bool mNearMissFailed;
	int mNearMissDetectIndex;
	int mNearMissFailIndex;
	float mNearMissFailDistance;




	float mPerfectRunTimer;

	int mAiNitroIndex;

	std::vector< car* > mCarOrders;



	image* imageRedEmpty;
	image* imageYellowEmpty;
	image* imageGreenEmpty;

	image* imageRed;
	image* imageYellow;
	image* imageGreen;

	image* imageWrongWay;
	image* imageTiltLeft;
	image* imageTiltRight;

	
	car* winnerCar;

	image* imageWinnerIcon;

	image* imageMinimap;

	image* imageCarPoint;

	bool mCrashViewEnabled;

	bool mKnockOutViewEnabled;



	

	float mGameEndViewTimer;

	

	float mTimeLeftTimer;


	std::vector<gameLevel> mCareerLevels;





};
