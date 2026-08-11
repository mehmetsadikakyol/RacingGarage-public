#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Util/averageCalculater.h"
#include "../../msA/Util/networkMessage.h"

#include "car.h"






class multiplayerCarNetworkInfo : public networkMessage
{
public:
	multiplayerCarNetworkInfo()
	{
		mMessageType = 1;
	}

	virtual void deserialize(unsigned char* data)
	{
		mMessageType = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
		mCarIndex = (data[4] << 24) + (data[5] << 16) + (data[6] << 8) + data[7];
		mColorIndex = (data[8] << 24) + (data[9] << 16) + (data[10] << 8) + data[11];
		mNeonColorIndex = (data[12] << 24) + (data[13] << 16) + (data[14] << 8) + data[15];
		mTrackIndex = (data[16] << 24) + (data[17] << 16) + (data[18] << 8) + data[19];
		mDirection = (data[20] << 24) + (data[21] << 16) + (data[22] << 8) + data[23];
		mDayNight = (data[24] << 24) + (data[25] << 16) + (data[26] << 8) + data[27];
		mMaxSpeed = (data[28] << 24) + (data[29] << 16) + (data[30] << 8) + data[31];
	}

	virtual unsigned char* serialize()
	{
		unsigned char* bytes = new unsigned char[32];

		bytes[0] = (mMessageType >> 24) & 0xFF;
		bytes[1] = (mMessageType >> 16) & 0xFF;
		bytes[2] = (mMessageType >> 8) & 0xFF;
		bytes[3] = mMessageType & 0xFF;

		bytes[4] = (mCarIndex >> 24) & 0xFF;
		bytes[5] = (mCarIndex >> 16) & 0xFF;
		bytes[6] = (mCarIndex >> 8) & 0xFF;
		bytes[7] = mCarIndex & 0xFF;

		bytes[8] = (mColorIndex >> 24) & 0xFF;
		bytes[9] = (mColorIndex >> 16) & 0xFF;
		bytes[10] = (mColorIndex >> 8) & 0xFF;
		bytes[11] = mColorIndex & 0xFF;

		bytes[12] = (mNeonColorIndex >> 24) & 0xFF;
		bytes[13] = (mNeonColorIndex >> 16) & 0xFF;
		bytes[14] = (mNeonColorIndex >> 8) & 0xFF;
		bytes[15] = mNeonColorIndex & 0xFF;

		bytes[16] = (mTrackIndex >> 24) & 0xFF;
		bytes[17] = (mTrackIndex >> 16) & 0xFF;
		bytes[18] = (mTrackIndex >> 8) & 0xFF;
		bytes[19] = mTrackIndex & 0xFF;

		bytes[20] = (mDirection >> 24) & 0xFF;
		bytes[21] = (mDirection >> 16) & 0xFF;
		bytes[22] = (mDirection >> 8) & 0xFF;
		bytes[23] = mDirection & 0xFF;

		bytes[24] = (mDayNight >> 24) & 0xFF;
		bytes[25] = (mDayNight >> 16) & 0xFF;
		bytes[26] = (mDayNight >> 8) & 0xFF;
		bytes[27] = mDayNight & 0xFF;

		bytes[28] = (mMaxSpeed >> 24) & 0xFF;
		bytes[29] = (mMaxSpeed >> 16) & 0xFF;
		bytes[30] = (mMaxSpeed >> 8) & 0xFF;
		bytes[31] = mMaxSpeed & 0xFF;

		return bytes;
	}

	int mCarIndex;
	int mColorIndex;
	int mNeonColorIndex;
	int mMaxSpeed;

	int mTrackIndex;
	int mDirection;
	int mDayNight;	
	
};

class multiplayerCarReadyNetworkInfo : public networkMessage
{
public:
	multiplayerCarReadyNetworkInfo()
	{
		mMessageType = 2;
	}

	virtual void deserialize(unsigned char* data)
	{
		mMessageType = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
	}

	virtual unsigned char* serialize()
	{	
		unsigned char* bytes = new unsigned char[4];

		bytes[0] = (mMessageType >> 24) & 0xFF;
		bytes[1] = (mMessageType >> 16) & 0xFF;
		bytes[2] = (mMessageType >> 8) & 0xFF;
		bytes[3] = mMessageType & 0xFF;

		return bytes;
	}
};

