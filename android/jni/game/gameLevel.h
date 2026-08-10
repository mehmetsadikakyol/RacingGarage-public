#pragma once

#include "../msA/Engine/engine.h"
#include <vector>


 class raceCarInfo
 {
 public:

	 int mCarTypeIndex;

	 float mMaxSpeed;
	 float mAcceleration;
	 float mHandling;
	 float mMaxNitro;

	 vec4 mColor;
	 vec4 mNeonColor;
 };
 
 enum EnvironmentType
 {
	 EnvironmentType_DAY = 0,
	 EnvironmentType_NIGHT = 1,
 };

 enum SceneName
 {
	 SceneName_CHICAGO = 0,
	 SceneName_ROME = 1,
	 SceneName_LONDON = 2,
	 SceneName_SAHARA = 3,
	 SceneName_MAX_COUNT = 4,
 };

 enum TrackDirection
 {
	 TrackDirection_NORMAL = 0,
	 TrackDirection_REVERSE = 1,
 };

 enum ChallengeType
 {
	 ChallengeType_TUTORIAL = 0,
	 ChallengeType_CLASSIC = 1,
	 ChallengeType_DUEL = 2,
	 ChallengeType_ELIMINATION = 3,
	 ChallengeType_KNOCKDOWN = 4, // not implemented
	 ChallengeType_CHAOS = 5, 
	 ChallengeType_AGAINST_TIME = 6, 
	 ChallengeType_MAX_COUNT = 7,
 };

 enum OnlineChallengeType
 {
	 OnlineChallengeType_DUEL = 0,
	 OnlineChallengeType_CLASSIC = 1,
	 OnlineChallengeType_CHAOS = 2, 
	 OnlineChallengeType_MAX_COUNT = 3,
 };

class gameLevel
{
	
public:

	gameLevel();
	
	// 0 day, 1 night
	EnvironmentType mEnvironmentType;

	// 0 chicago, 1 rome, 2 london, 3 sahara
	SceneName mSceneName;

	// 0 true, 1 reserve
	TrackDirection mTrackDirection;

	// 0 tutorial, 1 classic, 2 duel, 3 elimination, 4 knockdown
	ChallengeType mChallengeType;

	std::vector<raceCarInfo> mRaceCars;
	
	int mNumberOfRaceCars;
	int mNumberOfTrafficCars;

	int mTimeGap;

};
