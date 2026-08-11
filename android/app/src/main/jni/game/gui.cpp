
#include "gui.h"
#include "../msA/Graphics/modelloader.h"
#include "../msA/Graphics/shaderDB.h"
#include <sstream>
#include "UltimateRaceApp.h"
#include "actor/carFactory.h"

//----------------------------------------------------------------------

gui::gui()
{
	mNormalFont = new CBitmapFont();
	mSmallFont = new CBitmapFont();
	mBigFont = new CBitmapFont();
	
	mWidth = mHeight = 0;

	mEnabled = true;

	menuModel = NULL;

	mCurrentMenu = NULL;

	mNormalFontScale = -1.0f;
	mBigFontScale = -1.0f;

}

emitter* gui::createSparkEmitter()
{
	emitter* sparkEmitter = new emitter;	
	sparkEmitter->addTexture("assets/textures/spark.png");
	sparkEmitter->setBlendType(BlendType_ONE);
	sparkEmitter->setFragmentShaderSource(shaders::mFragmentShaderSpark);
	sparkEmitter->setDepthWrite(false);


	sparkEmitter->mEffectBillboard->setColor(vec3(1.5, 0.5, 0.15));
	sparkEmitter->mOffsetType = OffsetType_Relative;
	sparkEmitter->mSpeedReducementEnabled = false;
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mPositionNoiseRadius = 0.0375f; // dagitim yaricapi
	sparkEmitter->mSpeedNoiseRadius = 0.25f; // hiz bozulmasi
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mScale = 0.1;
	sparkEmitter->mScaleNoiseRadius = 0.1f;
	sparkEmitter->mScaleSpeed = 0.5;
	sparkEmitter->mScaleSpeedNoiseRadius = 1.0f;
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mRotationSpeed = 0.0;
	sparkEmitter->mRotationSpeedNoise = 0.0;
	/////////////////////////////////////////////////////////////////////
	sparkEmitter->mParticleCreatePeriod = 0.025f; // her frame 1 tane :)
	sparkEmitter->mParticleCountPerPeriod = 8; // her peiodta ne kadar particle cikacagi
	sparkEmitter->mParticleLifeTime = 0.15f; // bir particlein kac saniye yasayacagi
	sparkEmitter->mLifeTimeNoise = 0.05f;

	return sparkEmitter;
}

