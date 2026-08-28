#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/uniform.h"
#include "../../msA/Graphics/modelBasement.h"
#include "../../msA/Graphics/dynamicmodelBasement.h"
#include "../../msA/Graphics/billboard.h"
#include "car.h"


class carFactory
{
	
public:


	static void loadGPUResForType(CAR_MODEL type);

	static void releaseUnnecessaryTextures(std::vector<CAR_MODEL> usedtypes);

	static void createCar(CAR_MODEL type, car* cr);
	
	static program* getMetalicProgram();

	static program* getLampProgram();

	static billboard* getOrderBillboard();

	static billboard* getAvatarBillboard();

	static modelBasement* getNitroEffect();

	static dynamicModelBasement* getShadowEffect();

	static dynamicModelBasement* getNeonEffect();	

	static dynamicModelBasement* getHeadLightEffect();		

	static void loadVehiclesForCache();

	static void onSurfaceCreated();

	static void clearPlateTexture();

	static void changePlateTexture(std::string plateText);

	static void createPlateTextureFromBMP();

	static void clearDirtyPlate();

	static float getBaseMaxSpeed(CAR_MODEL type);

	static float getBaseAcceleration(CAR_MODEL type);

	static float getBaseHandling(CAR_MODEL type);

	static float getBaseNitro(CAR_MODEL type);

	static void setSurfaceDirty();

	static texture* getEmptyTexture();

	static GLuint getPlateTexture();

};
