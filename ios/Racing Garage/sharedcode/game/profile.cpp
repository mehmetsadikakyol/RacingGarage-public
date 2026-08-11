
#include "profile.h"
#include "UltimateRaceApp.h"
#include "../msA/Util/profileRepository.h"
#include "../msA/Util/fileReaderWriter.h"
#include "../msA/Util/glUtil.h"
#include <sstream>


int gProfileChunk = 4848;
int gPrdctChunk = 8624;
int gProfileExtChunk = 4849;

//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
profile::profile()
{
	generateEmptyCarInfos();


	for(int i = 0; i < 32; i++)
	{
		mProducts[i] = "E";
	}

	// extended parameters
	mControlType = 0;
	mViewType = 0;

	mSensitivity = 0;
	mTotalRaceCount = 0;

	mRatedUs = 0;

	mLastPlayedDate = "E";
	mReservedS2 = "E";
	mCalculatedFPS = 0.0f;
	mReservedF2 = 0.0f;
	mPlayedDayCount = 0;
	mRewardedDayCount = 0;
	
	// extended parameters
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::calculateCarOrders()
{

    for (int i = 0; i < (int)MAX_MODEL_NUMBER; i++)
    {
    	mOrderedCarInfos[i] = mCarInfos[i];
    }

    for (int i = 0; i < (int)MAX_MODEL_NUMBER - 1; i++)
    {
        for (int j = i + 1; j < (int)MAX_MODEL_NUMBER; j ++)
        {
        	if (mOrderedCarInfos[j].mOrder <  mOrderedCarInfos[i].mOrder)
        	{
        		carInfo temp = mOrderedCarInfos[i];
        		mOrderedCarInfos[i] = mOrderedCarInfos[j];
        		mOrderedCarInfos[j] = temp;
        	}
        }

    }

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profile::getCarOrder(int index)
{
	int retorder = -1;
    for (int i = 0; i < (int)MAX_MODEL_NUMBER; i++)
    {
        if (mOrderedCarInfos[i].mIndex == index)
        {
        	retorder = i;
        	break;
        }
    }
    return retorder;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profile::getCarIndex(int order)
{
	int retindex = -1;
    for (int i = 0; i < (int)MAX_MODEL_NUMBER; i++)
    {
        if (i ==  order)
        {
        	retindex = mOrderedCarInfos[i].mIndex;
        	break;
        }
    }
    return retindex;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::savePrdct(std::string fname)
{
	if (beginSave(fname, gPrdctChunk))
	{
		for (int i = 0; i < 32; i++)
		{
			saveString(mProducts[i]);
		}
		endSave();
	}
	else
	{
		LOGE("cannot open file to save products : %s", fname.c_str());
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadPrdct(std::string fname)
{
	if (beginLoad(fname, gPrdctChunk))
	{
		for(int i = 0; i < 32; i++)
		{
			mProducts[i] = loadString();
		}
		return true;
	}
	else
	{
		LOGE("cannot open Products file to load");
	}
	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::save(std::string fname)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	 if (beginSave(fname, gProfileChunk))
	 {
	    saveString(mDeviceId);
	    saveString(mCountry);
	    saveString(mLanguage);
	    saveInt(mProVersion);
	    saveInt(mFacebookLiked);
	    saveInt(mChartInited);
	    saveInt(mPurchaseCount);
		saveInt(mSound);
	    saveInt(mGraphicsQuality);
	    saveInt(mActiveCar);
	    saveInt(mUnlockedActiveCar);
	    saveInt(mGold);
	    saveInt(mGem);
		saveInt(mUnlockedCareerLevel);		
		saveInt(mPlayedTutorial);	
	    saveFloat(mTotalDistanceTraveled);
	    saveFloat(mBestDriftDistance);
		saveFloat(mBestLapTime);		
	    saveInt(mOnlineMedals);

		saveInt(mControlType);
		saveInt(mViewType);
		saveInt(mSensitivity);
		saveInt(mTotalRaceCount);
		saveInt(mRatedUs);
	
		saveInt(mPlayedDayCount);
		saveInt(mRewardedDayCount);
		saveFloat(mCalculatedFPS);
		saveFloat(mReservedF2);
		saveString(mLastPlayedDate);
		saveString(mReservedS2);

		for (int i = 0; i < 15; i++)
		{
			saveInt(mAchivementStatus[i]);			 
		}

	    int carCountToLoad = (int)MAX_MODEL_NUMBER;
	    saveInt(carCountToLoad);

	    for (int i = 0; i < carCountToLoad; i++)
	    {
	    	saveString(mCarInfos[i].mModelName);
	    	saveString(mCarInfos[i].mPlateText);
	    	saveInt(mCarInfos[i].mSelectedColorIndex);
			saveInt(mCarInfos[i].mSelectedNeonColorIndex);			
	    	saveInt(mCarInfos[i].mLocked);
	    	saveInt(mCarInfos[i].mIndex);
	    	saveInt(mCarInfos[i].mMaxSpeedUpgradePoints);
	    	saveInt(mCarInfos[i].mAccelerationUpgradePoints);
	    	saveInt(mCarInfos[i].mHandlingUpgradePoints);
	    	saveInt(mCarInfos[i].mNitroUpgradePoints);
			for (int j = 0; j < 8; j++)
			{
				saveInt(mCarInfos[i].mUnlockedNeonColors[j]);
				saveInt(mCarInfos[i].mUnlockedColors[j]);
			}
	    }


	    endSave();
	 }
	 else
	 {
		 LOGE("cannot open file to save profile : %s", fname.c_str());
	 }
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::load(std::string fname)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	if (beginLoad(fname, gProfileChunk))
	{
		mDeviceId = loadString();
		mCountry = loadString();
		mLanguage = loadString();
		mProVersion = loadInt();
		mFacebookLiked = loadInt();
		mChartInited = loadInt();
		mPurchaseCount = loadInt();
		mSound = loadInt();
		mGraphicsQuality = loadInt();
		mActiveCar = loadInt();
		mUnlockedActiveCar = loadInt();
		mGold = loadInt();
		mGem = loadInt();
		mUnlockedCareerLevel = loadInt();
		mPlayedTutorial = loadInt();
		mTotalDistanceTraveled = loadFloat();
		mBestDriftDistance = loadFloat();
		mBestLapTime = loadFloat();
		mOnlineMedals = loadInt();

		mControlType = loadInt();
		mViewType = loadInt();
		mSensitivity = loadInt();
		mTotalRaceCount = loadInt();
		mRatedUs = loadInt();

		mPlayedDayCount = loadInt();
		mRewardedDayCount = loadInt();
		mCalculatedFPS = loadFloat();
		mReservedF2 = loadFloat();
		mLastPlayedDate = loadString();
		mReservedS2 = loadString();

		for (int i = 0; i < 15; i++)
		{
			mAchivementStatus[i] = loadInt();			 
		}

		int carCountToLoad = loadInt();

		for (int i = 0; i < carCountToLoad; i++)
		{
			mCarInfos[i].mModelName = loadString();
			mCarInfos[i].mPlateText = loadString();
			mCarInfos[i].mSelectedColorIndex = loadInt();
			mCarInfos[i].mSelectedNeonColorIndex = loadInt();
			mCarInfos[i].mLocked = loadInt();
			mCarInfos[i].mIndex = loadInt();
			mCarInfos[i].mMaxSpeedUpgradePoints = loadInt();
			mCarInfos[i].mAccelerationUpgradePoints = loadInt();
			mCarInfos[i].mHandlingUpgradePoints = loadInt();
			mCarInfos[i].mNitroUpgradePoints = loadInt();
			for (int j = 0; j < 8; j++)
			{
				mCarInfos[i].mUnlockedNeonColors[j] = loadInt();
				mCarInfos[i].mUnlockedColors[j] = loadInt();
			}
		}


		endLoad();

		if (mCarInfos[mActiveCar].mLocked == 1)
			mActiveCar = mUnlockedActiveCar;

		if (mDeviceId.compare(profileRepository::getMobileId()) != 0)
		{
            // TODO after fix ios apple id
			//LOGE("Critical error incorrect device id");
			//return false;
		}
		return true;
	}
	else
	{
		LOGE("cannot open profile file to load");
	}
	return false;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profile::getMostExpensiveCarIndex()
{
	int retIndex = 0;
	int thePrice = getCarPrice(retIndex);

	for (int i = 1; i < MAX_MODEL_NUMBER; i++)
	{
		if (mCarInfos[i].mLocked == 0)
		{
			if (getCarPrice(i) > thePrice)
			{
				thePrice = getCarPrice(i);
				retIndex = i;
			}
		}
	}

	return retIndex;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::isCarPerfect(int index)
{

	if (mCarInfos[index].mMaxSpeedUpgradePoints == 100 &&
		mCarInfos[index].mAccelerationUpgradePoints == 100 &&
		mCarInfos[index].mHandlingUpgradePoints == 100 &&
		mCarInfos[index].mNitroUpgradePoints == 100)
		return true;

	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profile::getPerfectCarCount()
{
	int count = 0;
	for (int i = 0; i < MAX_MODEL_NUMBER; i++)
	{
		if (isCarPerfect(i) == true)
		{
			count ++;
		}
	}

	return count;

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int profile::getCarPrice(int index)
{
	int totalPrice = mCarInfos[index].mPrice;

	int len = mCarInfos[index].mMaxSpeedUpgradePoints / 10;
	if (len > 10)
		len = 10;
	for (int i = 0; i < len; i++)
	{
		float base = (mCarInfos[index].mPrice * 3.0) / 100.0f;
		float per = mCarInfos[index].mPrice / 100.0f;
		int price = base + per * (float)i;

		totalPrice += price;
	}
	if (mCarInfos[index].mMaxSpeedUpgradePoints > 100)
	{
		float points = mCarInfos[index].mMaxSpeedUpgradePoints - 100;

		float price = ((float)mCarInfos[index].mPrice * points) / 200.0f;
		totalPrice += price;
	}

	len = mCarInfos[index].mAccelerationUpgradePoints / 10;
	if (len > 10)
		len = 10;
	for (int i = 0; i < len; i++)
	{
		float base = (mCarInfos[index].mPrice * 3.0) / 100.0f;
		float per =mCarInfos[index].mPrice / 100.0f;
		int price = base + per * (float)i;

		totalPrice += price;
	}
	if (mCarInfos[index].mAccelerationUpgradePoints > 100)
	{
		float points = mCarInfos[index].mAccelerationUpgradePoints - 100;

		float price = ((float)mCarInfos[index].mPrice * points) / 200.0f;
		totalPrice += price;
	}

	len = mCarInfos[index].mHandlingUpgradePoints / 10;
	if (len > 10)
		len = 10;
	for (int i = 0; i < len; i++)
	{
		float base = (mCarInfos[index].mPrice * 3.0) / 100.0f;
		float per =mCarInfos[index].mPrice / 100.0f;
		int price = base + per * (float)i;

		totalPrice += price;
	}
	if (mCarInfos[index].mHandlingUpgradePoints > 100)
	{
		float points = mCarInfos[index].mHandlingUpgradePoints - 100;

		float price = ((float)mCarInfos[index].mPrice * points) / 200.0f;
		totalPrice += price;
	}

	len = mCarInfos[index].mNitroUpgradePoints / 10;
	if (len > 10)
		len = 10;
	for (int i = 0; i < len; i++)
	{
		float base = (mCarInfos[index].mPrice * 3.0) / 100.0f;
		float per =mCarInfos[index].mPrice / 100.0f;
		int price = base + per * (float)i;

		totalPrice += price;
	}
	if (mCarInfos[index].mNitroUpgradePoints > 100)
	{
		float points = mCarInfos[index].mNitroUpgradePoints - 100;

		float price = ((float)mCarInfos[index].mPrice * points) / 200.0f;
		totalPrice += price;
	}

	return totalPrice;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::generateEmptyCarInfos()
{
	for (int i = 0; i < MAX_MODEL_NUMBER; i++)
	{
		mCarInfos[i].mMaxSpeedUpgradePoints = 0;
		mCarInfos[i].mAccelerationUpgradePoints = 0;
		mCarInfos[i].mHandlingUpgradePoints = 0;
		mCarInfos[i].mNitroUpgradePoints = 0;

		for (int j = 0; j < 4; j++)
		{
			mCarInfos[i].mUnlockedNeonColors[j] = 1;
			mCarInfos[i].mUnlockedColors[j] = 1;
		}
		for (int j = 4; j < 8; j++)
		{
			if (i == 0 && j < 7)
			{
				mCarInfos[i].mUnlockedNeonColors[j] = 1;				
			}
			else
			{
				mCarInfos[i].mUnlockedNeonColors[j] = 0;
			}
			
			mCarInfos[i].mUnlockedColors[j] = 0;
		}

		mCarInfos[i].mPlateText = "GARAGE";

	}
	

	mCarInfos[LOTUS_EVORA_GX].mModelName = "Lotus Evora GX";	
	mCarInfos[LOTUS_EVORA_GX].mPrice = 5000;
	mCarInfos[LOTUS_EVORA_GX].mLocked = 0;
	mCarInfos[LOTUS_EVORA_GX].mIndex = (int)LOTUS_EVORA_GX;
	mCarInfos[LOTUS_EVORA_GX].mOrder = 10;
	mCarInfos[LOTUS_EVORA_GX].mSelectedColorIndex = 0;
	mCarInfos[LOTUS_EVORA_GX].mSelectedNeonColorIndex = 5;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[0] = 3;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[1] = 0;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[2] = 2;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[3] = 12;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[4] = 18;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[5] = 4;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[6] = 14;
	mCarInfos[LOTUS_EVORA_GX].mColorIndices[7] = 9;
	mCarInfos[LOTUS_EVORA_GX].mGemPrice = 0;
	

	mCarInfos[LA_FERRARI].mModelName = "La Ferrari";	
	mCarInfos[LA_FERRARI].mPrice = 310000;
	mCarInfos[LA_FERRARI].mLocked = 1;
	mCarInfos[LA_FERRARI].mIndex = (int)LA_FERRARI;
	mCarInfos[LA_FERRARI].mOrder = 160;
	mCarInfos[LA_FERRARI].mSelectedColorIndex = 0;
	mCarInfos[LA_FERRARI].mSelectedNeonColorIndex = 0;
	mCarInfos[LA_FERRARI].mColorIndices[0] = 0;
	mCarInfos[LA_FERRARI].mColorIndices[1] = 1;
	mCarInfos[LA_FERRARI].mColorIndices[2] = 17;
	mCarInfos[LA_FERRARI].mColorIndices[3] = 14;
	mCarInfos[LA_FERRARI].mColorIndices[4] = 12;
	mCarInfos[LA_FERRARI].mColorIndices[5] = 19;
	mCarInfos[LA_FERRARI].mColorIndices[6] = 18;
	mCarInfos[LA_FERRARI].mColorIndices[7] = 3;
	mCarInfos[LA_FERRARI].mGemPrice = 20;
	

	mCarInfos[JAGUAR_XKRS].mModelName = "Jaguar XKR-S";	
	mCarInfos[JAGUAR_XKRS].mPrice = 25000;
	mCarInfos[JAGUAR_XKRS].mLocked = 1;
	mCarInfos[JAGUAR_XKRS].mIndex = (int)JAGUAR_XKRS;
	mCarInfos[JAGUAR_XKRS].mOrder = 40;
	mCarInfos[JAGUAR_XKRS].mSelectedColorIndex = 0;
	mCarInfos[JAGUAR_XKRS].mSelectedNeonColorIndex = 0;
	mCarInfos[JAGUAR_XKRS].mColorIndices[0] = 4;
	mCarInfos[JAGUAR_XKRS].mColorIndices[1] = 23;
	mCarInfos[JAGUAR_XKRS].mColorIndices[2] = 24;
	mCarInfos[JAGUAR_XKRS].mColorIndices[3] = 3;
	mCarInfos[JAGUAR_XKRS].mColorIndices[4] = 10;
	mCarInfos[JAGUAR_XKRS].mColorIndices[5] = 11;
	mCarInfos[JAGUAR_XKRS].mColorIndices[6] = 8;
	mCarInfos[JAGUAR_XKRS].mColorIndices[7] = 17;
	mCarInfos[JAGUAR_XKRS].mGemPrice = 0;
	
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mModelName = "Aston Martin V12 Vantage";	
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mPrice = 35000;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mLocked = 1;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mIndex = (int)ASTON_MARTIN_V12_VANTAGE;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mOrder = 50;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mSelectedColorIndex = 0;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mSelectedNeonColorIndex = 0;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[0] = 21;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[1] = 17;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[2] = 15;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[3] = 22;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[4] = 8;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[5] = 14;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[6] = 0;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mColorIndices[7] = 3;
	mCarInfos[ASTON_MARTIN_V12_VANTAGE].mGemPrice = 0;

	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mModelName = "Lamborghini Murcielago";	
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mPrice = 200000;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mLocked = 1;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mIndex = (int)LAMBORGHINI_MURCIELAGO_LP670_4_SV;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mOrder = 130;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mSelectedColorIndex = 0;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mSelectedNeonColorIndex = 0;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[0] = 12;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[1] = 15;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[2] = 2;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[3] = 0;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[4] = 8;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[5] = 9;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[6] = 11;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mColorIndices[7] = 14;
	mCarInfos[LAMBORGHINI_MURCIELAGO_LP670_4_SV].mGemPrice = 5;
	
	mCarInfos[FORD_GT].mModelName = "Ford GT";	
	mCarInfos[FORD_GT].mPrice = 120000;
	mCarInfos[FORD_GT].mLocked = 1;
	mCarInfos[FORD_GT].mIndex = (int)FORD_GT;
	mCarInfos[FORD_GT].mOrder = 100;
	mCarInfos[FORD_GT].mSelectedColorIndex = 0;
	mCarInfos[FORD_GT].mSelectedNeonColorIndex = 0;
	mCarInfos[FORD_GT].mColorIndices[0] = 2;
	mCarInfos[FORD_GT].mColorIndices[1] = 4;
	mCarInfos[FORD_GT].mColorIndices[2] = 5;
	mCarInfos[FORD_GT].mColorIndices[3] = 9;
	mCarInfos[FORD_GT].mColorIndices[4] = 10;
	mCarInfos[FORD_GT].mColorIndices[5] = 12;
	mCarInfos[FORD_GT].mColorIndices[6] = 14;
	mCarInfos[FORD_GT].mColorIndices[7] = 3;
	mCarInfos[FORD_GT].mGemPrice = 0;
	
	mCarInfos[BMW_i8].mModelName = "BMW i8";	
	mCarInfos[BMW_i8].mPrice = 10000;
	mCarInfos[BMW_i8].mLocked = 1;
	mCarInfos[BMW_i8].mIndex = (int)BMW_i8;
	mCarInfos[BMW_i8].mOrder = 20;
	mCarInfos[BMW_i8].mSelectedColorIndex = 0;
	mCarInfos[BMW_i8].mSelectedNeonColorIndex = 0;
	mCarInfos[BMW_i8].mColorIndices[0] = 9;
	mCarInfos[BMW_i8].mColorIndices[1] = 19;
	mCarInfos[BMW_i8].mColorIndices[2] = 21;
	mCarInfos[BMW_i8].mColorIndices[3] = 22;
	mCarInfos[BMW_i8].mColorIndices[4] = 24;
	mCarInfos[BMW_i8].mColorIndices[5] = 8;
	mCarInfos[BMW_i8].mColorIndices[6] = 18;
	mCarInfos[BMW_i8].mColorIndices[7] = 4;
	mCarInfos[BMW_i8].mGemPrice = 0;

	mCarInfos[HENNESSEY_VENOM_GT].mModelName = "Hennessey Venom GT";	
	mCarInfos[HENNESSEY_VENOM_GT].mPrice = 375000;
	mCarInfos[HENNESSEY_VENOM_GT].mLocked = 1;
	mCarInfos[HENNESSEY_VENOM_GT].mIndex = (int)HENNESSEY_VENOM_GT;
	mCarInfos[HENNESSEY_VENOM_GT].mOrder = 170;
	mCarInfos[HENNESSEY_VENOM_GT].mSelectedColorIndex = 0;
	mCarInfos[HENNESSEY_VENOM_GT].mSelectedNeonColorIndex = 0;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[0] = 8;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[1] = 0;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[2] = 23;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[3] = 5;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[4] = 2;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[5] = 17;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[6] = 24;
	mCarInfos[HENNESSEY_VENOM_GT].mColorIndices[7] = 21;
	mCarInfos[HENNESSEY_VENOM_GT].mGemPrice = 25;
	
	mCarInfos[MERCEDES_SLR_MCLAREN].mModelName = "Mercedes SLR McLaren";	
	mCarInfos[MERCEDES_SLR_MCLAREN].mPrice = 170000;
	mCarInfos[MERCEDES_SLR_MCLAREN].mLocked = 1;
	mCarInfos[MERCEDES_SLR_MCLAREN].mIndex = (int)MERCEDES_SLR_MCLAREN;
	mCarInfos[MERCEDES_SLR_MCLAREN].mOrder = 120;
	mCarInfos[MERCEDES_SLR_MCLAREN].mSelectedColorIndex = 0;
	mCarInfos[MERCEDES_SLR_MCLAREN].mSelectedNeonColorIndex = 0;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[0] = 9;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[1] = 1;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[2] = 22;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[3] = 23;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[4] = 24;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[5] = 3;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[6] = 4;
	mCarInfos[MERCEDES_SLR_MCLAREN].mColorIndices[7] = 12;
	mCarInfos[MERCEDES_SLR_MCLAREN].mGemPrice = 3;
	
	mCarInfos[PORSCHE_CARRERA_GT].mModelName = "Porsche Carrera GT";	
	mCarInfos[PORSCHE_CARRERA_GT].mPrice = 80000;
	mCarInfos[PORSCHE_CARRERA_GT].mLocked = 1;
	mCarInfos[PORSCHE_CARRERA_GT].mIndex = (int)PORSCHE_CARRERA_GT;
	mCarInfos[PORSCHE_CARRERA_GT].mOrder = 80;
	mCarInfos[PORSCHE_CARRERA_GT].mSelectedColorIndex = 0;
	mCarInfos[PORSCHE_CARRERA_GT].mSelectedNeonColorIndex = 0;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[0] = 14;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[1] = 4;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[2] = 12;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[3] = 0;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[4] = 3;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[5] = 10;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[6] = 20;
	mCarInfos[PORSCHE_CARRERA_GT].mColorIndices[7] = 22;
	mCarInfos[PORSCHE_CARRERA_GT].mGemPrice = 0;

	mCarInfos[SRT_VIPER].mModelName = "Dodge SRT Viper";	
	mCarInfos[SRT_VIPER].mPrice = 100000;
	mCarInfos[SRT_VIPER].mLocked = 1;
	mCarInfos[SRT_VIPER].mIndex = (int)SRT_VIPER;
	mCarInfos[SRT_VIPER].mOrder = 90;
	mCarInfos[SRT_VIPER].mSelectedColorIndex = 0;
	mCarInfos[SRT_VIPER].mSelectedNeonColorIndex = 0;
	mCarInfos[SRT_VIPER].mColorIndices[0] = 13;
	mCarInfos[SRT_VIPER].mColorIndices[1] = 17;
	mCarInfos[SRT_VIPER].mColorIndices[2] = 21;
	mCarInfos[SRT_VIPER].mColorIndices[3] = 23;
	mCarInfos[SRT_VIPER].mColorIndices[4] = 8;
	mCarInfos[SRT_VIPER].mColorIndices[5] = 1;
	mCarInfos[SRT_VIPER].mColorIndices[6] = 12;
	mCarInfos[SRT_VIPER].mColorIndices[7] = 4;
	mCarInfos[SRT_VIPER].mGemPrice = 0;
	
	mCarInfos[MCLAREN_P1].mModelName = "McLaren P1";	
	mCarInfos[MCLAREN_P1].mPrice = 235000;
	mCarInfos[MCLAREN_P1].mLocked = 1;
	mCarInfos[MCLAREN_P1].mIndex = (int)MCLAREN_P1;
	mCarInfos[MCLAREN_P1].mOrder = 140;
	mCarInfos[MCLAREN_P1].mSelectedColorIndex = 0;
	mCarInfos[MCLAREN_P1].mSelectedNeonColorIndex = 0;
	mCarInfos[MCLAREN_P1].mColorIndices[0] = 19;
	mCarInfos[MCLAREN_P1].mColorIndices[1] = 12;
	mCarInfos[MCLAREN_P1].mColorIndices[2] = 13;
	mCarInfos[MCLAREN_P1].mColorIndices[3] = 16;
	mCarInfos[MCLAREN_P1].mColorIndices[4] = 17;
	mCarInfos[MCLAREN_P1].mColorIndices[5] = 8;
	mCarInfos[MCLAREN_P1].mColorIndices[6] = 20;
	mCarInfos[MCLAREN_P1].mColorIndices[7] = 23;
	mCarInfos[MCLAREN_P1].mGemPrice = 10;
	
	mCarInfos[FERRARI_F12_BERLINETTA].mModelName = "Ferrari F12 Berlinetta";	
	mCarInfos[FERRARI_F12_BERLINETTA].mPrice = 145000;
	mCarInfos[FERRARI_F12_BERLINETTA].mLocked = 1;
	mCarInfos[FERRARI_F12_BERLINETTA].mIndex = (int)FERRARI_F12_BERLINETTA;
	mCarInfos[FERRARI_F12_BERLINETTA].mOrder = 110;
	mCarInfos[FERRARI_F12_BERLINETTA].mSelectedColorIndex = 0;
	mCarInfos[FERRARI_F12_BERLINETTA].mSelectedNeonColorIndex = 0;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[0] = 0;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[1] = 18;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[2] = 23;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[3] = 3;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[4] = 4;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[5] = 7;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[6] = 9;
	mCarInfos[FERRARI_F12_BERLINETTA].mColorIndices[7] = 12;
	mCarInfos[FERRARI_F12_BERLINETTA].mGemPrice = 1;
	
	
	mCarInfos[CHEVROLET_CORVETTE_C7].mModelName = "Chevrolet Corvette C7";	
	mCarInfos[CHEVROLET_CORVETTE_C7].mPrice = 50000;
	mCarInfos[CHEVROLET_CORVETTE_C7].mLocked = 1;
	mCarInfos[CHEVROLET_CORVETTE_C7].mIndex = (int)CHEVROLET_CORVETTE_C7;
	mCarInfos[CHEVROLET_CORVETTE_C7].mOrder = 60;
	mCarInfos[CHEVROLET_CORVETTE_C7].mSelectedColorIndex = 0;
	mCarInfos[CHEVROLET_CORVETTE_C7].mSelectedNeonColorIndex = 0;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[0] = 24;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[1] = 10;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[2] = 12;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[3] = 13;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[4] = 15;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[5] = 0;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[6] = 2;
	mCarInfos[CHEVROLET_CORVETTE_C7].mColorIndices[7] = 9;
	mCarInfos[CHEVROLET_CORVETTE_C7].mGemPrice = 0;
	
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mModelName = "Lamborghini Aventador";	
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mPrice = 270000;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mLocked = 1;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mIndex = (int)LAMBORGHINI_AVENTADOR_LP700_4;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mOrder = 150;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mSelectedColorIndex = 0;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mSelectedNeonColorIndex = 0;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[0] = 11;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[1] = 12;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[2] = 9;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[3] = 21;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[4] = 22;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[5] = 23;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[6] = 15;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mColorIndices[7] = 3;
	mCarInfos[LAMBORGHINI_AVENTADOR_LP700_4].mGemPrice = 15;
	
	mCarInfos[FORD_MUSTANG].mModelName = "Ford Mustang";	
	mCarInfos[FORD_MUSTANG].mPrice = 65000;
	mCarInfos[FORD_MUSTANG].mLocked = 1;
	mCarInfos[FORD_MUSTANG].mIndex = (int)FORD_MUSTANG;
	mCarInfos[FORD_MUSTANG].mOrder = 70;
	mCarInfos[FORD_MUSTANG].mSelectedColorIndex = 0;
	mCarInfos[FORD_MUSTANG].mSelectedNeonColorIndex = 0;
	mCarInfos[FORD_MUSTANG].mColorIndices[0] = 15;
	mCarInfos[FORD_MUSTANG].mColorIndices[1] = 0;
	mCarInfos[FORD_MUSTANG].mColorIndices[2] = 12;
	mCarInfos[FORD_MUSTANG].mColorIndices[3] = 23;
	mCarInfos[FORD_MUSTANG].mColorIndices[4] = 21;
	mCarInfos[FORD_MUSTANG].mColorIndices[5] = 9;
	mCarInfos[FORD_MUSTANG].mColorIndices[6] = 6;
	mCarInfos[FORD_MUSTANG].mColorIndices[7] = 11;
	mCarInfos[FORD_MUSTANG].mGemPrice = 0;

	mCarInfos[RANGE_ROVER].mModelName = "Range Rover";	
	mCarInfos[RANGE_ROVER].mPrice = 15000;
	mCarInfos[RANGE_ROVER].mLocked = 1;
	mCarInfos[RANGE_ROVER].mIndex = (int)RANGE_ROVER;
	mCarInfos[RANGE_ROVER].mOrder = 30;
	mCarInfos[RANGE_ROVER].mSelectedColorIndex = 0;
	mCarInfos[RANGE_ROVER].mSelectedNeonColorIndex = 0;
	/*int gg = 2;
	mCarInfos[RANGE_ROVER].mColorIndices[0] = 0 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[1] = 1 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[2] = 2 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[3] = 3 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[4] = 4 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[5] = 5 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[6] = 6 + gg * 8;
	mCarInfos[RANGE_ROVER].mColorIndices[7] = 8 + gg * 8;*/
	mCarInfos[RANGE_ROVER].mColorIndices[0] = 3;
	mCarInfos[RANGE_ROVER].mColorIndices[1] = 17;
	mCarInfos[RANGE_ROVER].mColorIndices[2] = 12;
	mCarInfos[RANGE_ROVER].mColorIndices[3] = 0;
	mCarInfos[RANGE_ROVER].mColorIndices[4] = 14;
	mCarInfos[RANGE_ROVER].mColorIndices[5] = 15;
	mCarInfos[RANGE_ROVER].mColorIndices[6] = 1;
	mCarInfos[RANGE_ROVER].mColorIndices[7] = 23;
	mCarInfos[RANGE_ROVER].mGemPrice = 0;
	
	
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::createProfile()
{
	mDeviceId = profileRepository::getMobileId();
	mCountry = profileRepository::getCountryCode();
	mLanguage = "EN";
	mProVersion = 0;
	mFacebookLiked = 0;
	mChartInited = 0;
	mPurchaseCount = 0;
	mSound = 1;
	mGraphicsQuality = 1;
	mActiveCar = 0;
	mUnlockedActiveCar = 0;
	mGold = 0;
	mGem = 0;
	mTotalDistanceTraveled = 0.0f;
	mBestDriftDistance = 0.0f;
	mBestLapTime = 500.0f;
	mOnlineMedals = 0;
	mUnlockedCareerLevel = 1;
	mPlayedTutorial = 0;

	for (int i = 0; i < 15; i++)
	{
		mAchivementStatus[i] = 0;
	}
	

	if (mCountry.compare("TR") == 0)
		mLanguage = "TR";
	

	generateEmptyCarInfos();



	saveProfile();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/profile.cgf";

	bool loaded = load(profilePath.str());

	if (!loaded)
	{
		loaded = loadBackupProfile();
	}
	else
	{
		LOGE("profile loaded c : %s i : %s", mCountry.c_str(), mDeviceId.c_str());
	}

	return loaded;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadBackupProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/backupprofile.cgf";

	bool loaded = load(profilePath.str());

	return loaded;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::saveBackupProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/backupprofile.cgf";

	save(profilePath.str());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::saveProfile()
{
	std::stringstream profilePath;
	profilePath << engine::getInstance()->mGame->mSavePath;
	profilePath << "/profile.cgf";

	save(profilePath.str());

	saveBackupProfile();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::deleteProfile()
{
	{
		std::stringstream profilePath;
		profilePath << engine::getInstance()->mGame->mSavePath;
		profilePath << "/backupprofile.cgf";

		deleteFile(profilePath.str());
	}
	{
		std::stringstream profilePath;
		profilePath << engine::getInstance()->mGame->mSavePath;
		profilePath << "/profile.cgf";

		deleteFile(profilePath.str());
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void profile::saveProducts()
{
	std::stringstream path;
	path << engine::getInstance()->mGame->mSavePath;
	path << "/products.cgf";

	savePrdct(path.str());
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool profile::loadProducts()
{
	std::stringstream path;
	path << engine::getInstance()->mGame->mSavePath;
	path << "/products.cgf";

	bool loaded = loadPrdct(path.str());

	if (loaded)
	{
		LOGE("products loaded");
	}

	return loaded;
}
