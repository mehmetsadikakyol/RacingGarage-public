
#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Graphics/billboard.h"
#include "../msA/Graphics/modelBasement.h"

#include "gamemodemanager.h"
#include "gameLevel.h"
#include "actor/car.h"




class TrackPoint
{
public:

	TrackPoint(){}

	vec3 mCoord;

	int mTrackIndex;
	
	vec3 mDirection;
	vec3 mSide;
	
};


class CarRegisterInfo
{
public:


	int mTrackIndex;
	int mLane;
	CAR_TYPE mCarType;
	float mCurrentSpeed;
	vec3 mPos;
	bool mValid;

};



class SceneConfiguration
{
public:

	SceneConfiguration();

	SceneName mActiveLevel;
	int mSideWalkMeshid;
	int mAsphalthMeshid;
	float mMiddleSidaWalkH;
	float mRoadHeight;
	std::string mLightMapTextureName;
	std::string mMiniMapTextureName;
	vec4 mLightMapCoords;
	vec3 mSignColor;
	int mSignBlendType;

	void clear();

	void setScene(SceneName name);
};


class Terrain
{

public:


	Terrain();

	void update();

	void preUpdate();

	void loadStaticResources();

	void load(GameMode mode, std::string levelPath);

	void unload();

	void render();

	void renderMisc();

	void refreshMiscObjects(bool firstLap);

	void generateLevel(GameMode mode, bool initial = true);


	void onSurfaceCrated(bool internal = false);

	void exportPaths(model *mdl, vec3 startpoint, bool reverse);

	void exportPhyRoads(model *mdl);

	void exportLightMap();

	void loadTracks(std::string fileName);

	TrackPoint getTrackPoint(int index);

	void registerCar(int trackIndex, int laneIndex, CAR_TYPE type, float currentSpeed, vec3 pos, vec3 mPrePos);

	CarRegisterInfo getNearestCarInPath(int trackIndex, int lane, vec3 pos, int indexoffset, CAR_TYPE requestedtype);

	bool getCurrentTrackPointIndex(int previousIndex, vec3 pos, int *currentPart, int *currentLane);

	bool getYanalDistance(int previousIndex, vec3 pos, int *currentPart, float *yanalDistance);

	float getDistanceFrom(vec3 pos, int trackIndex);

	int getCarCountInPath(int trackIndex, int lane);

	float getRoadHeight();

	vec4 getLightMapCoords();

	texture* getLightMapTexture();
	
	texture* getMiniMapTexture();

	float mLaneWidth;

private:
	// 1 nitro1, 2 nitro2, 3 gem
	std::vector< std::pair <vec3, int> > mMiscObjects;

	int isInside(int index1, int index2, vec3 pos);

	int getLane(float yanalDistance);
	
	// phy models
	model* mPhyAsphaltModel;
	model* mPhySideWalkModel;
	// visual models
	model* mRoadModel;
	model* mBuildingModels;
	model* mBuildingModelsWithDayLamp;
	model* mBuildingModelsWithAlpha;
	model* mTransparentModels;
	model* mHighDiffuseAtNightModels;
	model* mGroundModel;
	model* mRiverModel;
	texture* mRiverTextures[32];

	texture* mLightMapTexture;
	texture* mMiniMapTexture;

	billboard* mGemBillboard;
	billboard* mNitro1Billboard;
	billboard* mNitro2Billboard;

	uniform* uEyePosRoad;
	uniform* uOpenLampRoad;
	uniform* uOpenLampTerrain;
	uniform* uOpenLamp;
	uniform* uTime;
	uniform* uSignColor;
	uniform* uLightMapCoordsRoad;
	uniform* uLightMapCoordsTerrain;
	uniform* uRiverLightMapCoords;
	uniform* uEyePosUniform;

	std::vector<TrackPoint> mTrackPoints;

	std::vector<CarRegisterInfo> mQueryRepo;

	std::vector<CarRegisterInfo> mInternalQueryRepo;

	SceneConfiguration mActiveSceneConfiguration;

	float mRiverTextureTimer;
};
