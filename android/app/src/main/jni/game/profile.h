#pragma once

#include "../msA/Engine/engine.h"
#include "actor/car.h"
#include <string>


class carInfo
{
public:
	int mColorIndices[8];

	int mUnlockedNeonColors[8];
	int mUnlockedColors[8];
	
	int mSelectedColorIndex;
	int mSelectedNeonColorIndex;

	int mLocked;
	int mPrice;
	int mIndex;
	int mOrder;

	int mGemPrice;

	std::string mModelName;
	std::string mPlateText;

	int mMaxSpeedUpgradePoints;
	int mAccelerationUpgradePoints;
	int mHandlingUpgradePoints;
	int mNitroUpgradePoints;

};

class profile
{
	
public:

	 
	profile();

	void saveProducts();

	bool loadProducts();

	void saveProfile();

	bool loadProfile();

	void saveBackupProfile();

	bool loadBackupProfile();

	void createProfile();

	void deleteProfile();

	bool isCarPerfect(int index);

	int getPerfectCarCount();

	void generateEmptyCarInfos();

	void calculateCarOrders();

	int getCarOrder(int index);

	int getCarIndex(int order);

	int getMostExpensiveCarIndex();

	int getCarPrice(int index);

private:

	void save(std::string fname);

	bool load(std::string fname);


	bool loadPrdct(std::string fname);

	void savePrdct(std::string fname);

public:

	// extended parameters

	std::string mLastPlayedDate;
	std::string mReservedS2;
	
	int mPlayedDayCount;
	int mRewardedDayCount;

	float mCalculatedFPS;
	float mReservedF2;
	 
	// extended parameters
	int mControlType;
	int mViewType;

	int mSensitivity;
	int mTotalRaceCount;

	int mRatedUs;


	
	std::string mProducts[32];

	std::string mDeviceId;
	std::string mCountry;
	std::string mLanguage;

	int mProVersion;
	int mFacebookLiked;
	int mChartInited;
	int mPurchaseCount;
	int mSound;
	int mGraphicsQuality;
	int mGold;
	int mGem;
	float mTotalDistanceTraveled;
	float mBestDriftDistance;
	float mBestLapTime;
	int mOnlineMedals;
	int mUnlockedCareerLevel;
	int mPlayedTutorial;

	carInfo mCarInfos[MAX_MODEL_NUMBER];

	carInfo mOrderedCarInfos[MAX_MODEL_NUMBER];

	int mActiveCar;
	int mUnlockedActiveCar;

	int mAchivementStatus[15];
};
