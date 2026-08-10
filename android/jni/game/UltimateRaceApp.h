#pragma once

#include "../msA/Engine/engine.h"
#include "gui.h"
#include "guiStrings.h"
#include "actor/userCar.h"
#include "actor/raceCar.h"
#include "actor/trafficCar.h"
#include "actor/multiPlayerCar.h"
#include "terrain.h"
#include "profile.h"
#include "carColors.h"
#include "carPooler.h"
#include "gameModeManager.h"


#pragma warning(disable : 4305)
#pragma warning(disable : 4244)
#pragma warning(disable : 4018)


#define MAX_RACE_CARS 7
#define MAX_TRAFFIC_CARS 4
#define MAX_MULTI_PLAYER_CARS 7
	

struct profilePicture
{
public:
	std::string mOwnerid;
	std::string mNickName;
	int mTextureBufferSize;
	unsigned char* mTextureBuffer;
};

class UltimateRaceApp : public msAgame
{
	
public:


	 enum GameStatus
	 {
		NoStatus				= 0,
		InitStatus				= 1,
		MenuStatus			    = 2,
		GamePlayStatus			= 3,
		LoadLevelStatus			= 4,
		WaitingNetworkStatus	= 5,
		InitForNetworkStatus	= 6,

	};


	 enum ParticipantMode
	 {
		ParticipantModeAuto			= 0,
		ParticipantModeInvite		= 1,

	};


	
	UltimateRaceApp();
	 
	virtual void prestep();
	 
	virtual void step();
	
	virtual void poststep();
	
	virtual void restoreGPUdatas();

	virtual void init(int w, int h);
	
	virtual void load();	
	
	virtual void backPressed();
	
	virtual void onTouchDown(touchManager* tm);
	
	virtual void onTouchMove(touchManager* tm);
	
	virtual void onTouchUp(touchManager* tm);

	virtual void onSensorChanged(touchManager* tm);
			
	virtual void startPlay();

	virtual void surfaceCreated();
	
	virtual void renderPreBuffers();

	virtual void processNetwork();

	virtual void postProcessNetwork();

	void changeLang(std::string lang);

	virtual void setSurfaceDirty();

	void enableMenu();

	void disableMenu();

	void setMenu(gui::MenuEnum menu);

	void createPlateTexture(std::string plateText);

	void loadSoundResources();
    
    virtual bool canResume();
    
    virtual void resume();

    virtual bool phyCanStep();

	int getIndexOfNetworkOrder(int order);

	int getOrderOfNetworkId(std::string id);


	engine* mEngine;
	
	gui* mGui;

	userCar* mUserCar;

	raceCar* mAIRaceCars[MAX_RACE_CARS];

	trafficCar* mAITrafficCars[MAX_TRAFFIC_CARS];

	multiPlayerCar* mMultiPlayerCars[MAX_MULTI_PLAYER_CARS];
	
	multiplayerCarNetworkInfo mCarNetworkInfo[MAX_MULTI_PLAYER_CARS];

	multiplayerCarNetworkInfo mTrackNetworkInfo;

	multiplayerCarNetworkInfo mUserCarNetworkInfo;

	multiplayerCarReadyNetworkInfo mUserCarReadyNetworkInfo;

	multiplayerCarStatusNetworkInfo mUserCarStatusNetworkInfo;

	int userCarStatusDataReady;

	OnlineChallengeType mCurrentOnlineChallengeType;


	std::vector<multiplayerCarReadyNetworkInfo> mCarReadyNetworkInfoMessages;
	std::vector<multiplayerCarNetworkInfo> mCarNetworkInfoMessages;
	std::vector<multiplayerCarStatusNetworkInfo> mCarStatusNetworkInfoMessages;
	
	
	int mNumberOfRaceCars;

	int mNumberOfTrafficCars;

	int mNumberOfMultiPlayerCars;

	Terrain* mTerrain;

	GameStatus mCurrentStatus;

	bool mGameResourcesLoaded;

	profile* mProfile;

	gui::MenuEnum mActiveMenu;

	int mPlateEditTextVisibilityRequest;

	int mPlateEditTextCheckRequest;

	int mDriverEditTextVisibilityRequest;

	carColors* mCarColors;

	carPooler* mCarPooler;

	gameModeManager* mGameModeManager;

	GameMode mCurrentGameMode;
	int mCurrentCareerLevel;

	bool mRaceNetworkDataReady;

	bool mRaceStartSignalNetworkDataReady;

	bool mWaitingStartSignals;

	bool mUpdateGuiData;

	int mSignedIn;

	int reqGold1;
	int reqGold2;
	int reqGold3;
	int reqGold4;
	int reqGem1;
	int reqGem2;
	int reqLikeFace;
	int reqRateUs;
	int reqWatchVideo;
	int reqMoreapps;
	int reqHighScores;
	int reqBanner;
	int reqInterstitial;
	int reqSignOperation;
	int reqCheckAchivements;
	int reqAutoMatch;
	int reqDisconnect;
	int reqInvite;
	int reqHandleInvites;
	int reqExit;

	int mSteerButtonsTouched;

	std::string getOwnerNetworkId();

	void setOwnerNetworkId(std::string val);


	int getNumberOfPlayerToStartGame();

	int mLoadingFinished;

	float mAutoMatchTimer;

	label* labelAutoMatchTimer;
	image* imageBroken;

	ParticipantMode mParticipantMode;

	void prepareNewOnline();

	std::vector<profilePicture> mProfilePictures;

	void showInterAdsIfCorrect(int kalan);

private :

	std::string mOwnerNetworkId;




};
