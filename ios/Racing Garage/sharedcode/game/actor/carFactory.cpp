
#include "carFactory.h"
#include "../../msA/Graphics/modelLoader.h"
#include "../../msA/Graphics/shaderDB.h"
#include "../../msA/Graphics/drawable.h"
#include "../../msA/util/mathUtil.h"
#include "../../msA/util/bitmapInterface.h"
#include "../UltimateRaceApp.h"
#include <sstream>

modelBasement* gNitroEffect;
dynamicModelBasement* gShadowEffect;
dynamicModelBasement* gNeonEffect;
dynamicModelBasement* gHeadLightEffect;


billboard* gOrderBillboard;
billboard* gAvatarBillboard;

texture* gWhiteTexture = NULL;


program* gMetalicProgram;
program* gLampProgram;
bool gSurfaceCreated = false;
bool gPlateNeedsRefresh = false;
std::string gPlateText;

bitmapInterface *gPlateBitmap;
CBitmapFont* gPlateFont;

std::vector<model*> gChassisModels;
std::vector<model*> gLeftWheelModels;
std::vector<model*> gRightWheelModels;
std::vector<model*> gBackLeftWheelModels;
std::vector<model*> gBackRightWheelModels;
std::vector<bool> gChassisModelsGPUCreated;


GLuint gPlateTexture = 0;


float gBaseMaxSpeeds[MAX_MODEL_NUMBER];
float gBaseAccelerations[MAX_MODEL_NUMBER];
float gBaseHandlings[MAX_MODEL_NUMBER];
float gBaseNitros[MAX_MODEL_NUMBER];