void gui::onSurfaceCreated()
{
	mSurfaceCreated = true;



	LOGE("Gui Surface Created");
	if (mChoosenFontSize != 0)
	{
		std::stringstream ss;
	   	ss << "assets/fonts/normal_";
	    ss << mChoosenFontSize;
	    ss << "X.bff";
	    mNormalFont->Load(ss.str().c_str());
	    LOGE("loaded font : %s", ss.str().c_str());
		if (mNormalFontScale > 0.0f)
			mNormalFont->mScale = mNormalFontScale;
	}

	if (mSmallFontSize != 0)
	{
		std::stringstream ss;
		ss << "assets/fonts/normal_";
		ss << mSmallFontSize;
		ss << "X.bff";
		mSmallFont->Load(ss.str().c_str());
	}

	if (mBigFontSize != 0)
	{
		std::stringstream ss;
		ss << "assets/fonts/normal_";
		ss << mBigFontSize;
		ss << "X.bff";
		mBigFont->Load(ss.str().c_str());
		if (mBigFontScale > 0.0f)
			mBigFont->mScale = mBigFontScale;
	}



	program* glowProgram = shaderDB::createProgram(shaders::mVertexShader, shaders::mFragmentShaderLamp, 3);
	program* lowDiffuseProgram = shaderDB::createProgram(shaders::mVertexShader, shaders::mFragmentShaderLowDiffuse, 3);
	program* metalProgram = shaderDB::createProgram(shaders::mVertexShaderGarageMetal, shaders::mFragmentShaderGarageMetal, 3);
	


	program* rcProgram;
	if (renderer::getInstance()->mRenderShadows)
		rcProgram = shaderDB::createProgram(shaders::mVertexShaderGarageSurfaceReceiveShadow, shaders::mFragmentShaderGarageSurfaceReceiveShadow, 3);
	else
		rcProgram = shaderDB::createProgram(shaders::mVertexShaderGarageSurface, shaders::mFragmentShaderGarageSurface, 3);

	if (menuModel == NULL)
	{
		uSpecularLightDirRecShd = new uniform();
		uEyePosUniformMetalicRecShd = new uniform();
		uLVPMatrix = new uniform();

		uGlowColor = new uniform();
		uOpenLampColor = new uniform();
		uEyePosUniformMetalic = new uniform();
		uSpecular = new uniform();
		

		menuModelZemin = modelLoader::load("assets/models/garage/garagezemin.MSA");
		for (int i = 0; i < menuModelZemin->mMeshList.size(); i++)
		{
			menuModelZemin->mMeshList[i]->mProgram = rcProgram->mProgramId;
			uEyePosUniformMetalicRecShd->getVariableFromProgram("uEyePos", rcProgram);
			uSpecularLightDirRecShd->getVariableFromProgram("uSpecularLightDir", rcProgram);

			menuModelZemin->mMeshList[i]->setTextureName(1, "assets/textures/zeminnormal.png");
			menuModelZemin->mMeshList[i]->mTextureCount = 2;
			if (renderer::getInstance()->mRenderShadows)
			{
				uLVPMatrix->getVariableFromProgram("uLVPMatrix", rcProgram);
				menuModelZemin->mMeshList[i]->mTextureCount = 3;
				menuModelZemin->mMeshList[i]->mTexture3Overrided = true;
			}
		}
		engine::getInstance()->mRenderer->mScene->addModel(menuModelZemin);

		menuModelMetal = modelLoader::load("assets/models/garage/garagemetal.MSA");
		for (int i = 0; i < menuModelMetal->mMeshList.size(); i++)
		{
			menuModelMetal->mMeshList[i]->mProgram = metalProgram->mProgramId;
			uEyePosUniformMetalic->getVariableFromProgram("uEyePos", metalProgram);
			uSpecular->getVariableFromProgram("uSpecular", metalProgram);
			menuModelMetal->mMeshList[i]->setTextureName(0, "assets/textures/techdiff.jpg");
		}
		engine::getInstance()->mRenderer->mScene->addModel(menuModelMetal);

		menuModelTop= modelLoader::load("assets/models/garage/garagetepe.MSA");
		for (int i = 0; i < menuModelTop->mMeshList.size(); i++)
		{
			menuModelTop->mMeshList[i]->setTextureName(0, "assets/textures/glowmenutop.bmp");
			menuModelTop->mMeshList[i]->mProgram = metalProgram->mProgramId;
		}
		matrix mat;
		mat.scale(0.8);
		mat.m[13] = 0.88;
		menuModelTop->setTransform(mat);
		engine::getInstance()->mRenderer->mScene->addModel(menuModelTop);


		

		


		
		menuModel = modelLoader::load("assets/models/garage/garage.MSA");


		for (int i = 0; i < menuModel->mMeshList.size(); i++)
		{
			if (strcmp(menuModel->mMeshList[i]->getTextureName(0).c_str(), "assets/textures/doordiff.jpg") == 0)
			{	
				menuModel->mMeshList.erase(menuModel->mMeshList.begin() + i, menuModel->mMeshList.begin() + i + 1);
				i--;
				continue;
			}
			
			menuModel->mMeshList[i]->mProgram = lowDiffuseProgram->mProgramId;
		}
		engine::getInstance()->mRenderer->mScene->addModel(menuModel);
	
	
		
		menuModelDoor = modelLoader::load("assets/models/garage/door.MSA");
		//menuModelDoor->recalculateNormals();
		for (int i = 0; i < menuModelDoor->mMeshList.size(); i++)
		{
			menuModelDoor->mMeshList[i]->mProgram = metalProgram->mProgramId;
			menuModelDoor->mMeshList[i]->setTextureName(0, "assets/textures/doordiff.jpg");
		}
		engine::getInstance()->mRenderer->mScene->addModel(menuModelDoor);


		sparkEmitter = createSparkEmitter();
		sparkEmitter->setParent(menuModel);
		//sparkEmitter->setOffsetPos(vec3(-17.111,4.473,-1.107));
		sparkEmitter->setOffsetPos(vec3(-19.121,2.05,3.728));
		sparkEmitter->createGPUdatas();

		menuModelLampsGlow = modelLoader::load("assets/models/garage/garagelamps.MSA");
		for (int i = 0; i < menuModelLampsGlow->mMeshList.size(); i++)
		{			
			menuModelLampsGlow->mMeshList[i]->mProgram = glowProgram->mProgramId;			
			uGlowColor->getVariableFromProgram("uLightColor", glowProgram);
			uOpenLampColor->getVariableFromProgram("uOpenLamp", glowProgram);
			menuModelLampsGlow->mMeshList[i]->setTextureName(0, "assets/textures/glow.bmp");
		}
		engine::getInstance()->mRenderer->mScene->addModel(menuModelLampsGlow);

	


	}

	else // models loaded before
	{
		sparkEmitter->createGPUdatas();

		
		menuModelDoor = modelLoader::load("assets/models/garage/door.MSA");
		for (int i = 0; i < menuModelDoor->mMeshList.size(); i++)
		{
			menuModelDoor->mMeshList[i]->mProgram = metalProgram->mProgramId;
			menuModelDoor->mMeshList[i]->setTextureName(0, "assets/textures/doordiff.jpg");
		}

		for (int i = 0; i < menuModelZemin->mMeshList.size(); i++)
		{
			menuModelZemin->mMeshList[i]->mProgram = rcProgram->mProgramId;
			uEyePosUniformMetalicRecShd->getVariableFromProgram("uEyePos", rcProgram);
			uSpecularLightDirRecShd->getVariableFromProgram("uSpecularLightDir", rcProgram);
			menuModelZemin->mMeshList[i]->setTextureName(1, "assets/textures/zeminnormal.png");
			menuModelZemin->mMeshList[i]->mTextureCount = 2;
			if (renderer::getInstance()->mRenderShadows)
			{
				uLVPMatrix->getVariableFromProgram("uLVPMatrix", rcProgram);
				menuModelZemin->mMeshList[i]->mTextureCount = 3;
				menuModelZemin->mMeshList[i]->mTexture3Overrided = true;
			}
		}

		for (int i = 0; i < menuModelMetal->mMeshList.size(); i++)
		{
			menuModelMetal->mMeshList[i]->mProgram = metalProgram->mProgramId;
			uEyePosUniformMetalic->getVariableFromProgram("uEyePos", metalProgram);
			uSpecular->getVariableFromProgram("uSpecular", metalProgram);
			menuModelMetal->mMeshList[i]->setTextureName(0, "assets/textures/techdiff.jpg");

		}

		for (int i = 0; i < menuModelTop->mMeshList.size(); i++)
		{
			menuModelTop->mMeshList[i]->mProgram = metalProgram->mProgramId;
		}



		for (int i = 0; i < menuModel->mMeshList.size(); i++)
		{
			menuModel->mMeshList[i]->mProgram = lowDiffuseProgram->mProgramId;
		}


		for (int i = 0; i < menuModelLampsGlow->mMeshList.size(); i++)
		{			
			menuModelLampsGlow->mMeshList[i]->mProgram = glowProgram->mProgramId;			
			uGlowColor->getVariableFromProgram("uLightColor", glowProgram);
			uOpenLampColor->getVariableFromProgram("uOpenLamp", glowProgram);
		}
		
		


	}
}

