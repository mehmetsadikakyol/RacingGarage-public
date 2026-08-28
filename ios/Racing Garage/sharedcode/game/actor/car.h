#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Physics/vehicle.h"
#include "carGraphics.h"

#define SPEED_PER_LEVEL 2.0
#define ACC_PER_LEVEL 0.04
#define HAND_PER_LEVEL 0.011
#define NITRO_PER_LEVEL 1.0

#define SKID_THREASHOLD 10.0
#define SKID_SPEED_PERCENT 0.45
#define SKID_SPEED_PERCENT2 0.25

//#define TEST_SIGNLE_AI

class asphaltEffect
{
public:
	int mWheelIndex;
	std::vector<bool> mEnded;	
	std::vector<vec3> mWheelPoints;
};

enum CAR_MODEL
	{

		LOTUS_EVORA_GX			 			= 0,
		LA_FERRARI				 			= 1,
		JAGUAR_XKRS			 			    = 2,
		ASTON_MARTIN_V12_VANTAGE 			= 3,
		LAMBORGHINI_MURCIELAGO_LP670_4_SV	= 4,
		FORD_GT								= 5,
		BMW_i8								= 6,
		MERCEDES_SLR_MCLAREN				= 7,
		PORSCHE_CARRERA_GT					= 8,
		HENNESSEY_VENOM_GT					= 9,
		SRT_VIPER							= 10,
		MCLAREN_P1							= 11,
		FERRARI_F12_BERLINETTA				= 12,
		CHEVROLET_CORVETTE_C7				= 13,
		LAMBORGHINI_AVENTADOR_LP700_4		= 14,
		FORD_MUSTANG						= 15,
		RANGE_ROVER							= 16,
		MAX_MODEL_NUMBER		 			= 17,
		TOYOTA_CORALLA						= 18,
		FORD_TRANSIT_CONNECT				= 19,
		VW_GOLF								= 20,
		PIAGGIO_PORTER						= 21,
		MAX_TOTAL_MODEL_NUMBER	 			= 22,

	};

enum CAR_TYPE
	{

		USER_CAR			= 0,
		AI_RACE_CAR			= 1,
		AI_TRAFFIC_CAR		= 2,
		MULTI_PLAYER_CAR	= 3,
		MAX_CAR_TYPE_NUMBER	= 4
	};

class car
{
	
public:

	 
	car();

	virtual ~car();

	void render();

	void renderNitro();

	void renderShadow();

	void renderNeon();

	void renderDustEffect();

	void renderSparkEffect();

	void renderHeadLightEffect();

	virtual void poolerUpdate(float dt) = 0;

	Vehicle* getVehicle();

	void setVehicle(Vehicle* vhcl);

	void updateCamera();

	emitter* createDustEmitter();

	emitter* createSparkEmitter();
	
	carGraphics* getCarGraphics();

	void onSurfaceCreated();

	void addToPhy();

	void clearEffects();

	void setCarModel(CAR_MODEL type);

	CAR_MODEL getCarModel();

	void renderStats();

	bool detectCrash();

	void repool(int trackIndex, int lane);

	void updateLapInfo(int trackIndex, int preTrackIndex);

	CAR_TYPE getCarType();

	bool mWillBePooled;

	vec3 mCamPos;
	vec3 mCamTarget;

	
	bool mFakeUserCar;

	bool mSelectorEnable;

	int mPreviousTrackIndex;

	int mPreviousLane;

	int mDesiredLane;

	int mFinishedLapCount;

	int mFinishedTrackCount;

	texture* avatarTexture;

	int mAvatarTextureBufferSize;
	unsigned char* mAvatarTextureBuffer; 
	std::string mNickName;

	int mNetworkOrder;

	vec3 mPreviousPos;

protected:

	

	Vehicle* mVehicle;

	carGraphics* mCarGraphics;

	CAR_TYPE mCarType;

	CAR_MODEL mCarModel;
	


	float mNotMovingTimer;

	int mIndexNotFoundCounter;


	int mCrashDetectCounter;

	float mAvarageDetectCrashSpeed;

	float mCrashTimer;

	float mPreSpeed;

	float mThrottleTimer;

	float mNetworkSpeed;

	float mNetworkTyreRot;

	

};