class multiplayerCarStatusNetworkInfo : public networkMessage
{
public:
	multiplayerCarStatusNetworkInfo()
	{
		mMessageType = 3;
	}

	virtual void deserialize(unsigned char* data)
	{
		mMessageType = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
		for (int i = 0; i < 16; i++)
		{
			memcpy(&mTransform.m[i], &data[4 + i * 4], sizeof(float));
		}

		memcpy(&mLinearVelocity.x, &data[68], sizeof(float));
		memcpy(&mLinearVelocity.y, &data[72], sizeof(float));
		memcpy(&mLinearVelocity.z, &data[76], sizeof(float));

		memcpy(&mLinearAcceleration.x, &data[80], sizeof(float));
		memcpy(&mLinearAcceleration.y, &data[84], sizeof(float));
		memcpy(&mLinearAcceleration.z, &data[88], sizeof(float));

		memcpy(&mRaceTime, &data[92], sizeof(float));

		mNitroOpened = (data[96] << 24) + (data[97] << 16) + (data[98] << 8) + data[99];

		memcpy(&mBrake, &data[100], sizeof(float));

		memcpy(&mSideSpeed, &data[104], sizeof(float));
	}

	virtual unsigned char* serialize()
	{
		unsigned char* bytes = new unsigned char[108];

		bytes[0] = (mMessageType >> 24) & 0xFF;
		bytes[1] = (mMessageType >> 16) & 0xFF;
		bytes[2] = (mMessageType >> 8) & 0xFF;
		bytes[3] = mMessageType & 0xFF;

		for (int i = 0; i < 16; i++)
		{

			memcpy(&bytes[4 + i * 4], &mTransform.m[i], sizeof(float));

		}
		memcpy(&bytes[68], &mLinearVelocity.x, sizeof(float));
		memcpy(&bytes[72], &mLinearVelocity.y, sizeof(float));
		memcpy(&bytes[76], &mLinearVelocity.z, sizeof(float));

		memcpy(&bytes[80], &mLinearAcceleration.x, sizeof(float));
		memcpy(&bytes[84], &mLinearAcceleration.y, sizeof(float));
		memcpy(&bytes[88], &mLinearAcceleration.z, sizeof(float));

		memcpy(&bytes[92], &mRaceTime, sizeof(float));
		

		bytes[96] = (mNitroOpened >> 24) & 0xFF;
		bytes[97] = (mNitroOpened >> 16) & 0xFF;
		bytes[98] = (mNitroOpened >> 8) & 0xFF;
		bytes[99] = mNitroOpened & 0xFF;

		memcpy(&bytes[100], &mBrake, sizeof(float));

		memcpy(&bytes[104], &mSideSpeed, sizeof(float));

		return bytes;
	}


	matrix mTransform;
	vec3 mLinearVelocity;
	vec3 mLinearAcceleration;
	float mRaceTime;
	int mNitroOpened;
	float mBrake;
	float mSideSpeed;

};


enum DEAD_RECKONNIG_TYPE
{
	DEAD_RECKONNIG_TYPE_EXTRAPOLATION=0,
	DEAD_RECKONNIG_TYPE_INTERPOLATION=1,	
	MAX_NUM_DEAD_RECKONNIG_TYPES = 2
};


class multiPlayerCar : public car
{
	
public:

	 
	multiPlayerCar();

	virtual void update(float dt);

	virtual void load(int carIndex, vec4 color);
	
	virtual void poolerUpdate(float dt);

	void stopCar();

	void load(multiplayerCarNetworkInfo ninfo);

	void renderAsphaltEffect();

	void reloadAvatarTexture();

	bool mAddedToScene;

	asphaltEffect mAspEffects[2];

	bool dirty;

	float mBrakeTimer;

	void setStatusInfo(multiplayerCarStatusNetworkInfo si);

	std::string getNetworkId();

	void setNetworkId(std::string id);

	bool getReadyForRace();

	void setReadyForRace(bool val);

	multiplayerCarStatusNetworkInfo mStatusInfo;
private:

	DEAD_RECKONNIG_TYPE mDeadReckonningType;

	int mR;
	int mG;
	int mB;



	bool mStatusInfoApplied;

	float mRaceDeltaTime;

	matrix mDeltaTransform;

	matrix mRemaningTransform;

	std::string mNetworkId;

	bool mReadyForRace;


};