void gui::render()
{

	if (mEnabled && menuModel != NULL)
	{
		camera* cam = engine::getInstance()->mRenderer->mScene->getCamera();
		vec3 lightDir = engine::getInstance()->mRenderer->mScene->mLightDirection;
		vec3 lightColor = renderer::getInstance()->mScene->mLightColor;
		float ambient = engine::getInstance()->mRenderer->mScene->mAmbient;

		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
		matrix mat;
		mat.rotateY(mathUtil::degreesToRadians(app->mUserCar->mMenuAngle));

		menuModelZemin->setTransform(mat);

		for (int i = 0; i < menuModelZemin->mMeshList.size(); i++)
		{
			bool culled = false;
			if (menuModelZemin->mMeshList[i]->getStaticFlag())
			{
				if (!cam->isInView(menuModelZemin->mMeshList[i]->mBoundingBox))
					culled = true;
			}
			else
			{
				if (!cam->isInView(menuModelZemin->mMeshList[i]->mBoundingBox, menuModelZemin->mMeshList[i]->getGlobalTransform()))
					culled = true;
			}

			if (!culled)
			{
				menuModelZemin->mMeshList[i]->activateProgram();


				uEyePosUniformMetalicRecShd->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));
				uSpecularLightDirRecShd->setValue(vec3(0.8, -0.55, -0.28));

				if (renderer::getInstance()->mRenderShadows)
				{
					matrix m = engine::getInstance()->mRenderer->mShadowMap->mLightProj * engine::getInstance()->mRenderer->mShadowMap->mLightView;
					uLVPMatrix->setValue(m);
					menuModelZemin->mMeshList[i]->activateTexture(2, engine::getInstance()->mRenderer->mShadowMap->mShadowMapTextureID);
				}

				menuModelZemin->mMeshList[i]->render(cam, lightDir, ambient, lightColor);
			}
		}

		for (int i = 0; i < menuModelMetal->mMeshList.size(); i++)
		{
			bool culled = false;
			if (menuModelMetal->mMeshList[i]->getStaticFlag())
			{
				if (!cam->isInView(menuModelMetal->mMeshList[i]->mBoundingBox))
					culled = true;
			}
			else
			{
				if (!cam->isInView(menuModelMetal->mMeshList[i]->mBoundingBox, menuModelMetal->mMeshList[i]->getGlobalTransform()))
					culled = true;
			}

			if (!culled)
			{
				menuModelMetal->mMeshList[i]->activateProgram();
				uEyePosUniformMetalic->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));
				uSpecular->setValue(1.0f);

				menuModelMetal->mMeshList[i]->render(cam, lightDir, ambient, lightColor );
			}
		}

		for (int i = 0; i < menuModelTop->mMeshList.size(); i++)
		{
			bool culled = false;
			if (menuModelTop->mMeshList[i]->getStaticFlag())
			{
				if (!cam->isInView(menuModelTop->mMeshList[i]->mBoundingBox))
					culled = true;
			}
			else
			{
				if (!cam->isInView(menuModelTop->mMeshList[i]->mBoundingBox, menuModelTop->mMeshList[i]->getGlobalTransform()))
					culled = true;
			}

			if (!culled)
			{
				shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
				menuModelTop->mMeshList[i]->activateProgram();
				uEyePosUniformMetalic->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));
				uSpecular->setValue(0.25f);

				menuModelTop->mMeshList[i]->render(cam, lightDir, 0.95, lightColor );

				shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);
			}
		}

		menuModel->render(cam, lightDir, ambient * 0.1, lightColor);



		for (int i = 0; i < menuModelDoor->mMeshList.size(); i++)
		{
			bool culled = false;
			if (menuModelDoor->mMeshList[i]->getStaticFlag())
			{
				if (!cam->isInView(menuModelDoor->mMeshList[i]->mBoundingBox))
					culled = true;
			}
			else
			{
				if (!cam->isInView(menuModelDoor->mMeshList[i]->mBoundingBox, menuModelDoor->mMeshList[i]->getGlobalTransform()))
					culled = true;
			}

			if (!culled)
			{
				menuModelDoor->mMeshList[i]->activateProgram();
				uEyePosUniformMetalic->setValue(vec3(cam->mPosition.x, cam->mPosition.y, cam->mPosition.z));
				uSpecular->setValue(0.0f);
				vec3 lld(lightDir.x * 1.25, lightDir.y * 2.0, -lightDir.z * 0.9);
				
				menuModelDoor->mMeshList[i]->render(cam, lld, ambient * 0.25 , vec3(2.0,2.0,2.0) );
			}
		}


		

		for (int i = 0; i < menuModelLampsGlow->mMeshList.size(); i++)
		{
			bool culled = false;
			if (menuModelLampsGlow->mMeshList[i]->getStaticFlag())
			{
				if (!cam->isInView(menuModelLampsGlow->mMeshList[i]->mBoundingBox))
					culled = true;
			}
			else
			{
				if (!cam->isInView(menuModelLampsGlow->mMeshList[i]->mBoundingBox, menuModelLampsGlow->mMeshList[i]->getGlobalTransform()))
					culled = true;
			}

			if (!culled)
			{
				//shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
				menuModelLampsGlow->mMeshList[i]->activateProgram();
				//uGlowColor->setValue(vec3(10.6, 0.0, 0.0));
				uOpenLampColor->setValue(1.0f);
				menuModelLampsGlow->mMeshList[i]->render(cam, cam->mPosition, ambient, lightColor );
			}
		}


		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
		sparkEmitter->update(renderer::getInstance()->mDeltaTime);
		sparkEmitter->setActive(true);
		sparkEmitter->render(engine::getInstance()->mRenderer->mScene->getCamera());
		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), true);


	}


}