//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::setSurfaceDirty()
{
	gSurfaceCreated = false;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
modelBasement* carFactory::getNitroEffect()
{
	return gNitroEffect;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
dynamicModelBasement* carFactory::getShadowEffect()
{
	return gShadowEffect;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
dynamicModelBasement* carFactory::getHeadLightEffect()
{
	return gHeadLightEffect;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
dynamicModelBasement* carFactory::getNeonEffect()
{
	return gNeonEffect;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
texture* carFactory::getEmptyTexture()
{
	return gWhiteTexture;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
billboard* carFactory::getOrderBillboard()
{
	return gOrderBillboard;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
billboard* carFactory::getAvatarBillboard()
{
	return gAvatarBillboard;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
GLuint carFactory::getPlateTexture()
{
	return gPlateTexture;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float carFactory::getBaseMaxSpeed(CAR_MODEL type)
{
	return gBaseMaxSpeeds[type];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float carFactory::getBaseAcceleration(CAR_MODEL type)
{
	return gBaseAccelerations[type];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float carFactory::getBaseHandling(CAR_MODEL type)
{
	return gBaseHandlings[type];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
float carFactory::getBaseNitro(CAR_MODEL type)
{
	return gBaseNitros[type];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
program* carFactory::getLampProgram()
{
	return gLampProgram;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
program* carFactory::getMetalicProgram()
{
	return gMetalicProgram;
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::clearPlateTexture()
{
	// todo bunu bir debug et acaba release deyince sikintimi var
	gPlateTexture = 0;
	
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::changePlateTexture(std::string plateText)
{
	gPlateText = plateText;
	
	if (gPlateTexture != 0)
	{
		glDeleteTextures( 1, &gPlateTexture );
	}


	if (gSurfaceCreated)
	{
		createPlateTextureFromBMP();
	}
	else
	{
		gPlateNeedsRefresh = true;
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::createPlateTextureFromBMP()
{
	gPlateNeedsRefresh = false;
	gPlateBitmap->load("assets/textures/emptyplate.bmp");

	float w, h;
	gPlateFont->getTextSize(gPlateText, &w, &h);

	int xoff = (256 - w) / 2;
	int yoff = (60 - h) / 2;

	if (xoff < 0)
		xoff = 0;

	if (yoff < 0)
		yoff = 0;

	gPlateFont->PrintToBitmapInterface(gPlateText,xoff,yoff,0,0,0,1,gPlateBitmap);

	gPlateBitmap->reloadGPUTexture();

	gPlateTexture = gPlateBitmap->textureId;
	/*for (int i = 0; i < gChassisModels.size(); i++)
	{
		model* chasisModel = gChassisModels[i];
		mesh* me = chasisModel->getMesh("plaka");
		if (me == NULL)
		{
			LOGE("plaka mesh not found in model :%s", chasisModel->getModelFileName());
		}
		else
		{
			texture* text = new texture;
			text->setTextureID(gPlateBitmap->textureId);
			me->setTexture(0, text);
		}
	}*/
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::clearDirtyPlate()
{
	if (gPlateNeedsRefresh)
	{
		createPlateTextureFromBMP();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::releaseUnnecessaryTextures(std::vector<CAR_MODEL> usedtypes)
{
	for (int i = 0; i < gChassisModels.size(); i++)
	{
		bool used = false;

		for (int j = 0; j < usedtypes.size(); j++)
		{
			int index = usedtypes[j];
			if (usedtypes[j] >= TOYOTA_CORALLA)
			{
				index -= 1;
			}

			if (i == index)
			{
				used = true;
				break;
			}
		}

		if (!used && gChassisModelsGPUCreated[i] && !gChassisModels[i]->isTexturesDirty()) // yuklenmis, daha once release edilmemis ve yarista yok
		{
			gChassisModels[i]->releaseTextures();
		}
	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::loadGPUResForType(CAR_MODEL type)
{
	int index = type;
	if (type >= TOYOTA_CORALLA)
	{
		index -= 1;
	}
	if (!gChassisModelsGPUCreated[index])
	{
		if (gChassisModels[index]->getMesh("plaka") != NULL)
		{
			gChassisModels[index]->getMesh("plaka")->mTexture1Overrided = true;
		}
		gChassisModels[index]->createGPUdatas();

		gLeftWheelModels[index]->createGPUdatas();
		gRightWheelModels[index]->createGPUdatas();

		if(gBackLeftWheelModels[index] != NULL)
		{				
			gBackLeftWheelModels[index]->createGPUdatas();
			gBackRightWheelModels[index]->createGPUdatas();
		}
		gChassisModelsGPUCreated[index] = true;

	}
	else if (gChassisModels[index]->isTexturesDirty())
	{
		gChassisModels[index]->restoreTextures();
	}
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::onSurfaceCreated()
{

	for (int i = 0; i < gChassisModelsGPUCreated.size(); i++)
	{
		gChassisModelsGPUCreated[i] = false;
	}

	gPlateFont->SetScreen(renderer::getInstance()->mWidth, renderer::getInstance()->mHeight);
	gPlateFont->Load("assets/fonts/plateFont.bff", false);

	gOrderBillboard->createGPUdatas();

	gAvatarBillboard->createGPUdatas();

	gNitroEffect->createGPUdatas();

	gShadowEffect->createGPUdatas();

	gHeadLightEffect->createGPUdatas();

	gNeonEffect->createGPUdatas();

	gWhiteTexture = fileManager::loadTexture("assets/textures/white.jpg");
	
	gMetalicProgram = shaderDB::createProgram(shaders::mVertexShaderMetalic, shaders::mFragmentShaderMetalic, 3);
	gLampProgram  = shaderDB::createProgram(shaders::mVertexShader, shaders::mFragmentShaderLamp, 3);

	for (int i = 0; i < gChassisModels.size(); i++)
	{
		model* chasisModel = gChassisModels[i];
		//////////////////////////////////////////////////////////////////////////////////////////////////
		mesh* me = chasisModel->getMesh("kasa");
		if (me == NULL)
		{
			LOGE("kasa mesh not found in model :%s", chasisModel->getModelFileName());
		}
		else
		{
			me->mTexture2Overrided = true;
			me->mTexture3Overrided = true;
			me->mTextureCount = 3;
			me->mProgram = gMetalicProgram->mProgramId;
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////
		me = chasisModel->getMesh("stop");
		if (me == NULL)
		{
			LOGE("stop mesh not found in model :%s", chasisModel->getModelFileName());
		}
		else
		{
			me->mProgram = gLampProgram->mProgramId;
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////
		me = chasisModel->getMesh("far");
		if (me == NULL)
		{
			LOGE("far mesh not found in model :%s", chasisModel->getModelFileName());
		}
		else
		{
			me->mProgram = gLampProgram->mProgramId;
		}
		//////////////////////////////////////////////////////////////////////////////////////////////////
		me = chasisModel->getMesh("plaka");
		if (me == NULL)
		{
			LOGE("plaka mesh not found in model :%s", chasisModel->getModelFileName());
		}
		else
		{
			me->mTexture1Overrided = true;			
		}

	}

	gSurfaceCreated = true;



}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::loadVehiclesForCache()
{
	

	gBaseMaxSpeeds[LOTUS_EVORA_GX] = 221.0f;
	gBaseMaxSpeeds[BMW_i8] = 239.0f;
	gBaseMaxSpeeds[RANGE_ROVER] = 262.0f;
	gBaseMaxSpeeds[JAGUAR_XKRS] = 273.0f;
	gBaseMaxSpeeds[ASTON_MARTIN_V12_VANTAGE] = 286.0f;
	gBaseMaxSpeeds[CHEVROLET_CORVETTE_C7] = 294.0f;
	gBaseMaxSpeeds[FORD_MUSTANG] = 302.0f;
	gBaseMaxSpeeds[PORSCHE_CARRERA_GT] = 308.0f;
	gBaseMaxSpeeds[SRT_VIPER] = 313.0f;
	gBaseMaxSpeeds[FORD_GT] = 320.0f;
	gBaseMaxSpeeds[FERRARI_F12_BERLINETTA] = 329.0f;
	gBaseMaxSpeeds[MERCEDES_SLR_MCLAREN] = 337.0f;
	gBaseMaxSpeeds[LAMBORGHINI_MURCIELAGO_LP670_4_SV] = 346.0f;
	gBaseMaxSpeeds[MCLAREN_P1] = 359.0f;
	gBaseMaxSpeeds[LAMBORGHINI_AVENTADOR_LP700_4] = 371.0f;
	gBaseMaxSpeeds[LA_FERRARI] = 380.0f;
	gBaseMaxSpeeds[HENNESSEY_VENOM_GT] = 394.0f;



	gBaseAccelerations[LOTUS_EVORA_GX] = 4.8f;
	gBaseAccelerations[BMW_i8] = 4.4f;
	gBaseAccelerations[RANGE_ROVER] = 4.5f;
	gBaseAccelerations[JAGUAR_XKRS] = 4.4f;
	gBaseAccelerations[ASTON_MARTIN_V12_VANTAGE] = 4.1f;
	gBaseAccelerations[CHEVROLET_CORVETTE_C7] = 4.2f;
	gBaseAccelerations[FORD_MUSTANG] = 3.26f;
	gBaseAccelerations[PORSCHE_CARRERA_GT] = 3.8f;
	gBaseAccelerations[SRT_VIPER] = 2.96f;
	gBaseAccelerations[FORD_GT] = 3.5f;
	gBaseAccelerations[FERRARI_F12_BERLINETTA] = 3.1f;
	gBaseAccelerations[MERCEDES_SLR_MCLAREN] = 3.4f;
	gBaseAccelerations[LAMBORGHINI_MURCIELAGO_LP670_4_SV] = 2.9f;
	gBaseAccelerations[MCLAREN_P1] = 2.8f;
	gBaseAccelerations[LAMBORGHINI_AVENTADOR_LP700_4] = 2.9f;
	gBaseAccelerations[LA_FERRARI] = 2.98f;
	gBaseAccelerations[HENNESSEY_VENOM_GT] = 3.05f;



	gBaseHandlings[LOTUS_EVORA_GX] = 1.198f;
	gBaseHandlings[BMW_i8] = 1.212f;
	gBaseHandlings[RANGE_ROVER] = 1.174f;
	gBaseHandlings[JAGUAR_XKRS] = 1.265f;
	gBaseHandlings[ASTON_MARTIN_V12_VANTAGE] = 1.211f;
	gBaseHandlings[CHEVROLET_CORVETTE_C7] = 1.223f;
	gBaseHandlings[FORD_MUSTANG] = 1.237f;
	gBaseHandlings[PORSCHE_CARRERA_GT] = 1.244f;
	gBaseHandlings[SRT_VIPER] = 1.252f;
	gBaseHandlings[FORD_GT] = 1.285f;
	gBaseHandlings[FERRARI_F12_BERLINETTA] = 1.248f;
	gBaseHandlings[MERCEDES_SLR_MCLAREN] = 1.265f;
	gBaseHandlings[LAMBORGHINI_MURCIELAGO_LP670_4_SV] = 1.277f;
	gBaseHandlings[MCLAREN_P1] = 1.332f;
	gBaseHandlings[LAMBORGHINI_AVENTADOR_LP700_4] = 1.295f;
	gBaseHandlings[LA_FERRARI] = 1.321f;
	gBaseHandlings[HENNESSEY_VENOM_GT] = 1.288f;



	gBaseNitros[LOTUS_EVORA_GX] = 25.0f;
	gBaseNitros[BMW_i8] = 20.0f;
	gBaseNitros[RANGE_ROVER] = 17.0f;
	gBaseNitros[JAGUAR_XKRS] = 19.0f;
	gBaseNitros[ASTON_MARTIN_V12_VANTAGE] = 21.0f;
	gBaseNitros[CHEVROLET_CORVETTE_C7] = 22.0f;
	gBaseNitros[FORD_MUSTANG] = 20.0f;
	gBaseNitros[PORSCHE_CARRERA_GT] = 27.0f;
	gBaseNitros[SRT_VIPER] = 24.0f;
	gBaseNitros[FORD_GT] = 28.0f;
	gBaseNitros[FERRARI_F12_BERLINETTA] = 26.0f;
	gBaseNitros[MERCEDES_SLR_MCLAREN] = 30.0f;
	gBaseNitros[LAMBORGHINI_MURCIELAGO_LP670_4_SV] = 28.0f;
	gBaseNitros[MCLAREN_P1] = 33.0f;
	gBaseNitros[LAMBORGHINI_AVENTADOR_LP700_4] = 31.0f;
	gBaseNitros[LA_FERRARI] = 34.0f;
	gBaseNitros[HENNESSEY_VENOM_GT] = 25.0f;


	
	
	gPlateBitmap = new bitmapInterface;
	gPlateFont = new CBitmapFont();

	gOrderBillboard = new billboard(1.75f, 1.75f); 
	gOrderBillboard->addTexture("assets/gui/images/1.png");
	gOrderBillboard->addTexture("assets/gui/images/2.png");
	gOrderBillboard->addTexture("assets/gui/images/3.png");
	gOrderBillboard->addTexture("assets/gui/images/4.png");
	gOrderBillboard->addTexture("assets/gui/images/5.png");
	gOrderBillboard->addTexture("assets/gui/images/6.png");
	gOrderBillboard->addTexture("assets/gui/images/7.png");

	gAvatarBillboard = new billboard(1.25f, 1.25f); 
	gAvatarBillboard->setFragmentShaderSource(shaders::mFragmentShaderDefaultAvatarSurface);
	gAvatarBillboard->setColor(vec3(1,0,0));
	gAvatarBillboard->addTexture("assets/gui/images/avatar.png");
	
	gNitroEffect = new modelBasement(0.75f, 1.5f, true);
	gNitroEffect->setEffectType(1);

	for (int i = 0; i < 25; i++)
	{
		std::stringstream ss;
		ss << "assets/textures/flame/tmp-";
		ss << i;
		ss << ".jpg";

		gNitroEffect->addTexture(ss.str());
	}

	
	gShadowEffect = new dynamicModelBasement();	
	gShadowEffect->setTextureName(0, "assets/textures/carshadow.png");

	gHeadLightEffect = new dynamicModelBasement();	
	gHeadLightEffect->setTextureName(0, "assets/textures/hglow.bmp");
	gHeadLightEffect->setBlendType(BlendType_ONE);
	gHeadLightEffect->mTwoSided = false;

	gNeonEffect = new dynamicModelBasement();	
	gNeonEffect->setTextureName(0, "assets/textures/neon.png");
	gNeonEffect->setFragmentShaderSource(shaders::mFragmentShaderNeon);
	gNeonEffect->setBlendType(BlendType_ONE);


	for (int i = 0; i < (int)MAX_TOTAL_MODEL_NUMBER; i++)
	{
		CAR_MODEL type = (CAR_MODEL)i;

		if (type == MAX_MODEL_NUMBER)		
			continue;
		

		model* chasisModel = NULL;
		model* leftWheel = NULL;
		model* rightWheel = NULL;
		model* leftBackWheel = NULL;
		model* rightBackWheel = NULL;

		switch (type)
		{
		case LOTUS_EVORA_GX:

			chasisModel = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case LA_FERRARI:

			chasisModel = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case JAGUAR_XKRS:

			chasisModel = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case ASTON_MARTIN_V12_VANTAGE:
			chasisModel = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case LAMBORGHINI_MURCIELAGO_LP670_4_SV:

			chasisModel = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case FORD_GT:

			chasisModel = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case BMW_i8:
			chasisModel = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;


		case MERCEDES_SLR_MCLAREN:
			chasisModel = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case PORSCHE_CARRERA_GT:

			chasisModel = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case HENNESSEY_VENOM_GT:

			chasisModel = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case SRT_VIPER:

			chasisModel = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case MCLAREN_P1:

			chasisModel = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;

		case FERRARI_F12_BERLINETTA:

			chasisModel = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;	

		case CHEVROLET_CORVETTE_C7:

			chasisModel = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftWheel = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;	

		case LAMBORGHINI_AVENTADOR_LP700_4:

			chasisModel = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			leftBackWheel = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_solarkateker.MSA");
			leftBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightBackWheel = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_sagarkateker.MSA");
			rightBackWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			break;	

		case FORD_MUSTANG:

			chasisModel = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);


			break;

		case RANGE_ROVER:

			chasisModel = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			

			break;

			
		case TOYOTA_CORALLA:

			chasisModel = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);


			break;

		case FORD_TRANSIT_CONNECT:

			chasisModel = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			break;
			
		case VW_GOLF:

			chasisModel = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			break;

		case PIAGGIO_PORTER:

			chasisModel = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_kasa.MSA");
			chasisModel->setPhysicalDefinition(ConvexPhysicalMesh);
			leftWheel = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_solteker.MSA");
			leftWheel->setPhysicalDefinition(ConvexPhysicalMesh);
			rightWheel = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_sagteker.MSA");
			rightWheel->setPhysicalDefinition(ConvexPhysicalMesh);

			break;

			
			



		};

		chasisModel->calculateBounds();
		leftWheel->calculateBounds();
		rightWheel->calculateBounds();

		chasisModel->setTransparent(false);
		leftWheel->setTransparent(false);
		rightWheel->setTransparent(false);

		gChassisModels.push_back(chasisModel);
		gChassisModelsGPUCreated.push_back(false);
		gLeftWheelModels.push_back(leftWheel);
		gRightWheelModels.push_back(rightWheel);


		//engine::getInstance()->mRenderer->mScene->addModel(chasisModel);
		//engine::getInstance()->mRenderer->mScene->addModel(leftWheel);
		//engine::getInstance()->mRenderer->mScene->addModel(rightWheel);
		if(leftBackWheel != NULL)
		{
			leftBackWheel->calculateBounds();
			rightBackWheel->calculateBounds();

			leftBackWheel->setTransparent(false);
			rightBackWheel->setTransparent(false);

			//engine::getInstance()->mRenderer->mScene->addModel(leftBackWheel);
			//engine::getInstance()->mRenderer->mScene->addModel(rightBackWheel);

			gBackLeftWheelModels.push_back(leftBackWheel);
			gBackRightWheelModels.push_back(rightBackWheel);
		}
		else
		{
			gBackLeftWheelModels.push_back(NULL);
			gBackRightWheelModels.push_back(NULL);
		}

	}

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carFactory::createCar(CAR_MODEL type, car* cr)
{


	switch (type)
	{


	case LOTUS_EVORA_GX:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lotus_Evora_GX/lotus_evora_gx_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.813, 0.33, 1.307));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.813, 0.33, 1.307));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.813, 0.33, -1.265));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.813, 0.33,-1.265));


		break;

	case LA_FERRARI:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/La_Ferrari/la_ferrari_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.85, 0.33, 1.383));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.85, 0.33, 1.383));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.827, 0.362, -1.283));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.827, 0.362,-1.283));


		break;

	case JAGUAR_XKRS:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Jaguar_XKRS/jaguar_xkrs_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.78, 0.348, 1.358));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.78, 0.348, 1.358));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.78, 0.348, -1.393));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.78, 0.348,-1.393));
		break;

	case ASTON_MARTIN_V12_VANTAGE:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Aston_Martin_V12_Vantage/Aston_Martin_V12_Vantage_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.793, 0.343, 1.279));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.793, 0.343, 1.279));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.785, 0.343, -1.298));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.785, 0.343,-1.298));



		break;

	case LAMBORGHINI_MURCIELAGO_LP670_4_SV:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Murcielago_LP670_4_SV/Lamborghini_Murcielago_LP670_4_SV_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.815, 0.328, 1.257));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.815, 0.328, 1.257));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.86, 0.34, -1.408));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.86, 0.34,-1.408));


		break;


	case FORD_GT:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_GT/Ford_GT_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.777, 0.365, 1.237));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.777, 0.365, 1.237));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.784, 0.378, -1.471));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.784, 0.378,-1.471));


		break;

	case BMW_i8:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/BMW_i8/BMW_i8_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.823, 0.356, 1.412));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.823, 0.356, 1.412));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.823, 0.356, -1.443));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.823, 0.356,-1.443));



		break;

	case MERCEDES_SLR_MCLAREN:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/MB_SLR_McLaren/MB_SLR_McLaren_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.815, 0.333, 1.356));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.815, 0.333, 1.356));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.794, 0.333, -1.347));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.794, 0.333,-1.347));

		break;

	case PORSCHE_CARRERA_GT:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Porsche_Carrera_GT/Porsche_Carrera_GT_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.792, 0.339, 1.31));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.792, 0.339, 1.31));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.778, 0.357, -1.413));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.778, 0.357,-1.413));


		break;

	case HENNESSEY_VENOM_GT:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Hennessey_Venom_GT/Hennessey_Venom_GT_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.821, 0.31, 1.291));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.821, 0.31, 1.291));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.825, 0.334, -1.496));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.825, 0.334,-1.496));


		break;

	case SRT_VIPER:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/SRT_Viper/SRT_Viper_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.738, 0.329, 1.364));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.738, 0.329, 1.364));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.735, 0.366, -1.219));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.735, 0.366,-1.219));


		break;

	case MCLAREN_P1:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/McLaren_P1/McLaren_P1_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.776, 0.323, 1.175));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.776, 0.323, 1.175));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.792, 0.343, -1.444));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.792, 0.343,-1.444));


		break;

	case FERRARI_F12_BERLINETTA:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ferrari_F12_Berlinetta/Ferrari_F12_Berlinetta_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.83, 0.351, 1.391));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.83, 0.351, 1.391));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.76, 0.369, -1.432));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.76, 0.369,-1.432));


		break;

	case CHEVROLET_CORVETTE_C7:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Chevrolet_Corvette_C7/Chevrolet_Corvette_C7_sagarkateker.MSA");


			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.764, 0.349, 1.355));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.764, 0.349, 1.355));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.752, 0.363, -1.372));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.752, 0.363,-1.372));


		break;

	case LAMBORGHINI_AVENTADOR_LP700_4:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_solarkateker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Lamborghini_Aventador_LP700_4/Lamborghini_Aventador_LP700_4_sagarkateker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.851, 0.357, 1.262));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.851, 0.357, 1.262));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.829, 0.378, -1.451));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.829, 0.378,-1.451));


		break;

	case FORD_MUSTANG:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Mustang/Ford_Mustang_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.789, 0.354, 1.356));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.789, 0.354, 1.356));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.789, 0.354, -1.381));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.789, 0.354,-1.381));


		break;

	case RANGE_ROVER:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Range_Rover/Range_Rover_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.831, 0.384, 1.408));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.831, 0.384, 1.408));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.831, 0.384, -1.409));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.831, 0.384,-1.409));

		
		break;
		


	case TOYOTA_CORALLA:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Toyota_Corolla/Toyota_Corolla_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.766, 0.316, 1.328));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.766, 0.316, 1.328));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.766, 0.316, -1.34));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.766, 0.316,-1.34));
		break;

	case FORD_TRANSIT_CONNECT:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Ford_Transit_Connect/Ford_Transit_Connect_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.773, 0.314, 1.353));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.773, 0.314, 1.353));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.773, 0.314, -1.532));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.773, 0.314,-1.532));
		break;

	case VW_GOLF:

		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/VW_Golf/VW_Golf_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.759, 0.334, 1.3));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.759, 0.334, 1.3));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.759, 0.334, -1.378));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.759, 0.334,-1.378));
		break;

	case PIAGGIO_PORTER:
		
		cr->getCarGraphics()->mCarModel = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_kasa.MSA");
		cr->getCarGraphics()->mCarModel->setPhysicalDefinition(ConvexPhysicalMesh);

		cr->setVehicle(engine::getInstance()->mPhysics->createEmptyVehicle());

		cr->getVehicle()->setChassisModel(cr->getCarGraphics()->mCarModel);

		for (int i = 0; i < 4; i++)
		{
			if (i==0)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_solteker.MSA");
			if (i==1)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_sagteker.MSA");
			if (i==2)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_solteker.MSA");
			if (i==3)
				cr->getCarGraphics()->mWheelModels[i] = modelLoader::load("assets/models/cars/Piaggio_Porter/Piaggio_Porter_sagteker.MSA");

			cr->getCarGraphics()->mWheelModels[i]->setPhysicalDefinition(ConvexPhysicalMesh);
			cr->getVehicle()->setWheelModel((Vehicle::WheelIndexEnum)i, cr->getCarGraphics()->mWheelModels[i]);
		}

		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)0, vec3(-0.88, 0.4, 1.319));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)1, vec3(0.88, 0.4, 1.319));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)2, vec3(-0.88, 0.4, -1.358));
		cr->getVehicle()->setWheelOffset((Vehicle::WheelIndexEnum)3, vec3(0.88, 0.4,-1.358));

		
		break;


		

	};

	// driving attributes these values for base, user will override them
	if ((int)type < (int)MAX_MODEL_NUMBER)
	{
		cr->getVehicle()->setMaxSpeed(gBaseMaxSpeeds[type]);
		cr->getVehicle()->setAcceleration(gBaseAccelerations[type]);
		cr->getVehicle()->setHandling(gBaseHandlings[type]);
		cr->getVehicle()->setMaxNitro(gBaseNitros[type]);
	}


	cr->setCarModel(type);

	//////////////////////////////////////////////////////////////////////////////////////////////////
	cr->getCarGraphics()->mKasaMesh = cr->getCarGraphics()->mCarModel->getMesh("kasa");
	if (cr->getCarGraphics()->mKasaMesh == NULL)
	{		
		LOGE("kasa mesh not found in model :%s", cr->getCarGraphics()->mCarModel->getModelFileName());
	}
	else 
	{
		cr->getCarGraphics()->mKasaMesh->mTexture2Overrided = true;
		cr->getCarGraphics()->mKasaMesh->mTexture3Overrided = true;
		if(gSurfaceCreated)
		{
			cr->getCarGraphics()->mKasaMesh->mProgram = gMetalicProgram->mProgramId;
			cr->getCarGraphics()->uColor->getVariableFromProgram("uColor", gMetalicProgram);
			cr->getCarGraphics()->uNeonColor->getVariableFromProgram("uNeonColor", gMetalicProgram);
			cr->getCarGraphics()->uNeonHeightEpsilon->getVariableFromProgram("uNeonHeightEpsilon", gMetalicProgram);
			cr->getCarGraphics()->gEyePosUniformMetalic->getVariableFromProgram("uEyePos", gMetalicProgram);
			cr->getCarGraphics()->uLightMapCoords->getVariableFromProgram("uLightMapCoords", gMetalicProgram);
		}
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////
	cr->getCarGraphics()->mStopMesh = cr->getCarGraphics()->mCarModel->getMesh("stop");
	if (cr->getCarGraphics()->mStopMesh == NULL)
	{
		LOGE("stop mesh not found in model :%s", cr->getCarGraphics()->mCarModel->getModelFileName());
	}
	else if(gSurfaceCreated)
	{
		cr->getCarGraphics()->mStopMesh->mProgram = gLampProgram->mProgramId;
		cr->getCarGraphics()->uOpenLamp->getVariableFromProgram("uOpenLamp", gLampProgram);
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////
	//////////////////////////////////////////////////////////////////////////////////////////////////
	cr->getCarGraphics()->mFarMesh = cr->getCarGraphics()->mCarModel->getMesh("far");
	if (cr->getCarGraphics()->mFarMesh == NULL)
	{
		LOGE("far mesh not found in model :%s", cr->getCarGraphics()->mCarModel->getModelFileName());
	}
	else if(gSurfaceCreated)
	{
		cr->getCarGraphics()->mFarMesh->mProgram = gLampProgram->mProgramId;
	}
	//////////////////////////////////////////////////////////////////////////////////////////////////

	cr->getCarGraphics()->mPlakaMesh = cr->getCarGraphics()->mCarModel->getMesh("plaka");
	if (cr->getCarGraphics()->mPlakaMesh == NULL)
	{
		LOGE("plaka mesh not found in model :%s", cr->getCarGraphics()->mCarModel->getModelFileName());
	}
	else
	{
		cr->getCarGraphics()->mPlakaMesh->mTexture1Overrided = true;
	}

	if (gSurfaceCreated)
	{
		loadGPUResForType(type);
	}
}
