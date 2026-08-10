
#include "engine.h"
#include "../Graphics/shaderDB.h"
#include "../Graphics/modelLoader.h"



engine* engine::mEngine = NULL;



engine* engine::getInstance()
{
	if (mEngine == NULL)
	{
		mEngine = new engine;
	}
	return mEngine;
}

void engine::deleteInstance()
{
	delete mEngine;
	mEngine = NULL;
}

engine::engine()
{

	mSurfaceCreated = false;
	
	mGame = NULL;
	
	mTouchManager = new touchManager();
	
	mRenderer = new renderer();
	 
	mGuiManager = new guiManager(mRenderer);

	mSoundManager = new soundManager();
#ifndef DISABLED3D
	mPhysics = new Physics();
#endif
	mInitStatus = false;
	mInitImageRendered = false;
	mPaused = false;

	renderCountOfInitialImage = 0;

}

void engine::pause()
{
	if (mPaused)
		return;

	mPaused = true;

	if (mGame != NULL)
	{
		mSoundManager->pauseLoopedSounds();

		mSoundManager->pauseMediaPlayer();

		//shaderDB::setScreenFactor(0.2f);

		mGuiManager->mPaused = true;
		mGame->mPaused = true;
	}
}

void engine::resume()
{
	if (!mPaused)
		return;

	LOGE("resume started");

	if (mGame != NULL)
	{
		if (mGame->canResume())
		{
            mPaused = false;
            mRenderer->resetTiming();
            mRenderer->setTiming();
            
            shaderDB::setScreenFactor(1.0f);
            
            mGuiManager->mPaused = false;
            mGame->mPaused = false;
		}
	    else
	    {
	        mGame->resume();
	    }

	}

	LOGE("resume ended");
}

void engine::setGame(msAgame* game)
{
	mGame = game;


}

void engine::step()
{
	if(!mSurfaceCreated)
	{
		if (mInitStatus)
		{
			if (!mInitImageRendered || renderCountOfInitialImage < INITIALLOADINGIMAGERENDERCOUNT)
			{ 
			
				mRenderer->newFrame();
				mRenderer->renderFrame();
				mGame->renderInitImage(false); 
				mInitImageRendered = true;
				renderCountOfInitialImage ++;
				
			}
			else
			{
				engine::restoreGPUdatas();
			}
		}
		return;
	}
	
	if(mGame != NULL)
	{
		if (!mGame->mInited)
			return;

		mGame->processInputs();

		mRenderer->newFrame();

		float deltaTime = mRenderer->mDeltaTime;

		mGuiManager->update(deltaTime);

		mGame->onSensorChanged(mTouchManager);

		if (!mPaused && !mGame->mPhyPaused && !mGame->mTutorialPaused)
		{
			mSoundManager->mMediaPlayer->update();
#ifndef DISABLED3D 
	#ifndef	SCREEN_SHOT_MODE
			mGame->processNetwork();

			if (mGame->phyCanStep())
			mPhysics->step(deltaTime);
			
			mGame->postProcessNetwork();

	#endif
#endif
		}
		
		mGame->prestep();
		
		//renderer::getInstance()->mRenderShadows = false;
#ifndef DISABLED3D
		if (mRenderer->mRenderShadows)
		{
			mRenderer->mShadowMap->startRender();
			mGame->renderPreBuffers();
			mRenderer->mShadowMap->endRender();
		}
#endif
		
		mRenderer->renderFrame();

		mGame->step();
		
		mRenderer->endRender();

		glEnable(GL_BLEND);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	
		// restore it if bloom is enabled
		shaderDB::setScreenFactor(shaderDB::getScreenFactor(), false);
		
		mGuiManager->render();
	
		mGame->poststep();
	
		if (mRenderer->mRenderStats)
			mRenderer->renderStats();


		
	}

	
}

void engine::restoreGPUdatas()
{
	if (!mInitStatus)
	{

		
		{
			mSurfaceCreated = false;

			mGame->setSurfaceDirty();

			shaderDB::clearCash();

			//modelLoader::clearModelCache();

			fileManager::clearTextureCache();

			mRenderer->clearShaders();

			mInitStatus = true;


			if (mGame->mInitImage == NULL)
			{
				float e = (((float)renderer::getInstance()->mWidth - (float)renderer::getInstance()->mHeight ) / (float)renderer::getInstance()->mWidth);
				
				mGame->mInitImage = new image(e * 0.5f, 0.0f, 1.0 - e, 1.0, 0.5);
				mGame->mInitImage->setTextureName(0, "assets/textures/loading.jpg");
				mGame->mInitImage->mVisible = false;
				mGame->mInitImage->mBlendType = -1;


				mGame->mInitImageBack = new image(0.0f, 0.0f, 1.0, 1.0, 0.6);
				mGame->mInitImageBack->setTextureName(0, "assets/textures/black.jpg");
				mGame->mInitImageBack->mVisible = false;
				mGame->mInitImageBack->mBlendType = -1;

			}

			mGame->mInitImage->createGPUdatas();
			mGame->mInitImage->mVisible = true;

			mGame->mInitImageBack->createGPUdatas();
			mGame->mInitImageBack->mVisible = true;
		}
		
		

	}
	else 
	{

		
		//if (renderCountOfInitialImage == 5)
		{
			renderCountOfInitialImage = 0;
			LOGE("restore gpu started");
			if(mGame != NULL)
				mGame->surfaceCreated();

			mGuiManager->onSurfaceCreated();

			mRenderer->onSurfaceCreated();

			mSurfaceCreated = true;

			mInitStatus = false;
			mGame->mInitImage->mVisible = false;
			mInitImageRendered = false;

			mGame->mCommandList.clear();
			LOGE("restore gpu ended");
		}
	}
}
	