void gui::onSurfaceChanged(int w, int h)
{
	mWidth = w;
	mHeight = h;

	mNormalFont->SetScreen(w, h);
	mSmallFont->SetScreen(w, h);
	mBigFont->SetScreen(w, h);
}

void gui::changeLang(std::string lang)
{
	guiStrings::setLang(lang);

	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->onLanguageChanged();
	}

	engine::getInstance()->mGuiManager->calculateTextBounds();
}


void gui::enableMenu()
{
	mEnabled = true;
}

void gui::disableMenu()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->disable();
	}

	mEnabled = false;
}


baseMenu* gui::getMenu(MenuEnum menu)
{
	return menuList[(int)menu];
}

void gui::setMenu(MenuEnum menu)
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->disable();
	}
	menuList[menu]->enable();

	mCurrentMenu = menuList[menu];

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	app->mActiveMenu = menu;
}

void gui::createGui(int w, int h)
{

	LOGE("Gui Created");

	onSurfaceChanged(w, h);

	mChoosenFontSize = (h + 1) * 0.075f;

	mChoosenFontSize /= 8;

	mNormalFontScale = -1.0f;
	mBigFontScale = -1.0f;

	if (mChoosenFontSize < 2)
		mChoosenFontSize = 2;
	if (mChoosenFontSize > 8)
	{
		mNormalFontScale = (float)mChoosenFontSize / 8.0f;
		mChoosenFontSize = 8;
	}

	mSmallFontSize = (mChoosenFontSize * 2) / 3;
	mBigFontSize = (mChoosenFontSize * 4) / 3;

	if (mSmallFontSize < 1)
		mSmallFontSize = 1;

	if (mBigFontSize > 8)
	{
		mBigFontScale = (float)mBigFontSize / 8.0f;
		mBigFontSize = 8;
	}

	if (mChoosenFontSize != 0)
	{	
		std::stringstream ss;
		ss << "assets/fonts/normal_";
		ss << mChoosenFontSize;
		ss << "X.bff";
		mNormalFont->Load(ss.str().c_str());
		if (mNormalFontScale > 0.0f)
			mNormalFont->mScale = mNormalFontScale;
	}

	if (mSmallFontSize != 0)
	{
		std::stringstream ss;
		ss << "assets/fonts/normal_";
		ss << mSmallFontSize;
		ss << "X.bff";
		mSmallFont->Load(ss.str().c_str());
	}

	if (mBigFontSize != 0)
	{
		std::stringstream ss;
		ss << "assets/fonts/normal_";
		ss << mBigFontSize;
		ss << "X.bff";
		mBigFont->Load(ss.str().c_str());
		if (mBigFontScale > 0.0f)
			mBigFont->mScale = mBigFontScale;
	}





	menuList[0] = new mainMenu(w, h);
	menuList[1] = new gameMenu(w, h);
	menuList[2] = new garageMenu(w, h);
	menuList[3] = new playMenu(w, h);
	menuList[4] = new profileMenu(w, h);
	menuList[5] = new snapShotMenu(w, h);
	menuList[6] = new purchaseMenu(w, h);
	menuList[7] = new upgradeMenu(w, h);
	menuList[8] = new gameEndMenu(w, h);
	menuList[9] = new careerMenu(w, h);
	menuList[10] = new onlineMenu(w, h);
	menuList[11] = new achivementCompletedMenu(w, h);
	menuList[12] = new onlineErrorMenu(w, h);
	menuList[13] = new customRaceMenu(w, h);
	menuList[14] = new dayBonusMenu(w, h);
	
	





	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->mFont = mNormalFont;
		menuList[i]->mSmallFont = mSmallFont;
		
		menuList[i]->createComponents();
	}

	mCurrentMenu = menuList[0];

	engine::getInstance()->mGuiManager->calculateTextBounds();
}

void gui::backPressed()
{
	if (mCurrentMenu != NULL)
		mCurrentMenu->back();
}

void gui::onScroll(float delta)
{
	if (mCurrentMenu != NULL)
	    mCurrentMenu->onScroll(delta);
}


void gui::update()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->update();
	}

}
void gui::updateData()
{
	for (int i = 0; i < MENU_COUNT; i++)
	{
		menuList[i]->updateData();
	}
}

