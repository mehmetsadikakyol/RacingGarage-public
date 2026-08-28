
#include "terrain.h"
#include "../msA/Graphics/modelLoader.h"
#include "../msA/Graphics/shaderDB.h"
#include "../msA/util/mathUtil.h"
#include "careerFactory.h"
#include "UltimateRaceApp.h"
#include <sstream>
#include "../msA/Util/fileReaderWriter.h"

float gMiscDistance = 150.0f;

float gTerrainScale = 1.3f;
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
Terrain::Terrain()
{	
	mLaneWidth = 5.0f;
	mRoadModel = NULL;
	mGroundModel = NULL;
	mRiverModel = NULL;
	mBuildingModels = NULL;
	mBuildingModelsWithDayLamp = NULL;
	mBuildingModelsWithAlpha = NULL;
	mTransparentModels = NULL;
	mHighDiffuseAtNightModels = NULL;
	mPhyAsphaltModel = NULL;
	mPhySideWalkModel = NULL;

	mMiniMapTexture = NULL;
	mLightMapTexture = NULL;

	mGemBillboard = NULL;

	mRiverTextureTimer = 0.0;
	
	for (int i = 0; i < 32; i++)
		mRiverTextures[i] = NULL;
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::update()
{

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::preUpdate()
{
	mQueryRepo.clear();

	mQueryRepo.insert(mQueryRepo.end(), mInternalQueryRepo.begin(), mInternalQueryRepo.end());

	mInternalQueryRepo.clear();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::onSurfaceCrated(bool internal)
{
	if (mRoadModel != NULL)
	{

		program* signProgram = shaderDB::createProgram(shaders::mVertexShaderSigns, shaders::mFragmentShaderSign, 3);
		uTime = new uniform();
		uTime->getVariableFromProgram("uTime", signProgram);

		uSignColor = new uniform();
		uSignColor->getVariableFromProgram("uSignColor", signProgram);

		for (int i = 0; i < mTransparentModels->mMeshList.size(); i++)
		{
			mTransparentModels->mMeshList[i]->mProgram = signProgram->mProgramId;				
		}
		mTransparentModels->createGPUdatas();

		/*for (int i = 0; i < mHighDiffuseAtNightModels->mMeshList.size(); i++)
		{
			mHighDiffuseAtNightModels->mMeshList[i]->mLightingEnable = false;				
		}*/
		mHighDiffuseAtNightModels->createGPUdatas();
	
		program* lampProgram = shaderDB::createProgram(shaders::mVertexShader, shaders::mFragmentShaderAlphaLamp, 3);
		uOpenLamp = new uniform();
		uOpenLamp->getVariableFromProgram("uOpenLamp", lampProgram);

		if (mBuildingModels != NULL)
		{

			for (int i = 0; i < mBuildingModels->mMeshList.size(); i++)
			{
				mBuildingModels->mMeshList[i]->mProgram = lampProgram->mProgramId;				
			}
			mBuildingModels->createGPUdatas();
		}

		if (mBuildingModelsWithDayLamp != NULL)
		{		
			for (int i = 0; i < mBuildingModelsWithDayLamp->mMeshList.size(); i++)
			{
				mBuildingModelsWithDayLamp->mMeshList[i]->mProgram = lampProgram->mProgramId;				
			}
			mBuildingModelsWithDayLamp->createGPUdatas();

		}


		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		program* roadProgram;
		
		if (app->mGameModeManager->mDayNight == 0)
			roadProgram = shaderDB::createProgram(shaders::mVertexShaderAsphaltRoad, shaders::mFragmentShaderAsphaltRoad, 3);
		else
			roadProgram = shaderDB::createProgram(shaders::mVertexShaderAsphaltRoad, shaders::mFragmentShaderAsphaltRoadNight, 3);




		uLightMapCoordsRoad = new uniform();
		uLightMapCoordsRoad->getVariableFromProgram("uLightMapCoords", roadProgram);
		uOpenLampRoad = new uniform();
		uOpenLampRoad->getVariableFromProgram("uOpenLamp", roadProgram);
		uEyePosRoad = new uniform();
		uEyePosRoad->getVariableFromProgram("uEyePos", roadProgram);
		
		program* terrainProgram = shaderDB::createProgram(shaders::mVertexShaderLightMapCoords, shaders::mFragmentShaderLightMapCoords, 3);
		uLightMapCoordsTerrain = new uniform();
		uLightMapCoordsTerrain->getVariableFromProgram("uLightMapCoords", terrainProgram);
		uOpenLampTerrain = new uniform();
		uOpenLampTerrain->getVariableFromProgram("uOpenLamp", terrainProgram);
		
		mRoadModel->mMeshList[0]->mProgram = roadProgram->mProgramId;			
		mRoadModel->mMeshList[0]->setTextureName(1, mActiveSceneConfiguration.mLightMapTextureName);
		mRoadModel->mMeshList[0]->setTextureName(2, "assets/textures/roaddetail.lr8");
		mRoadModel->mMeshList[0]->mTextureCount = 3;

		mRoadModel->mMeshList[1]->mProgram = terrainProgram->mProgramId;	
		mRoadModel->mMeshList[1]->setTextureName(1, mActiveSceneConfiguration.mLightMapTextureName);
		mRoadModel->mMeshList[1]->mTextureCount = 2;
		
		mRoadModel->createGPUdatas();

		mLightMapTexture = mRoadModel->getMesh(0)->getTexture(1);

		mMiniMapTexture = fileManager::loadTexture(mActiveSceneConfiguration.mMiniMapTextureName.c_str());
		
		for (int i = 0; i < mGroundModel->mMeshList.size(); i++)
		{
			mGroundModel->mMeshList[i]->mProgram = terrainProgram->mProgramId;	
			mGroundModel->mMeshList[i]->setTextureName(1, mActiveSceneConfiguration.mLightMapTextureName);
			mGroundModel->mMeshList[i]->mTextureCount = 2;
			
		}
		mGroundModel->createGPUdatas();
		
		program* riverProgram = shaderDB::createProgram(shaders::mVertexShaderRiver, shaders::mFragmentShaderRiver, 3);
		uRiverLightMapCoords = new uniform();
		uRiverLightMapCoords->getVariableFromProgram("uLightMapCoords", riverProgram);
	
		uEyePosUniform = new uniform();
		uEyePosUniform->getVariableFromProgram("uEyePos", riverProgram);

		if (mRiverModel != NULL)
		{
			for (int i = 0; i < mRiverModel->mMeshList.size(); i++)
			{
				mRiverModel->mMeshList[i]->mProgram = riverProgram->mProgramId;	
				mRiverModel->mMeshList[i]->setTextureName(1, mActiveSceneConfiguration.mLightMapTextureName);
				mRiverModel->mMeshList[i]->mTextureCount = 3;
				mRiverModel->mMeshList[i]->mTexture1Overrided = true; // ??
				mRiverModel->mMeshList[i]->mTexture3Overrided = true; // ??

			}
			mRiverModel->createGPUdatas();
			
			for (int i = 0; i < 32; i++)
			{
				std::stringstream spath;
				spath << "assets/textures/watersurface/caust";
				spath << i;
				spath << ".jpg";
				mRiverTextures[i] = fileManager::loadTexture(spath.str().c_str());
			}
			
		}

		if (mBuildingModelsWithAlpha != NULL)
			mBuildingModelsWithAlpha->createGPUdatas();



	}



	if (!internal && mGemBillboard != NULL)
	{
		mGemBillboard->createGPUdatas();
		mNitro1Billboard->createGPUdatas();
		mNitro2Billboard->createGPUdatas();
	}
	
}
std::vector<vec3> middlePoints;
float epsilon = 0.01;
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void addCoordinate(vec3 pos)
{
	bool inlist = false;

	for (int i = 0; i < middlePoints.size(); i++)
	{
		vec3 listpos = middlePoints[i];
		vec3 dif = pos - listpos;
		if (dif.length() < epsilon)
		{
			inlist = true;
			break;
		}
	}
	if (!inlist)
	{
		middlePoints.push_back(pos);
	}	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::exportPhyRoads(model *mdl)
{

	mesh* sidewalk = mdl->getMesh(mActiveSceneConfiguration.mSideWalkMeshid);
	mesh* asphalt = mdl->getMesh(mActiveSceneConfiguration.mAsphalthMeshid);


	mdl->mMeshList.clear();
	mdl->addMesh(asphalt);
	modelLoader::save(mdl, "out/roadAsphaltPhy.MSA");

	float minh = 10000;
	float maxh = -10000;

	for (int i = 0; i < sidewalk->getNumberOfVertices(); i ++)
	{
		if (sidewalk->mVertices[i * 8 + 1]  < minh)
		{
			minh = sidewalk->mVertices[i * 8 + 1] ;
		}
		if (sidewalk->mVertices[i * 8 + 1]  > maxh)
		{
			maxh = sidewalk->mVertices[i * 8 + 1] ;
		}
		 
	}


	for (int i = 0; i < sidewalk->getNumberOfVertices(); i ++)
	{
		if (sidewalk->mVertices[i * 8 + 1] > mActiveSceneConfiguration.mMiddleSidaWalkH)
		{
			sidewalk->mVertices[i * 8 + 1] += 10.0; 
		}		
	}

	mdl->mMeshList.clear();
	mdl->addMesh(sidewalk);
	modelLoader::save(mdl, "out/roadSideWalkPhy.MSA");

	mdl->mMeshList.clear();
	mdl->addMesh(asphalt);
	mdl->addMesh(sidewalk);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::exportPaths(model *mdl, vec3 startpoint, bool reverse)
{
	
	middlePoints.clear();

	mesh* msh = mdl->getMesh(mActiveSceneConfiguration.mAsphalthMeshid); 
	

	GLfloat* vertices = msh->getVertices();

	// orta noktalari bulup ekle
	for (int i = 0; i < msh->getNumberOfVertices(); i += 3)
	{
		bool added = false;
		vec3 pos1(vertices[i * 8 + 0], vertices[i * 8 + 1], vertices[i * 8 + 2]);
		vec3 pos2(vertices[(i + 1) * 8 + 0], vertices[(i + 1) * 8 + 1], vertices[(i + 1) * 8 + 2]);
		vec3 pos3(vertices[(i + 2) * 8 + 0], vertices[(i + 2) * 8 + 1], vertices[(i + 2) * 8 + 2]);

		vec2 uv1(vertices[i * 8 + 6], vertices[i * 8 + 7]);
		vec2 uv2(vertices[(i + 1) * 8 + 6], vertices[(i + 1) * 8 + 7]);
		vec2 uv3(vertices[(i + 2) * 8 + 6], vertices[(i + 2) * 8 + 7]);

		if (!added && abs(uv1.x - 0.5) < epsilon)
		{
			addCoordinate(pos1);			
		}
		if (!added && abs(uv2.x - 0.5) < epsilon)
		{
			addCoordinate(pos2);
		}
		if (!added && abs(uv3.x - 0.5) < epsilon)
		{
			addCoordinate(pos3);
		}
		if (!added && uv1.x < 0.5 && uv2.x > 0.5)
		{
			vec3 dir = pos2 - pos1;

			vec3 newpos = pos1 + dir * ((0.5 - uv1.x) / (uv2.x - uv1.x));
			addCoordinate(newpos);
		}
		if (!added && uv1.x < 0.5 && uv3.x > 0.5)
		{
			vec3 dir = pos3 - pos1;

			vec3 newpos = pos1 + dir * ((0.5 - uv1.x) / (uv3.x - uv1.x));
			addCoordinate(newpos);
		}
		if (!added && uv1.x > 0.5 && uv2.x < 0.5)
		{
			vec3 dir = pos1 - pos2;

			vec3 newpos = pos2 + dir * ((0.5 - uv2.x) / (uv1.x - uv2.x));
			addCoordinate(newpos);
		}
		if (!added && uv1.x > 0.5 && uv3.x < 0.5)
		{
			vec3 dir = pos1 - pos3;

			vec3 newpos = pos3 + dir * ((0.5 - uv3.x) / (uv1.x - uv3.x));
			addCoordinate(newpos);
		}
		if (!added && uv2.x < 0.5 && uv3.x > 0.5)
		{
			vec3 dir = pos3 - pos2;

			vec3 newpos = pos2 + dir * ((0.5 - uv2.x) / (uv3.x - uv2.x));
			addCoordinate(newpos);
		}
		if (!added && uv2.x > 0.5 && uv3.x < 0.5)
		{
			vec3 dir = pos2 - pos3;

			vec3 newpos = pos3 + dir * ((0.5 - uv3.x) / (uv2.x - uv3.x));
			addCoordinate(newpos);
		}

	}

	std::vector<vec3> orderedPoints;
	orderedPoints.push_back(middlePoints[0]);
	// noktalari sirala
	for (int i = 1; i < middlePoints.size() - 1; i++)
	{
		vec3 mainpoint = middlePoints[i - 1];
		int nearIndex = -1;
		float nearDistance = 100000;

		for (int j = i; j < middlePoints.size(); j++)
		{
			vec3 currentPoint = middlePoints[j];
			vec3 dif = currentPoint - mainpoint;
			if (dif.length() < nearDistance)
			{
				nearDistance = dif.length();
				nearIndex = j;
			}
		}


		if (nearIndex>0)
		{
			vec3 swapPoint1 = middlePoints[i];
			vec3 swapPoint2 = middlePoints[nearIndex];
			middlePoints[i] = swapPoint2;
			middlePoints[nearIndex] = swapPoint1;
		}
		else
		{
			//what an error
			nearIndex = nearIndex;
		}
	}

	int nearIndex = -1;
	float nearDistance = 100000;
	// start pointe gore sirala
	for (int i = 0; i < middlePoints.size() - 1; i++)
	{
		vec3 point = middlePoints[i];
		vec3 dif = point - startpoint;
		if (dif.length() < nearDistance)
		{
			nearDistance = dif.length();
			nearIndex = i;
		}
		
	}

	if (nearIndex != -1)
	{
		std::vector<vec3> tempPoints;
		

		tempPoints.insert(tempPoints.end(), middlePoints.begin(), middlePoints.end());

		middlePoints.clear();

		middlePoints.insert(middlePoints.end(), tempPoints.begin() + nearIndex, tempPoints.end());

		middlePoints.insert(middlePoints.end(), tempPoints.begin(), tempPoints.begin() + nearIndex);

		
	}

	// terse cevir
	if (reverse)
	{
		std::vector<vec3> tempPoints;


		tempPoints.insert(tempPoints.end(), middlePoints.begin(), middlePoints.end());

		middlePoints.clear();

		for (int i = tempPoints.size() - 1; i >= 0; i--)
		{
			middlePoints.push_back(tempPoints[i]);
		}
	}

	// debug icin resime ciz
	FILE* fileOri = fopen("out/maptest.bmp", "rb");

	unsigned char* fileBuffer = new unsigned char[512*512*3+54];
	fread(fileBuffer + 0, sizeof(unsigned char), 54, fileOri);

	fclose(fileOri);

	unsigned char* newRGBBuffer = new unsigned char[512*512*3];
	for (int x1 = 0; x1 < 512; x1++)
	{
		for (int y1 = 0; y1 < 512; y1++)
		{
			newRGBBuffer[((512 - y1 - 1) * 512 + x1) * 3 + 0] = 0;
			newRGBBuffer[((512 - y1 - 1) * 512 + x1) * 3 + 1] = 0;
			newRGBBuffer[((512 - y1 - 1) * 512 + x1) * 3 + 2] = 0;

		}
	}

	for (int i = 0; i < middlePoints.size(); i++)
	{
		vec3 point = middlePoints[i];
		float x = (point.x + 3000) / 12.0f;
		float y = (point.z + 3000) / 12.0f;

		float xoff = x -(int)x;
		float yoff = y -(int)y;
		int x1=x;
		int y1=y;
		if (xoff >= 0.5)
		{
			x1++;
		}
		if (yoff >= 0.5)
		{
			y1++;
		}
		newRGBBuffer[((512 - y1 - 1) * 512 + x1) * 3 + 0] = 255;
		newRGBBuffer[((512 - y1 - 1) * 512 + x1) * 3 + 1] = 255;
		newRGBBuffer[((512 - y1 - 1) * 512 + x1) * 3 + 2] = 255;
	}

	memcpy(fileBuffer + 54, newRGBBuffer + 0, 512*512*3);

	
	FILE* fileNew = fopen("out/maptest2.bmp", "wb");

	fwrite(fileBuffer + 0, sizeof(unsigned char), 512*512*3+54, fileNew);

	fclose(fileNew);

	std::string fileName = "out/track.tck";
	if (reverse)
		fileName = "out/trackReverse.tck";

	// track dosyasina yaz
	if (beginSave(fileName, 7676))
	{
		saveInt(middlePoints.size());

		for (int i = 0; i < middlePoints.size(); i++)
		{
			vec3 point = middlePoints[i];
			saveFloat(point.x);
			saveFloat(point.y);
			saveFloat(point.z);		
		}
	}
	endSave();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::exportLightMap()
{
	bitmapInterface* lbitmapInt = new bitmapInterface();
	//lbitmapInt->load(mActiveSceneConfiguration.mLightMapTextureName.c_str());
	lbitmapInt->load("assets/textures/roadnormal.bmp");

	// track dosyasina yaz
	if (beginSave("out/lightmap.lr8", 8888))
	{
		saveInt(lbitmapInt->width);
		saveInt(lbitmapInt->height);

		for (int y = 0; y < lbitmapInt->height; y++)
		{
			for (int x = 0; x < lbitmapInt->width; x++)
			{
				int r,g,b,a;
				lbitmapInt->getPixelColor(x, y, &r, &g, &b, &a);
				saveChar((unsigned char)r);	
			}
		}
	}
	endSave();


	// reverse lr8 to bmp
	FILE* fileSource = fopen(mActiveSceneConfiguration.mLightMapTextureName.c_str(), "rb");

	unsigned char* sourceBuffer = new unsigned char[1024*1024*1+4];
	fread(sourceBuffer + 0, sizeof(unsigned char), 1024*1024*1+4, fileSource);

	fclose(fileSource);


	FILE* fileOri = fopen("out/lmtest.bmp", "rb");

	unsigned char* fileBuffer = new unsigned char[1024*1024*3+54];
	fread(fileBuffer + 0, sizeof(unsigned char), 54, fileOri);

	fclose(fileOri);

	unsigned char* newRGBBuffer = new unsigned char[1024*1024*3];
	for (int x1 = 0; x1 < 1024; x1++)
	{
		for (int y1 = 0; y1 < 1024; y1++)
		{
			newRGBBuffer[((1024 - y1 - 1) * 1024 + x1) * 3 + 0] = sourceBuffer[(y1  * 1024 + x1) * 1 + 4];
			newRGBBuffer[((1024 - y1 - 1) * 1024 + x1) * 3 + 1] = sourceBuffer[(y1 * 1024 + x1) * 1 + 4];
			newRGBBuffer[((1024 - y1 - 1) * 1024 + x1) * 3 + 2] = sourceBuffer[(y1  * 1024 + x1) * 1 + 4];

		}
	}


	memcpy(fileBuffer + 54, newRGBBuffer + 0, 1024*1024*3);


	FILE* fileNew = fopen("out/lmtest2.bmp", "wb");

	fwrite(fileBuffer + 0, sizeof(unsigned char), 1024*1024*3+54, fileNew);

	fclose(fileNew);



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::loadTracks(std::string fileName)
{
	mTrackPoints.clear();

	if(fileManager::fileExists(fileName.c_str()))
	{
		if(fileManager::FileOpen(fileName.c_str()))
		{
			int header = fileManager::get32le();

			if (header != 7676)
			{
				LOGE("Corrupted track file  : %s", fileName.c_str() );
				return;
			}

			int size = fileManager::get32le();

			LOGE("size in  track file  : %i", size );

			for (int i = 0; i < size; i++)
			{
					vec3 pos;
					pos.x = fileManager::getFloatle() * gTerrainScale;
					pos.y = fileManager::getFloatle() * gTerrainScale;
					pos.z = fileManager::getFloatle() * gTerrainScale;

					TrackPoint point;
					point.mCoord = pos;
					point.mTrackIndex = i;

					if (i > 0)
					{
						vec3 prePos = mTrackPoints[i - 1].mCoord;

						vec3 dir = pos - prePos;
						dir.y = 0.0f;
						dir.normalize();
						vec3 side(dir.z, 0.0, -dir.x);

						mTrackPoints[i - 1].mDirection = dir;
						mTrackPoints[i - 1].mSide = side;
					}


					mTrackPoints.push_back(point);
			}

			vec3 prePos = mTrackPoints[size - 1].mCoord;
			vec3 pos = mTrackPoints[0].mCoord;

			vec3 dir = pos - prePos;
			dir.y = 0.0f;
			dir.normalize();
			vec3 side(dir.z, 0.0, -dir.x);

			mTrackPoints[size - 1].mDirection = dir;
			mTrackPoints[size - 1].mSide = side;

		}
	}
	else
	{
		LOGE("can not find track file  : %s", fileName.c_str() );
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
CarRegisterInfo Terrain::getNearestCarInPath(int trackIndex, int lane, vec3 pos, int indexoffset, CAR_TYPE requestedtype)
{
	

	// birincisi kendin olmamali, ikincisi frontof olmali
	CarRegisterInfo cri;
	cri.mValid = false;
	int indexDif = 5 + indexoffset;

	float difcurrent = 10000.0f;

	for (int i = 0; i < mQueryRepo.size(); i++)
	{
		CarRegisterInfo cinfo = mQueryRepo[i];
		if (cinfo.mTrackIndex >= trackIndex && cinfo.mTrackIndex <= trackIndex + indexDif && cinfo.mLane == lane )
		{
			if (requestedtype == MAX_CAR_TYPE_NUMBER || requestedtype == cinfo.mCarType)
			{
				vec3 dif = cinfo.mPos - pos;
				if (dif.length() < difcurrent && dif.length() > 1.0/*kendimi elemine ettim*/)
				{

					// is infront of
					bool infrontof = false;

					if (cinfo.mTrackIndex >= trackIndex + 2)
						infrontof = true;

					if (cinfo.mTrackIndex == trackIndex + 1)
					{
						// first is first segment of its part, second is last segment of its part
						int compareIndex = cinfo.mTrackIndex  - 1;

						vec3 pos1 = vec3(cinfo.mPos.x, 0.0, cinfo.mPos.z);
						vec3 pos2 = vec3(pos.x, 0.0, pos.z);

						float d1 = getDistanceFrom(pos1, compareIndex);
						float d2 = getDistanceFrom(pos2, compareIndex);

						if (d1 > d2)
							infrontof = true;
					}
					if (cinfo.mTrackIndex  == trackIndex)
					{

						// first is first segment of its part, second is last segment of its part
						int compareIndex = cinfo.mTrackIndex  - 1;

						vec3 pos1 = vec3(cinfo.mPos.x, 0.0, cinfo.mPos.z);
						vec3 pos2 = vec3(pos.x, 0.0, pos.z);

						float d1 = getDistanceFrom(pos1, compareIndex);
						float d2 = getDistanceFrom(pos2, compareIndex);

						if (d1 > d2)
							infrontof = true;

					}

					if (infrontof)
					{
						difcurrent = dif.length();
						cri = cinfo;
						cri.mValid = true;
					}

				}
			}

		}
	}
	return cri;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::registerCar(int trackIndex, int laneIndex, CAR_TYPE type, float currentSpeed, vec3 pos, vec3 mPrePos)
{
	// for phy and render
	
	if (type == USER_CAR || type == AI_RACE_CAR || type == MULTI_PLAYER_CAR)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

		for (int i = 0; i < mMiscObjects.size(); i++)
		{
			int misctype = mMiscObjects[i].second;
			vec3 posmisc = mMiscObjects[i].first;

			vec3 userPos(app->mUserCar->getVehicle()->mActorTransform.m[12], app->mUserCar->getVehicle()->mActorTransform.m[13], app->mUserCar->getVehicle()->mActorTransform.m[14]);

			vec3 difu = userPos - posmisc;

			
			float len = mathUtil::getNearestDistance(mPrePos, pos, posmisc);
			float lenu = difu.length();

			float lenoffset = 0.0f;
			if (type == USER_CAR)
				lenoffset = 0.5f;

			if (lenu < gMiscDistance)
			{
				if (len < 1.75f + lenoffset)
				{
					// get nitro1
					if (misctype == 1)
					{
						if (type == USER_CAR)
						{
							app->mUserCar->getVehicle()->addNitro(2.0f);
							engine::getInstance()->mSoundManager->playSound(11);
						}

						mMiscObjects.erase(mMiscObjects.begin() + i, mMiscObjects.begin() + i + 1);
						break;
					}
					// get nitro2
					if (misctype == 2)
					{
						if (type == USER_CAR)
						{
							app->mUserCar->getVehicle()->addNitro(4.0f);
							engine::getInstance()->mSoundManager->playSound(11);
						}

						mMiscObjects.erase(mMiscObjects.begin() + i, mMiscObjects.begin() + i + 1);
						break;
					}
					// get gem
					if (misctype == 3 && type == USER_CAR)
					{
						app->mGameModeManager->mGemsCollected ++;
						engine::getInstance()->mSoundManager->playSound(10);

						mMiscObjects.erase(mMiscObjects.begin() + i, mMiscObjects.begin() + i + 1);
						break;
					}

					
				}
			}
		}
	}

	// for ai query repo
	CarRegisterInfo info;
	info.mTrackIndex = trackIndex;
	info.mLane = laneIndex;
	info.mCarType = type;
	info.mPos = pos;
	info.mCurrentSpeed = currentSpeed;
	mInternalQueryRepo.push_back(info);

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float Terrain::getDistanceFrom(vec3 pos, int trackIndex)
{
	int i1 = trackIndex - 1;
	int i2 = trackIndex;

	vec3 p1 = getTrackPoint(i1).mCoord;
	vec3 p2 = getTrackPoint(i2).mCoord;

	vec3 d = p2 - p1;
	vec3 side(d.x, 0.0, d.z);
	side.normalize();

	float c = -(side.x * p2.x + side.z * p2.z);
	float d1 = side.x * pos.x + side.z * pos.z + c;

	float out =  mathUtil::abs(d1);

	return out;
}
std::vector<CarRegisterInfo> testrepo;
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int Terrain::getCarCountInPath(int trackIndex, int lane)
{
	testrepo.clear();

	testrepo.insert(testrepo.end(), mQueryRepo.begin(), mQueryRepo.end());

	int count = 0;

	// hemen yan ve bir arkadaki araclar de engel olsun
	trackIndex -= 1;
	if (trackIndex < 0)
	{
		trackIndex = 0;		
	}

	int indexDif = 2;

	for (int i = 0; i < mQueryRepo.size(); i++)
	{
		CarRegisterInfo cinfo = mQueryRepo[i];
		if (cinfo.mTrackIndex >= trackIndex && cinfo.mTrackIndex <= trackIndex + indexDif && cinfo.mLane == lane)
			count ++;

	}
	return count;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool Terrain::getYanalDistance(int previousIndex, vec3 pos,int *currentPart, float *yanalDistance)
{
	int offset = 3;
	

	for (int i = previousIndex - 1; i <= previousIndex + 1 + offset; i ++)
	{
		int i1 = i;
		int i2 = (i1 + 1);

		int ret = isInside(i1 , i2, pos);
		if (ret != -1)
		{
			(*currentPart) = ret;

			vec3 side = getTrackPoint(ret).mSide;
			vec3 targetp = getTrackPoint(ret).mCoord;

			float c = -(side.x * targetp.x + side.z * targetp.z);
			float yanalDistanceIn = side.x * pos.x + side.z * pos.z + c;
			(*yanalDistance) = yanalDistanceIn;

			return true;
		}
	}


	(*yanalDistance) = 0;
	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
bool Terrain::getCurrentTrackPointIndex(int previousIndex, vec3 pos,int *currentIndex, int *currentLane)
{
	int offset = 3;
	
	for (int i = previousIndex - 1; i <= previousIndex + 1 + offset; i ++)
	{
		int i1 = i;
		int i2 = (i1 + 1);

		int ret = isInside(i1 , i2, pos);
		if (ret != -1)
		{
			(*currentIndex) = ret;

			vec3 side = getTrackPoint(ret).mSide;
			vec3 targetp = getTrackPoint(ret).mCoord;

			float c = -(side.x * targetp.x + side.z * targetp.z);
			float yanalDistance = side.x * pos.x + side.z * pos.z + c;
			(*currentLane) = getLane(yanalDistance);

			return true;
		}
	}
	

	(*currentLane) = 0;
	return false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
TrackPoint Terrain::getTrackPoint(int index)
{
	if (index < 0)
		index += mTrackPoints.size();
	
	index = index % mTrackPoints.size();
	return mTrackPoints[index];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::unload()
{
	if (mRoadModel != NULL)
	{
		modelLoader::removeFromCache(mRoadModel);
		mRoadModel->releaseModel();
		delete mRoadModel;
		mRoadModel = NULL;
	}
	if (mGroundModel != NULL)
	{
		modelLoader::removeFromCache(mGroundModel);
		mGroundModel->releaseModel();
		delete mGroundModel;
		mGroundModel = NULL;
	}	
	if (mRiverModel != NULL)
	{
		modelLoader::removeFromCache(mRiverModel);
		mRiverModel->releaseModel();
		delete mRiverModel;
		mRiverModel = NULL;
		
		for (int i = 0; i < 32; i++)
		{
			mRiverTextures[i]->release();
			mRiverTextures[i] = NULL;
		}
	}	
	if (mBuildingModels != NULL)
	{
		modelLoader::removeFromCache(mBuildingModels);
		mBuildingModels->releaseModel();
		delete mBuildingModels;
		mBuildingModels = NULL;
	}
	if (mBuildingModelsWithDayLamp != NULL)
	{
		modelLoader::removeFromCache(mBuildingModelsWithDayLamp);
		mBuildingModelsWithDayLamp->releaseModel();
		delete mBuildingModelsWithDayLamp;
		mBuildingModelsWithDayLamp = NULL;
	}


	
	if (mBuildingModelsWithAlpha != NULL)
	{
		modelLoader::removeFromCache(mBuildingModelsWithAlpha);
		mBuildingModelsWithAlpha->releaseModel();
		delete mBuildingModelsWithAlpha;
		mBuildingModelsWithAlpha = NULL;
	}
	
	if (mTransparentModels != NULL)
	{
		modelLoader::removeFromCache(mTransparentModels);
		mTransparentModels->releaseModel();
		delete mTransparentModels;
		mTransparentModels = NULL;
	}
	if (mHighDiffuseAtNightModels != NULL)
	{
		modelLoader::removeFromCache(mHighDiffuseAtNightModels);
		mHighDiffuseAtNightModels->releaseModel();
		delete mHighDiffuseAtNightModels;
		mHighDiffuseAtNightModels = NULL;
	}
	

	if (mMiniMapTexture != NULL)
	{
		mMiniMapTexture->release();
	}
	
	if (mPhyAsphaltModel != NULL)
	{
		modelLoader::removeFromCache(mPhyAsphaltModel);
		mPhyAsphaltModel->releaseModel();
		delete mPhyAsphaltModel;
		mPhyAsphaltModel = NULL;
	}
	if (mPhySideWalkModel != NULL)
	{
		modelLoader::removeFromCache(mPhySideWalkModel);
		mPhySideWalkModel->releaseModel();
		delete mPhySideWalkModel;
		mPhySideWalkModel = NULL;
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::loadStaticResources()
{
	mGemBillboard = new billboard(3.0f, 3.0f);
	mGemBillboard->addTexture("assets/textures/gema.png");	
	mGemBillboard->setActiveTextureIndex(0);
	mGemBillboard->setBlendType(BlendType_ONE);
	mGemBillboard->createGPUdatas();


	mNitro1Billboard = new billboard(3.0f, 3.0f);
	mNitro1Billboard->addTexture("assets/textures/nitro1.jpg");	
	mNitro1Billboard->setActiveTextureIndex(0);
	mNitro1Billboard->setBlendType(BlendType_ONE);
	mNitro1Billboard->createGPUdatas();

	mNitro2Billboard = new billboard(3.0f, 3.0f);
	mNitro2Billboard->addTexture("assets/textures/nitro2.jpg");	
	mNitro2Billboard->setActiveTextureIndex(0);
	mNitro2Billboard->setBlendType(BlendType_ONE);
	mNitro2Billboard->createGPUdatas();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::load(GameMode mode, std::string levelPath)
{
	LOGE("terrain load started");


	matrix scaleMat;
	scaleMat.scale(gTerrainScale);

	mLaneWidth = 5.0f * gTerrainScale;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	engine::getInstance()->mSoundManager->clearMediaPlayer();

	switch (app->mGameModeManager->mCurrentTrackIndex)
	{
	case 0:
		mActiveSceneConfiguration.setScene(SceneName_CHICAGO);
		engine::getInstance()->mSoundManager->addMedia("assets/sounds/gameback_chicago.wav");
		break;
	case 1:
		mActiveSceneConfiguration.setScene(SceneName_ROME);
		engine::getInstance()->mSoundManager->addMedia("assets/sounds/gameback_rome.wav");
		break;
	case 2:
		mActiveSceneConfiguration.setScene(SceneName_LONDON);
		engine::getInstance()->mSoundManager->addMedia("assets/sounds/gameback_london.wav");
		break;
	case 3:
		mActiveSceneConfiguration.setScene(SceneName_SAHARA);
		engine::getInstance()->mSoundManager->addMedia("assets/sounds/gameback_sahara.wav");
		break;
	default:
		mActiveSceneConfiguration.setScene(SceneName_CHICAGO);
		engine::getInstance()->mSoundManager->addMedia("assets/sounds/gameback_chicago.wav");
		break;
	}
	 	


	if (mActiveSceneConfiguration.mActiveLevel == SceneName_CHICAGO)
	{
		mRoadModel  = modelLoader::load("assets/levels/chicago/ch_roads_indexed.MSA");
		
		mGroundModel = modelLoader::load("assets/levels/chicago/ch_ground.MSA");

		mBuildingModels =  modelLoader::load("assets/levels/chicago/ch_buildings.MSA");

		mBuildingModelsWithAlpha =  modelLoader::load("assets/levels/chicago/ch_bridge.MSA");
	
		mTransparentModels =  modelLoader::load("assets/levels/chicago/ch_signs.MSA");
		
		mHighDiffuseAtNightModels =  modelLoader::load("assets/levels/chicago/ch_finishflag.MSA");
		
		mPhyAsphaltModel = modelLoader::load("assets/levels/chicago/ch_roadAsphaltPhy.MSA");

		mPhySideWalkModel = modelLoader::load("assets/levels/chicago/ch_roadSideWalkPhy.MSA");
	

		if (app->mGameModeManager->mCurrentTrackDirection == 0)
			loadTracks("assets/levels/chicago/ch_track.tck");
		else
			loadTracks("assets/levels/chicago/ch_trackreverse.tck");

	}
	else if (mActiveSceneConfiguration.mActiveLevel == SceneName_ROME)
	{

		mRoadModel  = modelLoader::load("assets/levels/rome/ro_roads_indexed.MSA");
	
		mGroundModel = modelLoader::load("assets/levels/rome/ro_ground.MSA");
		
		mBuildingModels =  modelLoader::load("assets/levels/rome/ro_buildings.MSA");

		mBuildingModelsWithDayLamp =  modelLoader::load("assets/levels/rome/ro_tunnel.MSA");
		
		mTransparentModels =  modelLoader::load("assets/levels/rome/ro_signs.MSA");
		
		mHighDiffuseAtNightModels =  modelLoader::load("assets/levels/rome/ro_finishflag_col_vat.MSA");
		
		mPhyAsphaltModel = modelLoader::load("assets/levels/rome/ro_roadAsphaltPhy.MSA");
		mPhySideWalkModel = modelLoader::load("assets/levels/rome/ro_roadSideWalkPhy.MSA");
		
		if (app->mGameModeManager->mCurrentTrackDirection == 0)
			loadTracks("assets/levels/rome/ro_track.tck");
		else
			loadTracks("assets/levels/rome/ro_trackreverse.tck");
		
		
	}
	else if (mActiveSceneConfiguration.mActiveLevel == SceneName_LONDON)
	{

		mRoadModel  = modelLoader::load("assets/levels/london/lo_roads_indexed.MSA");
	
		mGroundModel = modelLoader::load("assets/levels/london/lo_ground.MSA");
		
		mRiverModel = modelLoader::load("assets/levels/london/lo_river.MSA");
		
		mBuildingModels =  modelLoader::load("assets/levels/london/lo_buildings.MSA");

		mTransparentModels =  modelLoader::load("assets/levels/london/lo_signs.MSA");
	
		mHighDiffuseAtNightModels =  modelLoader::load("assets/levels/london/lo_finishflag.MSA");

		mPhyAsphaltModel = modelLoader::load("assets/levels/london/lo_roadAsphaltPhy.MSA");
		mPhySideWalkModel = modelLoader::load("assets/levels/london/lo_roadSideWalkPhy.MSA");


		if (app->mGameModeManager->mCurrentTrackDirection == 0)
			loadTracks("assets/levels/london/lo_track.tck");
		else
			loadTracks("assets/levels/london/lo_trackreverse.tck");

	}
	else if (mActiveSceneConfiguration.mActiveLevel == SceneName_SAHARA)
	{

		mRoadModel  = modelLoader::load("assets/levels/sahara/sa_roads_indexed.MSA");
	
		mGroundModel = modelLoader::load("assets/levels/sahara/sa_ground.MSA");
	
		mRiverModel = modelLoader::load("assets/levels/sahara/sa_river.MSA");
		
		mTransparentModels =  modelLoader::load("assets/levels/sahara/sa_signs.MSA");
	
		mBuildingModelsWithAlpha =  modelLoader::load("assets/levels/sahara/sa_trees.MSA");

		mHighDiffuseAtNightModels =  modelLoader::load("assets/levels/sahara/sa_finishflag.MSA");

		mPhyAsphaltModel = modelLoader::load("assets/levels/sahara/sa_roadAsphaltPhy.MSA");
		mPhySideWalkModel = modelLoader::load("assets/levels/sahara/sa_roadSideWalkPhy.MSA");

		if (app->mGameModeManager->mCurrentTrackDirection == 0)
			loadTracks("assets/levels/sahara/sa_track.tck");
		else
			loadTracks("assets/levels/sahara/sa_trackreverse.tck");

		
	}

	mRoadModel->setTransform(scaleMat);
	mRoadModel->applytransformToVertices();

	mGroundModel->setTransform(scaleMat);
	mGroundModel->applytransformToVertices();

	mPhyAsphaltModel->setTransform(scaleMat);
	mPhyAsphaltModel->applytransformToVertices();

	mPhySideWalkModel->setTransform(scaleMat);
	mPhySideWalkModel->applytransformToVertices();

	if (mBuildingModels != NULL)
		mBuildingModels->setTransform(scaleMat);

	if (mBuildingModelsWithAlpha != NULL)
		mBuildingModelsWithAlpha->setTransform(scaleMat);

	if (mTransparentModels != NULL)
	{
		mTransparentModels->setTransparent(true);
		for (int i = 0; i < mTransparentModels->mMeshList.size(); i++)
		{
			mTransparentModels->mMeshList[i]->mLightingEnable = false;	
			mTransparentModels->mMeshList[i]->mBlendType = mActiveSceneConfiguration.mSignBlendType;
		}
		
		mTransparentModels->setTransform(scaleMat);
	}

	if (mHighDiffuseAtNightModels != NULL)
		mHighDiffuseAtNightModels->setTransform(scaleMat);

	if (mBuildingModelsWithDayLamp != NULL)
		mBuildingModelsWithDayLamp->setTransform(scaleMat);

	if (mRiverModel != NULL)
	{
		mRiverModel->setTransform(scaleMat);
		mRiverModel->applytransformToVertices();
	}
	
	refreshMiscObjects(true);

	LOGE("tr size: %i", mTrackPoints.size());

#ifdef IS_PC
	// -15 , false
	// 15, true
	/*exportPaths(mRoadModel, vec3(-15,0,0), false);
	exportPaths(mRoadModel, vec3(35,0,0), true);
	//exportPhyRoads(mRoadModel);
	exportLightMap();*/
	
#endif

	
	app->mGameModeManager->mLapTrackCount = mTrackPoints.size();	

	
	onSurfaceCrated(true);

	int facecount = 0;
	for (int i = 0; i < mRoadModel->getNumberOfMeshes(); i++)
	{
		facecount += mRoadModel->getMesh(i)->getNumberOfFaces();
	}
	for (int i = 0; i < mGroundModel->getNumberOfMeshes(); i++)
	{
		facecount += mGroundModel->getMesh(i)->getNumberOfFaces();
	}
	if (mRiverModel != NULL)
	for (int i = 0; i < mRiverModel->getNumberOfMeshes(); i++)
	{
		facecount += mRiverModel->getMesh(i)->getNumberOfFaces();
	}
	if (mBuildingModelsWithAlpha != NULL)
	for (int i = 0; i < mBuildingModelsWithAlpha->getNumberOfMeshes(); i++)
	{
		facecount += mBuildingModelsWithAlpha->getMesh(i)->getNumberOfFaces();
	}
	if (mBuildingModelsWithDayLamp != NULL)
	for (int i = 0; i < mBuildingModelsWithDayLamp->getNumberOfMeshes(); i++)
	{
		facecount += mBuildingModelsWithDayLamp->getMesh(i)->getNumberOfFaces();
	}	
	if (mBuildingModels != NULL)
	for (int i = 0; i < mBuildingModels->getNumberOfMeshes(); i++)
	{
		facecount += mBuildingModels->getMesh(i)->getNumberOfFaces();
	}	
	for (int i = 0; i < mTransparentModels->getNumberOfMeshes(); i++)
	{
		facecount += mTransparentModels->getMesh(i)->getNumberOfFaces();
	}	
	for (int i = 0; i < mHighDiffuseAtNightModels->getNumberOfMeshes(); i++)
	{
		facecount += mHighDiffuseAtNightModels->getMesh(i)->getNumberOfFaces();
	}	
	

	LOGE("terrain load ended");
	//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::refreshMiscObjects(bool firstLap)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);


	mMiscObjects.clear();

	bool ignoremiscobjects = false;
	if (app->mGameModeManager->mCurrentGameMode == CAREER_RACE_MODE)
	{
		gameLevel currentLevel = careerFactory::getLevel(app->mCurrentCareerLevel);
		if (currentLevel.mChallengeType == ChallengeType_TUTORIAL)
		{
			ignoremiscobjects = true;
		}
	}

	if (!ignoremiscobjects)
	{
		int nitroindex1 = (mTrackPoints.size() * 1) / 6;
		vec3 pos = getTrackPoint(nitroindex1).mCoord;
		vec3 side = getTrackPoint(nitroindex1).mSide;

		mMiscObjects.push_back(std::pair<vec3, int>(pos, 1));
		pos = pos + side * 7.5 * gTerrainScale;
		mMiscObjects.push_back(std::pair<vec3, int>(pos, 1));
		pos = pos - side * 15.0 * gTerrainScale;
		mMiscObjects.push_back(std::pair<vec3, int>(pos, 1));

		int nitroindex2 = (mTrackPoints.size() * 3) / 6;

		pos = getTrackPoint(nitroindex2).mCoord;
		side = getTrackPoint(nitroindex2).mSide;

		mMiscObjects.push_back(std::pair<vec3, int>(pos, 2));
		pos = pos + side * 7.5 * gTerrainScale;
		mMiscObjects.push_back(std::pair<vec3, int>(pos, 2));
		pos = pos - side * 15.0 * gTerrainScale;
		mMiscObjects.push_back(std::pair<vec3, int>(pos, 2));


		int nitroindex3 = (mTrackPoints.size() * 5) / 6;

		pos = getTrackPoint(nitroindex3).mCoord;
		side = getTrackPoint(nitroindex3).mSide;

		mMiscObjects.push_back(std::pair<vec3, int>(pos, 1));
		pos = pos + side * 7.5 * gTerrainScale;
		mMiscObjects.push_back(std::pair<vec3, int>(pos, 1));
		pos = pos - side * 15.0 * gTerrainScale;
		mMiscObjects.push_back(std::pair<vec3, int>(pos, 1));

		if (firstLap)
		{
			if (app->mProfile->mTotalRaceCount % 10 == 9 && app->mGameModeManager->mCurrentGameMode != ONLINE_RACE_MODE)
			{
				int gemindex = (mTrackPoints.size() * 4) / 6;

				pos = getTrackPoint(gemindex).mCoord;
				side = getTrackPoint(gemindex).mSide;

				int r = rand() % 2;
				if (r == 0)
					pos = pos + side * 2.5 * gTerrainScale;
				else
					pos = pos - side * 2.5 * gTerrainScale;
				mMiscObjects.push_back(std::pair<vec3, int>(pos, 3));
			
			}
		}
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void Terrain::generateLevel(GameMode mode, bool initial)
{
	LOGE("generate level started");

	mPhyAsphaltModel->setPhysicalDefinition(TrianglePhysicalMesh);
	mPhySideWalkModel->setPhysicalDefinition(TrianglePhysicalMesh);

	engine::getInstance()->mPhysics->addModel(mPhySideWalkModel, 8, 13);
	engine::getInstance()->mPhysics->addModel(mPhyAsphaltModel, 1, 12);
	
	
	LOGE("generate level ended");
}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
void Terrain::renderMisc()
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();
	vec3 lightDir = engine::getInstance()->mRenderer->mScene->mLightDirection;
	float ambient = engine::getInstance()->mRenderer->mScene->mAmbient;
	vec3 lightColor = renderer::getInstance()->mScene->mLightColor;

	for (int i = 0; i < mMiscObjects.size(); i++)
	{
		int type = mMiscObjects[i].second;
		vec3 pos = mMiscObjects[i].first;

		vec3 userPos(app->mUserCar->getVehicle()->mActorTransform.m[12], app->mUserCar->getVehicle()->mActorTransform.m[13], app->mUserCar->getVehicle()->mActorTransform.m[14]);

		vec3 dif = userPos - pos;
		float len = dif.length();

		if (len < gMiscDistance)
		{
			if (type == 1)
			{
				pos.y += 1.0f;

				mNitro1Billboard->setPos(pos);
				mNitro1Billboard->render(renderer::getInstance()->mScene->getCamera());
			}
			if (type == 2)
			{
				pos.y += 1.0f;

				mNitro2Billboard->setPos(pos);
				mNitro2Billboard->render(renderer::getInstance()->mScene->getCamera());
			}
			if (type == 3)
			{
				pos.y += 0.95f;

				mGemBillboard->setPos(pos);
				mGemBillboard->render(renderer::getInstance()->mScene->getCamera());
			}
		}

	}

}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
vec4 Terrain::getLightMapCoords()
{
	return mActiveSceneConfiguration.mLightMapCoords;
}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
float Terrain::getRoadHeight()
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	if (app->mCurrentStatus == UltimateRaceApp::MenuStatus)
	{
		return 0.02f;
	}
	return mActiveSceneConfiguration.mRoadHeight;
}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
texture* Terrain::getLightMapTexture()
{
	return mLightMapTexture;
}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
texture* Terrain::getMiniMapTexture()
{
	return mMiniMapTexture;
}
//--------------------------------------------------------------------------------------
//
//-------------------------------------------------------------------------------------
void Terrain::render()
{
	
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	vec3 lightColor = renderer::getInstance()->mScene->mLightColor;

	vec3 locallightcolor = lightColor;
	vec3 roadlightcolor = vec3(1.05, 1.05, 1.0);
	vec3 highDiffuseColor = lightColor;
	if (app->mGameModeManager->mDayNight == 1)
	{
		locallightcolor = locallightcolor + vec3(0.2, 0.2, 0.2);
	    roadlightcolor = vec3(0.8, 0.8, 0.8);
		highDiffuseColor = vec3(1.0, 1.0, 1.0);
	
	}

	


	camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();
	vec3 lightDir = engine::getInstance()->mRenderer->mScene->mLightDirection;
	float ambient = engine::getInstance()->mRenderer->mScene->mAmbient;
	float highAmbientColor = ambient;
	if (app->mGameModeManager->mDayNight == 1)
	{
		highAmbientColor = 0.8; // todo give a decision if need to reduce

	}


	if (app->mGameModeManager->mDayNight == 1)
	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
	
	//render finish flag
	mHighDiffuseAtNightModels->render(cam, lightDir, highAmbientColor, highDiffuseColor);	
	
	if (app->mGameModeManager->mDayNight == 1)
	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);

	
	//if (app->mGameModeManager->mDayNight == 0)	
		//shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
	
	//render buildings
	if (mBuildingModels != NULL)
	{
		mBuildingModels->mMeshList[0]->activateProgram();
	
		if (app->mGameModeManager->mDayNight == 0)
			uOpenLamp->setValue(0.0f);
		else
			uOpenLamp->setValue(1.0f);

		mBuildingModels->render(cam, lightDir, ambient, locallightcolor);	
	


		if (mBuildingModelsWithAlpha != NULL)
			mBuildingModelsWithAlpha->render(cam, lightDir, ambient, locallightcolor);	

		if (mBuildingModelsWithDayLamp != NULL)
		{
			mBuildingModelsWithDayLamp->mMeshList[0]->activateProgram();
			uOpenLamp->setValue(1.0f);
			mBuildingModelsWithDayLamp->render(cam, lightDir, ambient, vec3(0.45, 0.45, 0.45));
		}
	}
	

	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);

	// render trees
	if (mBuildingModelsWithAlpha != NULL && mActiveSceneConfiguration.mActiveLevel == SceneName_SAHARA)
		mBuildingModelsWithAlpha->render(cam, lightDir, ambient, locallightcolor);	

	
	//render roads
	mRoadModel->mMeshList[0]->activateProgram();
	uLightMapCoordsRoad->setValue(mActiveSceneConfiguration.mLightMapCoords);
	uEyePosRoad->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));
	
	if (app->mGameModeManager->mDayNight == 0)
		uOpenLampRoad->setValue(0.0f);
	else
		uOpenLampRoad->setValue(1.0f);	
	
	mRoadModel->mMeshList[0]->render(cam, lightDir, ambient, roadlightcolor);


	mRoadModel->mMeshList[1]->activateProgram();
	uLightMapCoordsTerrain->setValue(mActiveSceneConfiguration.mLightMapCoords);

	if (app->mGameModeManager->mDayNight == 0)
		uOpenLampTerrain->setValue(0.0f);
	else
		uOpenLampTerrain->setValue(1.0f);	

	mRoadModel->mMeshList[1]->render(cam, lightDir, ambient, roadlightcolor);
	//render ground
	mGroundModel->mMeshList[0]->activateProgram();
	uLightMapCoordsTerrain->setValue(mActiveSceneConfiguration.mLightMapCoords);

	if (app->mGameModeManager->mDayNight == 0)
		uOpenLampTerrain->setValue(0.0f);
	else
		uOpenLampTerrain->setValue(1.0f);	

	mGroundModel->render(cam, lightDir, ambient, roadlightcolor);
	
	//render river
	if (mRiverModel != NULL)
	{
		mRiverModel->mMeshList[0]->activateProgram();
		uRiverLightMapCoords->setValue(mActiveSceneConfiguration.mLightMapCoords);

		uEyePosUniform->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));

		mRiverTextureTimer += renderer::getInstance()->mDeltaTime * 60.0f;
		if (mRiverTextureTimer >= 31.9999)
		{
			mRiverTextureTimer = 0.0f;
		}

		int index = mRiverTextureTimer;

		mRiverModel->mMeshList[0]->activateTexture(0, mRiverTextures[index]->getTextureID(), false);

		mRiverModel->mMeshList[0]->activateTexture(2, engine::getInstance()->mRenderer->mScene->mSkyBox->mOuterTextureID, true);

		mRiverModel->mMeshList[0]->render(cam, lightDir, ambient * 0.5, roadlightcolor);

		mRiverModel->mMeshList[0]->deactivateTexture(0, false);

		mRiverModel->mMeshList[0]->deactivateTexture(2, true);

	}


	


	shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);

	// render signs
	mTransparentModels->mMeshList[0]->activateProgram();
	uTime->setValue(app->mGameModeManager->mRaceTimer * 2.0f);
	uSignColor->setValue(mActiveSceneConfiguration.mSignColor);
	mTransparentModels->renderOrderedInstances(cam, lightDir, ambient, locallightcolor);
	
	if (app->mGameModeManager->mDayNight == 0)
		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int Terrain::isInside(int index1, int index2, vec3 pos)
{
	if (index1 < 0)
	{
		index1 += mTrackPoints.size();
	}

	if (mathUtil::distance(getTrackPoint(index1).mCoord, pos) < 2.0)
		return index1;

	if (mathUtil::distance(getTrackPoint(index2).mCoord, pos) < 2.0)
		return index2;

	float y1, y2;
	{
		int i1 = index1 - 1;
		int i2 = index1;

		vec3 p1 = getTrackPoint(i1).mCoord;
		vec3 p2 = getTrackPoint(i2).mCoord;

		vec3 d = p2 - p1;
		vec3 side(d.x, 0.0, d.z);
		side.normalize();

		float c = -(side.x * p2.x + side.z * p2.z);
		y1 = side.x * pos.x + side.z * pos.z + c;
	}
	{
		int i1 = index2 - 1;
		int i2 = index2;

		vec3 p1 = getTrackPoint(i1).mCoord;
		vec3 p2 = getTrackPoint(i2).mCoord;

		vec3 d = p2 - p1;
		vec3 side(d.x, 0.0, d.z);
		side.normalize();

		float c = -(side.x * p2.x + side.z * p2.z);
		y2 = side.x * pos.x + side.z * pos.z + c;
	}


	if (y1 == 0.0)
		return index1;

	if (y2 == 0.0)
		return index2;

	if (y1 > 0.0 && y2 < 0.0)
		return index1;

	if (y1 < 0.0 && y2 > 0.0)
		return index1;

	return -1;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int Terrain::getLane(float yanalDistance)
{
	int ret = 0;

	if (yanalDistance >= 0.0 && yanalDistance < mLaneWidth)
		ret = 1;
	else if (yanalDistance >= mLaneWidth && yanalDistance < 2.0 * mLaneWidth)
		ret = 2;
	else if (yanalDistance >= 2.0 * mLaneWidth && yanalDistance < 3.0 * mLaneWidth)
		ret = 3;
	else if (yanalDistance < 0.0 && yanalDistance >= -mLaneWidth)
		ret = -1;
	else if (yanalDistance < -mLaneWidth && yanalDistance >=  2.0 * -mLaneWidth)
		ret = -2;
	else if (yanalDistance < 2.0 * -mLaneWidth && yanalDistance >=  3.0 * -mLaneWidth)
		ret = -3;
	return ret;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
SceneConfiguration::SceneConfiguration()
{
	clear();
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void SceneConfiguration::clear()
{
	mActiveLevel = SceneName_CHICAGO;
	mSideWalkMeshid = 1;
	mAsphalthMeshid = 0;
	mMiddleSidaWalkH = 0.0;
	mRoadHeight = 0.0;
	mLightMapTextureName = "";
	mMiniMapTextureName = "";
	mLightMapCoords.set(0,0,0,0);
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void SceneConfiguration::setScene(SceneName name)
{
	mActiveLevel = name;


	switch (mActiveLevel)
	{
	case SceneName_CHICAGO:
		mSideWalkMeshid = 1;
		mAsphalthMeshid = 0;
		mMiddleSidaWalkH = -0.02; // to increase sidewalk height
		mRoadHeight = -0.283414 + 0.015; // add bias 
		mLightMapCoords.set(-652.742, -1774.04, 2613.464, 2613.464); // bottomleft x, z, width,height
		mLightMapTextureName = "assets/textures/lightmap_chicago.lr8";
		mMiniMapTextureName = "assets/textures/minimap_chicago.png";
		mSignColor = vec3(1.0, 0.094, 0.0);
		mSignBlendType = 1;
		break;
	case SceneName_ROME:
		mSideWalkMeshid = 1;
		mAsphalthMeshid = 0;
		mMiddleSidaWalkH = 0.4; // to increase sidewalk height
		mRoadHeight = 0.39277 + 0.015; // add bias 
		mLightMapCoords.set(-1479.928, -1983.625, 2613.464, 2613.464); // bottomleft x, z, width,height
		mLightMapTextureName = "assets/textures/lightmap_rome.lr8";
		mMiniMapTextureName = "assets/textures/minimap_rome.png";	
		mSignColor = vec3(0.2, 0.8, 1.0);
		mSignBlendType = 1;
		break;
	case SceneName_LONDON:
		mSideWalkMeshid = 1;
		mAsphalthMeshid = 0;
		mMiddleSidaWalkH = 0.4; // to increase sidewalk height
		mRoadHeight = 0.22877 + 0.015; // add bias 
		mLightMapCoords.set(-1752.742, -1474.04, 2613.464, 2613.464); // bottomleft x, z, width,height
		mLightMapTextureName = "assets/textures/lightmap_london.lr8";
		mMiniMapTextureName = "assets/textures/minimap_london.png";
		mSignColor = vec3(1.0, 0.25, 0.0);	
		mSignBlendType = 1;
		break;
	case SceneName_SAHARA:
		mSideWalkMeshid = 1;
		mAsphalthMeshid = 0;
		mMiddleSidaWalkH = 0.5; // to increase sidewalk height
		mRoadHeight = 0.472 + 0.015; // add bias 
		mLightMapCoords.set(-1052.742, -1674.04, 2613.464, 2613.464); // bottomleft x, z, width,height
		mLightMapTextureName = "assets/textures/lightmap_sahara.lr8";
		mMiniMapTextureName = "assets/textures/minimap_sahara.png";	
		//mSignColor = vec3(0.5, 1.0, 0.0);
		mSignBlendType = 0;
		mSignColor = vec3(0.2, 0.8, 1.0);
		//mSignBlendType = 1;
		break;
	default:
		break;
	}

	mRoadHeight *= gTerrainScale;
	mLightMapCoords.x *= gTerrainScale;
	mLightMapCoords.y *= gTerrainScale;
	mLightMapCoords.z *= gTerrainScale;
	mLightMapCoords.w *= gTerrainScale;

}
