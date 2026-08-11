
#include "interface.h"


#ifdef IS_OSX
#include <OpenGLES/ES2/gl.h>
#include <OpenGLES/ES2/glext.h>
#endif

#ifdef IS_ANDROID
#include <jni.h>
#include <android/log.h>
#include <GLES2/gl2.h>
#include <GLES2/gl2ext.h>
#endif


#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include <stdio.h>
#include <sstream>



#include "../msA/Util/glUtil.h"
#include "../msA/Util/networkMessage.h"
#include "../msA/Util/profileRepository.h"

#include "../msA/Engine/engine.h"
#include "../msA/Graphics/shaderDB.h"



#include "UltimateRaceApp.h"

bool gAppOpened = false;
msAgame* gApp = NULL;

#define MSG_MOBILE_ID							1
#define MSG_COUNTRY_CODE						2
#define MSG_SAVE_PATH							3
#define MSG_PLATE_EDITTEXT_VISIBILITY			4
#define MSG_PLATE_TEXT							5
#define MSG_HIGH_SCORE_LISTS					6
#define MSG_EXIT_INFO							7
#define MSG_PLATE_EDITTEXT_CHECK				8
#define MSG_CURRENT_STATUS						9
#define MSG_CAN_NAVIGATE						10
#define MSG_SCORE_TYPE_1						11
#define MSG_SCORE_TYPE_2						12
#define MSG_SCORE_TYPE_3						13
#define MSG_SCORE_TYPE_4						14
#define MSG_SCORE_TYPE_5						15
#define MSG_CHECK_ACHIVEMENTS					16
#define MSG_LAST_PLAYED_DATE					17


#define MSG_CURRENT_CAR							18
#define MSG_SHARE								19
#define MSG_SIGNED_IN							20
#define MSG_SIGN_OPERATION						21

#define MSG_CHART_INITED						31
#define MSG_STORE_READY							32
#define MSG_STORE_GOLD1							33
#define MSG_STORE_GOLD2							34
#define MSG_STORE_GOLD3							35
#define MSG_STORE_GOLD4							36
#define MSG_STORE_GEM1							37
#define MSG_STORE_GEM2							38
#define MSG_FACEBOOK							39
#define MSG_WATCH_VIDEO							40
#define MSG_GOLD_PLUS							41
#define MSG_GEM_PLUS							42
#define MSG_ADD1_READY							43
#define MSG_ADD2_READY							44
#define MSG_PRO_VERSION							45
#define MSG_BANNER_ACTIVE						46
#define MSG_INTERSTITIAL						47
#define MSG_MARKET_BUT_ENABLE					48
#define MSG_RATE_US								49
#define MSG_ADD3_READY							50
#define MSG_GAME_COUNT							51
#define MSG_MOREAPPS_READY						52
#define MSG_MOREAPPS_REQ						53
#define MSG_OUT_TIME                            54

#define MSG_AUTOMATCH_REQ						60
#define MSG_OWNER_NETWORK_ID					61
#define MSG_CREATE_GAME_FAILED					62
#define MSG_MIN_PLAYERS							63
#define MSG_STATUS_DATA_READY					64
#define MSG_LOADING_FINISHED					65
#define MSG_DISCONNECT_REQ						66
#define MSG_INVITE_REQ							67
#define MSG_PARTIPICANT_MODE					68
#define MSG_PREPARE_NEW_ONLINE					69
#define MSG_ONLINE_INVITES						70
#define MSG_HANDLE_INVITES						71

#ifdef IS_ANDROID

extern "C" 
{
	JNIEXPORT void JNICALL Java_msA_Engine_game_createApp( JNIEnv * env, jobject obj, jstring pkgname );

    JNIEXPORT void JNICALL Java_msA_Engine_game_init(JNIEnv * env, jobject obj, jint width, jint height, jfloat density);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_step(JNIEnv * env, jobject obj);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_exit(JNIEnv * env, jobject obj);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_sendFloatData(JNIEnv * env, jobject obj, jint index, jfloat val);
    
    JNIEXPORT float JNICALL Java_msA_Engine_game_getFloatData(JNIEnv * env, jobject obj, jint index);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_sendIntData(JNIEnv * env, jobject obj, jint index, jint val);
    
    JNIEXPORT int JNICALL Java_msA_Engine_game_getIntData(JNIEnv * env, jobject obj, jint index);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_sendStringData(JNIEnv * env, jobject obj, jint index, jstring val);
    
    JNIEXPORT jstring JNICALL Java_msA_Engine_game_getStringData(JNIEnv * env, jobject obj, jint index);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_surfaceCreated(JNIEnv * env, jobject obj);
          
    JNIEXPORT void JNICALL Java_msA_Engine_game_updateInputManager( JNIEnv * env, jobject obj, jint action, jint pid, jfloat x, jfloat y, jfloat z);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_backPressed( JNIEnv * env, jobject obj);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_load( JNIEnv * env, jobject obj);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_pauseEngine( JNIEnv * env, jobject obj);
    
    JNIEXPORT void JNICALL Java_msA_Engine_game_resumeEngine( JNIEnv * env, jobject obj);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendPlateTexture( JNIEnv * env, jobject obj, jstring text);

	JNIEXPORT jstring JNICALL Java_msA_Engine_game_getProductId(JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendProductId(JNIEnv * env, jobject obj, jint index, jstring val);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendNetwotkData( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring sender);

	JNIEXPORT jbyteArray JNICALL Java_msA_Engine_game_getNetwotkData( JNIEnv * env, jobject obj, jint index);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendAvatarTexture( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring owner, jstring nick);

	JNIEXPORT void JNICALL Java_msA_Engine_game_sendAchivementStatus(JNIEnv * env, jobject obj, jint index, jint val);

	JNIEXPORT int JNICALL Java_msA_Engine_game_getAchivementStatus(JNIEnv * env, jobject obj, jint index);
};


JNIEXPORT void JNICALL Java_msA_Engine_game_sendAchivementStatus(JNIEnv * env, jobject obj, jint index, jint val)
{
	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		app->mProfile->mAchivementStatus[index] = val;
        
        if (val == 2 && index >=5)
        {
            if (index % 2 == 1)
                app->mProfile->mGold += 250;
            else
                app->mProfile->mGold += 750;
        }
	}
}

JNIEXPORT int JNICALL Java_msA_Engine_game_getAchivementStatus(JNIEnv * env, jobject obj, jint index)
{
	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		return app->mProfile->mAchivementStatus[index];
	}
	return 0;
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendAvatarTexture( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring owner, jstring nick)
{


	//LOGE("size of nick buffer : %i", size);
	jbyte *barray = (jbyte *)env->GetByteArrayElements(jbIn, NULL);

	jboolean res;
	const char *ownerid = env->GetStringUTFChars( owner, &res );

	const char *nickname = env->GetStringUTFChars( nick, &res );

	

	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		profilePicture pp;
		pp.mTextureBufferSize = size;
		pp.mOwnerid = ownerid;
		pp.mNickName = nickname;
		pp.mTextureBuffer = NULL;
		if (size > 0)
		{
			pp.mTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				pp.mTextureBuffer[i] = barray[i];
			}
		}
		app->mProfilePictures.push_back(pp);

	}

	
	env->ReleaseStringUTFChars( nick, nickname );

	env->ReleaseStringUTFChars( owner, ownerid );


	// release it
	env->ReleaseByteArrayElements(jbIn, barray, 0 );

	

}

JNIEXPORT jbyteArray JNICALL Java_msA_Engine_game_getNetwotkData( JNIEnv * env, jobject obj, jint index)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);





	 jbyteArray array;
	 if (index == 1)
	 {
		 array = env->NewByteArray(32);
		 env->SetByteArrayRegion (array, 0, 32, reinterpret_cast<jbyte*>(app->mUserCarNetworkInfo.serialize()));
	 }
	 else if (index == 2)
	 {
		 array = env->NewByteArray(4);
		 env->SetByteArrayRegion (array, 0, 4, reinterpret_cast<jbyte*>(app->mUserCarReadyNetworkInfo.serialize()));
	 }
	 else if (index == 3)
	 {
		 array = env->NewByteArray(108);
		 env->SetByteArrayRegion (array, 0, 108, reinterpret_cast<jbyte*>(app->mUserCarStatusNetworkInfo.serialize()));
	 }


	 return array;
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendNetwotkData( JNIEnv * env, jobject obj, jbyteArray jbIn, jint size, jstring sender)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

	 jboolean res;

	const char *bufferid = env->GetStringUTFChars( sender, &res );

	jbyte *barray = (jbyte *)env->GetByteArrayElements(jbIn, NULL);

	if (gApp != NULL)
	{
		unsigned char* data = new unsigned char[size];

		for(int i = 0; i < size; i++)
		{
			data[i] = barray[i];
		}


		int type = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
		if (type == 1)
		{
			LOGE("multiplayerCarNetworkInfo NETWORK MESSAGE TAKEN");
			multiplayerCarNetworkInfo mesin;
			mesin.mPlayerNetworkId = bufferid;
			mesin.deserialize(data);
			app->mCarNetworkInfoMessages.push_back(mesin);
		}
		else if (type == 2)
		{
			LOGE("multiplayerCarReadyNetworkInfo NETWORK MESSAGE TAKEN");
			multiplayerCarReadyNetworkInfo mesin;
			mesin.mPlayerNetworkId = bufferid;
			mesin.deserialize(data);
			app->mCarReadyNetworkInfoMessages.push_back(mesin);
		}
		else if (type == 3)
		{
			multiplayerCarStatusNetworkInfo mesin;
			mesin.mPlayerNetworkId = bufferid;
			mesin.deserialize(data);
			app->mCarStatusNetworkInfoMessages.push_back(mesin);
		}
		else
		{
			LOGE("UNKNOWN NETWORK MESSAGE TYPE");
		}


		delete [] data;
	}

	env->ReleaseStringUTFChars( sender, bufferid );

	//delete [] bufferid;
	// release it
	env->ReleaseByteArrayElements(jbIn, barray, 0 );
}

JNIEXPORT void JNICALL Java_msA_Engine_game_createApp( JNIEnv * env, jobject obj, jstring pkgname )
{
	  jboolean res;
	  const char *buffer = env->GetStringUTFChars( pkgname, &res );


	  if (!gAppOpened)
	  {

		  fileManager::createZipPackage(buffer);
		  gApp = new UltimateRaceApp();
		  engine::getInstance()->setGame(gApp);
	  }

	  gAppOpened = true;

	  env->ReleaseStringUTFChars( pkgname, buffer );

}

JNIEXPORT void JNICALL Java_msA_Engine_game_init(JNIEnv * env, jobject obj, jint width, jint height, jfloat density)
{
	if(gAppOpened)
	{
		// TODO check is ios need this
		if (height < width /*&& landscape*/)
		{
			engine::getInstance()->mRenderer->mDensity = density;
			engine::getInstance()->mRenderer->onSurfaceChanged(width, height);
			engine::getInstance()->mGuiManager->onSurfaceChanged(width, height);

			if (!gApp->mInited)
			{
				gApp->init(width, height);
				gApp->mInited = true;
			}
		}
	}
}
    
JNIEXPORT void JNICALL Java_msA_Engine_game_exit(JNIEnv * env, jobject obj)
{
	
	
	shaderDB::clearCash();
	
	fileManager::deleteTextures();
	
	engine::getInstance()->mRenderer->mScene->clear();
	
	engine::getInstance()->mGuiManager->clear();
	
	gAppOpened = false;
	
	//delete gApp;
	
	//gApp = NULL;
	
	engine::deleteInstance();
	
}


JNIEXPORT void JNICALL Java_msA_Engine_game_sendFloatData(JNIEnv * env, jobject obj, jint index, jfloat val)
{
}

JNIEXPORT float JNICALL Java_msA_Engine_game_getFloatData(JNIEnv * env, jobject obj, jint index)
{
	if(!gAppOpened)
		return -1.0f;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
		
	switch (index)
	{
	
	

	case MSG_SCORE_TYPE_3:
		return app->mProfile->mBestDriftDistance;
	break;

	case MSG_SCORE_TYPE_4:
		return app->mProfile->mTotalDistanceTraveled;
	break;

	case MSG_SCORE_TYPE_5:
		return app->mProfile->mBestLapTime;
	break;
	
	
	};
	return -1.0f;
}

JNIEXPORT int JNICALL Java_msA_Engine_game_getIntData(JNIEnv * env, jobject obj, jint index)
{
	if(!gAppOpened)
		return 0;

	int mi;
	onlineMenu* men;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
	switch (index)
	{

		case MSG_CHART_INITED:
			return  app->mProfile->mChartInited;
			break;
		case MSG_CURRENT_STATUS:
			return  (int)app->mCurrentStatus;
			break;
		case MSG_SHARE:
			return app->reqShare;
			break;

		case MSG_EXIT_INFO:
			return app->reqExit;
			break;
		
		case MSG_HANDLE_INVITES:
			return  app->reqHandleInvites;
			break;

		case MSG_INVITE_REQ:
			return  app->reqInvite;
			break;
		case MSG_DISCONNECT_REQ:
			return  app->reqDisconnect;
			break;
		case MSG_PARTIPICANT_MODE:
			return  app->mParticipantMode;
			break;

		case MSG_STATUS_DATA_READY:
			return  app->userCarStatusDataReady;
			break;

		case MSG_LOADING_FINISHED:
			return  app->mLoadingFinished;
			break;

		case MSG_SIGN_OPERATION:
			return  app->reqSignOperation;
			break;

		case MSG_AUTOMATCH_REQ:
			return app->reqAutoMatch;
			break;

		case MSG_MIN_PLAYERS:
			return app->getNumberOfPlayerToStartGame();
			break;

		case MSG_PLATE_EDITTEXT_VISIBILITY:
			return app->mPlateEditTextVisibilityRequest;
		break;

		case MSG_HIGH_SCORE_LISTS:
			return app->reqHighScores;
		break;

		case MSG_PLATE_EDITTEXT_CHECK:
			return app->mPlateEditTextCheckRequest;
		break;

		case MSG_CAN_NAVIGATE:
			if (app->mActiveMenu == gui::MainMenu)
			{
				//engine::getInstance()->mSoundManager->stopAllSounds();
				return 0;
			}
			return 1;
		break;

		
		case MSG_CHECK_ACHIVEMENTS:			
			return app->reqCheckAchivements;
			break;
			
		case MSG_SCORE_TYPE_1:			
			return app->mProfile->getPerfectCarCount();
		break;

		case MSG_SCORE_TYPE_2:
			return app->mProfile->mOnlineMedals;
		break;

		case MSG_CURRENT_CAR:
			mi =  app->mProfile->mActiveCar;
			return mi;
		break;


		case MSG_GAME_COUNT:
			return app->mProfile->mTotalRaceCount;
		break;


		case MSG_STORE_GOLD1:
			return app->reqGold1;
		break;
		case MSG_STORE_GOLD2:
			return app->reqGold2;
		break;
		case MSG_STORE_GOLD3:
			return app->reqGold3;
		break;
		case MSG_STORE_GOLD4:
			return app->reqGold4;
		break;
		case MSG_STORE_GEM1:
			return app->reqGem1;
		break;
		case MSG_STORE_GEM2:
			return app->reqGem2;
		break;
		case MSG_FACEBOOK:
			return app->reqLikeFace;
		break;
		case MSG_RATE_US:
			return app->reqRateUs;
		break;
		case MSG_WATCH_VIDEO:
			return app->reqWatchVideo;
		break;
		case MSG_MOREAPPS_REQ:
			return app->reqMoreapps;
		break;
		case MSG_PRO_VERSION:
			return app->mProfile->mProVersion;
		break;
		case MSG_BANNER_ACTIVE:
			return app->reqBanner;
		break;
		case MSG_INTERSTITIAL:
			return app->reqInterstitial;
		break;



	

	};
	return 0;
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendProductId(JNIEnv * env, jobject obj, jint index, jstring val)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
	jboolean res;
    const char *buffer = env->GetStringUTFChars( val, &res );

    app->mProfile->mProducts[index] = buffer;
    app->mProfile->saveProducts();

    env->ReleaseStringUTFChars( val, buffer );
}

JNIEXPORT void JNICALL Java_msA_Engine_game_sendStringData(JNIEnv * env, jobject obj, jint index, jstring val)
{

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
	onlineMenu* men;
	jboolean res;
    const char *buffer = env->GetStringUTFChars( val, &res );

    switch (index)
    {

	
		case MSG_MOBILE_ID:
			profileRepository::setMobileId(buffer);
			break;

		case MSG_COUNTRY_CODE:
			profileRepository::setCountryCode(buffer);
			break;

		case MSG_SAVE_PATH:
			profileRepository::setSavePath(buffer);
			break;

		case MSG_OWNER_NETWORK_ID:
			app->setOwnerNetworkId(buffer);
			break;

		case MSG_LAST_PLAYED_DATE:

			if (app->mProfile->mLastPlayedDate.compare(buffer) != 0) // farkli bir gun ise
			{
				app->mProfile->mLastPlayedDate = buffer;
				app->mProfile->mPlayedDayCount ++;
                app->mProfile->saveProfile();
			}
			break;
	
    };

	env->ReleaseStringUTFChars( val, buffer );
}
    
JNIEXPORT jstring JNICALL Java_msA_Engine_game_getProductId(JNIEnv * env, jobject obj, jint index)
{
	if(gAppOpened)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
		return env->NewStringUTF(app->mProfile->mProducts[index].c_str());
	}
	return env->NewStringUTF("");
}

JNIEXPORT jstring  JNICALL Java_msA_Engine_game_getStringData(JNIEnv * env, jobject obj, jint index)
{


	if(gAppOpened)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
		switch (index)
		{
		case MSG_PLATE_TEXT:
			return env->NewStringUTF(app->mProfile->mCarInfos[app->mProfile->mActiveCar].mPlateText.c_str());
		break;

		case MSG_MOBILE_ID:
			return env->NewStringUTF(app->mProfile->mDeviceId.c_str());
		break;
		case MSG_COUNTRY_CODE:
			return env->NewStringUTF(app->mProfile->mCountry.c_str());
		break;


		};
	}
	return env->NewStringUTF("");
}



JNIEXPORT void JNICALL Java_msA_Engine_game_sendIntData(JNIEnv * env, jobject obj, jint index, jint val)
{
	//if(!gAppOpened)
		//return;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

	onlineMenu* men;

	mainMenu* mmen;

	purchaseMenu* menp;

	switch (index)
	{

	case MSG_EXIT_INFO:
		
		mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		if (mmen != NULL)			
			{
				if (val == 1 && app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				{
					askForExit();					
				}		
				if (val == 0)
				{
					app->reqExit = 0;
				}
			}

			break;
		
		case MSG_SIGNED_IN:

			 app->mSignedIn = val;
			 mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
			 if (mmen != NULL)
			 if (mmen->buttonSignIn != NULL)
			 {
				if (val == 1 && app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				{
					mmen->buttonSignIn->mVisible = false;
					mmen->buttonSignOut->mVisible = true;
				}
				else if (val == 0 && app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				{
					mmen->buttonSignIn->mVisible = true;
					mmen->buttonSignOut->mVisible = false;
				}
			 }

			break;

		case MSG_ONLINE_INVITES:

				 men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));
				 if (men != NULL)
				 {
					 men->mOnlineInvites = val;
					 if (app->mActiveMenu == gui::OnlineMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
					 {
						 if (val > 0 )
						 {
							men->imageInvites->mVisible = true;
						 }
						 else
						 {
							men->imageInvites->mVisible = false;
						 }
					 }
				 }

				break;
            
        case MSG_OUT_TIME:
            if (app->mActiveMenu == gui::PurchaseMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus && val > 10)
            {
                menp = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));
                if (menp != NULL)
                {
                    if (menp->mLikeOperation == 1)
                    {
                        app->mProfile->mFacebookLiked = 1;
                        app->mProfile->mGold += 5000;
                        app->mProfile->saveProfile();
                        
                        
                        menp->buttonFlike->mEnabled = false;
                        menp->labelFlike->mEnabled = false;
                        menp->labelFlikeVal->mEnabled = false;
                    }
                    else if (menp->mLikeOperation == 2)
                    {
                        app->mProfile->mRatedUs = 1;
                        app->mProfile->mGold += 5000;
                        app->mProfile->saveProfile();
                        
                        menp->buttonFlike->mEnabled = false;
                        menp->labelFlike->mEnabled = false;
                        menp->labelFlikeVal->mEnabled = false;
                    }
                    
                    menp->mLikeOperation = -1;
                }
            }
            break;
            
    	case MSG_CHART_INITED:
    			app->mProfile->mChartInited = val;
    			break;
		case MSG_HANDLE_INVITES:
			app->reqHandleInvites = val;
			break;

		case MSG_SHARE:
			app->reqShare = val;
			break;


		case MSG_PREPARE_NEW_ONLINE:
				app->prepareNewOnline();
				break;

		case MSG_INVITE_REQ:
			app->reqInvite = val;
			break;
			
		case MSG_DISCONNECT_REQ:
				app->reqDisconnect = val;
				break;

		case MSG_STATUS_DATA_READY:
				app->userCarStatusDataReady = val;
				break;
		
		case MSG_LOADING_FINISHED:
			app->mLoadingFinished = val;
			break;

		case MSG_CREATE_GAME_FAILED:

			if (val == 1)
			{
				app->labelAutoMatchTimer->mVisible = false;
				app->mCurrentStatus = UltimateRaceApp::MenuStatus;
				app->enableMenu();
				app->mGui->setMenu(gui::OnlineErrorMenu);
			}
			break;

		case MSG_CHECK_ACHIVEMENTS:			
			app->reqCheckAchivements = val;
			break;

		case MSG_SIGN_OPERATION:
			 app->reqSignOperation = val;
			break;

		case MSG_AUTOMATCH_REQ:
			app->reqAutoMatch = val;
			break;
		
			
		case MSG_PLATE_EDITTEXT_VISIBILITY:
			 app->mPlateEditTextVisibilityRequest = val;
			break;

		case MSG_HIGH_SCORE_LISTS:
			 app->reqHighScores = val;
			break;

		case MSG_PLATE_EDITTEXT_CHECK:
			 app->mPlateEditTextCheckRequest = val;
			break;


		case MSG_MOREAPPS_READY:
			mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
			mmen->mMoreAppsReady = true;
			if (app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				mmen->buttonMoreApps->mVisible = true;
			break;


		case MSG_STORE_READY:
			profileRepository::setMarketReady(val);
			if (val == 1)
			{
				mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));				
				if (app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
					mmen->enablePurchaseShortCutIfAvailable();
			}
		break;
		case MSG_ADD1_READY:
			profileRepository::setAdd1Ready(val);
		break;
		case MSG_ADD2_READY:
			profileRepository::setAdd2Ready(val);
		break;
		case MSG_ADD3_READY:
            profileRepository::setAdd3Ready(val);
            
            if (app->mActiveMenu == gui::PurchaseMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
            {
                menp = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));
                if (menp != NULL)
                {
                    menp->buttonWVideo->mEnabled = true;
                    menp->labelWVideo->mEnabled = true;
                    menp->labelWVideoVal->mEnabled = true;
                }
            }
			break;
		case MSG_STORE_GOLD1:
			app->reqGold1 = val;
		break;
		case MSG_STORE_GOLD2:
			app->reqGold2 = val;
		break;
		case MSG_STORE_GOLD3:
			app->reqGold3 = val;
		break;
		case MSG_STORE_GOLD4:
			app->reqGold4 = val;
		break;
		case MSG_STORE_GEM1:
			app->reqGem1 = val;
		break;
		case MSG_STORE_GEM2:
			app->reqGem2 = val;
		break;
		case MSG_FACEBOOK:
			app->reqLikeFace = val;
		break;
		case MSG_RATE_US:
			app->reqRateUs = val;
		break;
		case MSG_WATCH_VIDEO:
			app->reqWatchVideo = val;
		break;
		case MSG_MOREAPPS_REQ:
			app->reqMoreapps = val;
		break;

		case MSG_GOLD_PLUS:
			if (val > 0)
			{
				app->mProfile->mGold += val;
				if (val > 10000)
				{
					app->mProfile->mPurchaseCount ++;
					app->mProfile->mProVersion = 1;
				}
			}
			else
			{
				app->mProfile->mGold += val;
				app->mProfile->mPurchaseCount --;
				if (app->mProfile->mPurchaseCount <= 0)
					app->mProfile->mProVersion = 0;
			}
			app->mProfile->saveProfile();
		break;
		case MSG_GEM_PLUS:
			if (val > 0)
			{
				app->mProfile->mGem += val;
				app->mProfile->mPurchaseCount ++;
				app->mProfile->mProVersion = 1;
			}
			else
			{
				app->mProfile->mGem += val;
				app->mProfile->mPurchaseCount --;
				if (app->mProfile->mPurchaseCount <= 0)
					app->mProfile->mProVersion = 0;
			}
			app->mProfile->saveProfile();
		break;
		case MSG_BANNER_ACTIVE:
			app->reqBanner = val;
		break;
		case MSG_INTERSTITIAL:
			app->reqInterstitial = val;
		break;

	};
}

JNIEXPORT void JNICALL Java_msA_Engine_game_step(JNIEnv * env, jobject obj)
{
	if(gAppOpened)
		engine::getInstance()->step();
}
 
JNIEXPORT void JNICALL Java_msA_Engine_game_surfaceCreated(JNIEnv * env, jobject obj)
{
	if(gAppOpened)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		if (app->mCurrentStatus == UltimateRaceApp::GamePlayStatus)
		{
			if (app->mProfile->mGraphicsQuality == 1)
				renderer::getInstance()->mBloomEnabled = true;
			else
				renderer::getInstance()->mBloomEnabled = false;
		}
		else
		{
			renderer::getInstance()->mBloomEnabled = true;
		}


	}

	engine::getInstance()->restoreGPUdatas();
}
 




JNIEXPORT void JNICALL Java_msA_Engine_game_updateInputManager( JNIEnv * env, jobject obj, jint action, jint pid, jfloat x, jfloat y, jfloat z)
{

	 if (!gAppOpened)
		 return;



	 InputCommand command;
	 command.mCommandId = action;
	 command.mPid = pid;
	 command.mParam1 = x;
	 command.mParam2 = y;
	 command.mParam3 = z;
	 engine::getInstance()->mGame->mCommandList.push_back(command);

}

JNIEXPORT void JNICALL Java_msA_Engine_game_backPressed( JNIEnv * env, jobject obj)
{
	if (engine::getInstance()->mGame != NULL)
	{	
		engine::getInstance()->mGame->backPressed();
	}
}




JNIEXPORT void JNICALL Java_msA_Engine_game_load( JNIEnv * env, jobject obj)
{
	if (engine::getInstance()->mGame != NULL)
	{	
		engine::getInstance()->mGame->load();
	}
}

JNIEXPORT void JNICALL Java_msA_Engine_game_pauseEngine( JNIEnv * env, jobject obj)
{
	engine::getInstance()->pause();
}

JNIEXPORT void JNICALL Java_msA_Engine_game_resumeEngine( JNIEnv * env, jobject obj)
{
	engine::getInstance()->resume();
}


JNIEXPORT void JNICALL Java_msA_Engine_game_sendPlateTexture( JNIEnv * env, jobject obj, jstring text)
{

	jboolean res;
	const char *plateText = env->GetStringUTFChars( text, &res );


	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		LOGE("Plate Texture Request Sended");
		app->createPlateTexture(plateText);
	}

	env->ReleaseStringUTFChars( text, plateText );




}


#endif

#ifdef IS_PC
void createApp( )
{


	if (!gAppOpened)
	{
		fileManager::setRootPath("");
		gApp = new UltimateRaceApp();
		engine::getInstance()->setGame(gApp);
	}

	gAppOpened = true;

}
#endif

#ifndef IS_ANDROID




#ifdef IS_OSX
void createApp(std::string pkgname )
{


	  if (!gAppOpened)
	  {
		  fileManager::setRootPath(pkgname);
		  gApp = new UltimateRaceApp();
		  engine::getInstance()->setGame(gApp);
	  }

	  gAppOpened = true;

}
#endif

void engineStep()
{
	if(gAppOpened)
        engine::getInstance()->step();
}

void engineInit(int width, int height, float density)
{
	if(gApp != NULL)
	{
			engine::getInstance()->mRenderer->mDensity = density;
			engine::getInstance()->mRenderer->onSurfaceChanged(width, height);
			engine::getInstance()->mGuiManager->onSurfaceChanged(width, height);
            
			if (!gApp->mInited)
			{
				gApp->init(width, height);
				gApp->mInited = true;
			}

	}
}

void engineSurfaceCreated()
{

	if(gAppOpened)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
		if (app->mCurrentStatus == UltimateRaceApp::GamePlayStatus)
		{
			if (app->mProfile->mGraphicsQuality == 1)
				renderer::getInstance()->mBloomEnabled = true;
			else
				renderer::getInstance()->mBloomEnabled = false;
		}
		else
		{
			renderer::getInstance()->mBloomEnabled = true;
		}
	}

	engine::getInstance()->restoreGPUdatas();
}

void updateInputManager( int action, int pid, float x, float y, float z)
{

	 if (!gAppOpened)
		 return;

	 InputCommand command;
	 command.mCommandId = action;
	 command.mPid = pid;
	 command.mParam1 = x;
	 command.mParam2 = y;
	 command.mParam3 = z;
	 engine::getInstance()->mGame->mCommandList.push_back(command);
}

void pauseEngine()
{
	engine::getInstance()->pause();
}

void resumeEngine()
{
	engine::getInstance()->resume();
}


void sendStringData(int index, std::string val)
{
    
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
    
	onlineMenu* men;
	profileMenu* menpro;
    switch (index)
    {
            
            
		case MSG_MOBILE_ID:
			profileRepository::setMobileId(val);
			break;
            
		case MSG_COUNTRY_CODE:
			profileRepository::setCountryCode(val);
			break;
            
		case MSG_SAVE_PATH:
			profileRepository::setSavePath(val);
			break;
  
		case MSG_OWNER_NETWORK_ID:
			app->setOwnerNetworkId(val);
			break;

		case MSG_LAST_PLAYED_DATE:

			if (app->mProfile->mLastPlayedDate.compare(val) != 0) // farkli bir gun ise
			{
				app->mProfile->mLastPlayedDate = val;
				app->mProfile->mPlayedDayCount ++;
                app->mProfile->saveProfile();
			}
			break;
            
    };
    
	
}

std::string getStringData(int index)
{
    
    
	if(gAppOpened)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
		switch (index)
		{
            case MSG_PLATE_TEXT:
                return app->mProfile->mCarInfos[app->mProfile->mActiveCar].mPlateText;
                break;

    		case MSG_MOBILE_ID:
    			return app->mProfile->mDeviceId;
    		break;
    		case MSG_COUNTRY_CODE:
    			return app->mProfile->mCountry;
    		break;


		};
	}
	return "";
}

float getFloatData(int index)
{
	if(!gAppOpened)
		return -1.0f;

	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

	switch (index)
	{


	

	case MSG_SCORE_TYPE_3:
		return app->mProfile->mBestDriftDistance;
	break;

	case MSG_SCORE_TYPE_4:
		return app->mProfile->mTotalDistanceTraveled;
	break;

	case MSG_SCORE_TYPE_5:
		return app->mProfile->mBestLapTime;
	break;

	};
	return -1.0f;
}

void sendFloatData(int index, float val)
{

}



void sendIntData(int index, int val)
{
	//if(!gAppOpened)
		//return;
    
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
	onlineMenu* men;
	purchaseMenu* menp;
	mainMenu* mmen;

	switch (index)
	{
	case MSG_EXIT_INFO:

		mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
		if (mmen != NULL)			
		{
			if (val == 1 && app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
			{
				askForExit();					
			}	
			if (val == 0)
			{
				app->reqExit = 0;
			}
		}

		break;

            
		case MSG_SIGNED_IN:
			 app->mSignedIn = val;
			 
			break;

		case MSG_ONLINE_INVITES:

				 men = dynamic_cast<onlineMenu*>(app->mGui->getMenu(gui::OnlineMenu));
				 if (men != NULL)
				 {
					 men->mOnlineInvites = val;
					 if (app->mActiveMenu == gui::OnlineMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
					 {
						 if (val > 0 )
						 {
							men->imageInvites->mVisible = true;
						 }
						 else
						 {
							men->imageInvites->mVisible = false;
						 }
					 }
				 }

				break;

        case MSG_OUT_TIME:
            if (app->mActiveMenu == gui::PurchaseMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus && val > 10)
            {
                menp = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));
                if (menp != NULL)
                {
                    if (menp->mLikeOperation == 1)
                    {
                        app->mProfile->mFacebookLiked = 1;
                        app->mProfile->mGold += 5000;
                        app->mProfile->saveProfile();
                        
                        
                        menp->buttonFlike->mEnabled = false;
                        menp->labelFlike->mEnabled = false;
                        menp->labelFlikeVal->mEnabled = false;
                    }
                    else if (menp->mLikeOperation == 2)
                    {
                        app->mProfile->mRatedUs = 1;
                        app->mProfile->mGold += 5000;
                        app->mProfile->saveProfile();
                        
                        menp->buttonFlike->mEnabled = false;
                        menp->labelFlike->mEnabled = false;
                        menp->labelFlikeVal->mEnabled = false;
                    }
                    
                    menp->mLikeOperation = -1;
                }
            }
            
            break;
            
       	case MSG_CHART_INITED:
        			app->mProfile->mChartInited = val;
        			break;

		case MSG_HANDLE_INVITES:
			app->reqHandleInvites = val;
			break;


		case MSG_SHARE:
			app->reqShare = val;
			break;

		case MSG_PREPARE_NEW_ONLINE:
				app->prepareNewOnline();
				break;

		case MSG_INVITE_REQ:
			app->reqInvite = val;
			break;

		case MSG_DISCONNECT_REQ:
			app->reqDisconnect = val;
			break;
		case MSG_STATUS_DATA_READY:
			app->userCarStatusDataReady = val;
			break;

		case MSG_LOADING_FINISHED:
			app->mLoadingFinished = val;
			break;

		case MSG_CREATE_GAME_FAILED:

			if (val == 1)
			{
				app->labelAutoMatchTimer->mVisible = false;
				app->mCurrentStatus = UltimateRaceApp::MenuStatus;
				app->enableMenu();
				app->mGui->setMenu(gui::OnlineErrorMenu);
			}
			break;

		case MSG_SIGN_OPERATION:
			 app->reqSignOperation = val;
			break;

		case MSG_AUTOMATCH_REQ:
			app->reqAutoMatch = val;
			break;

		case MSG_MOREAPPS_READY:
			mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));
			mmen->mMoreAppsReady = true;
			if (app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
				mmen->buttonMoreApps->mVisible = true;
		break;

		case MSG_PLATE_EDITTEXT_VISIBILITY:
            app->mPlateEditTextVisibilityRequest = val;
			break;
            
		case MSG_HIGH_SCORE_LISTS:
            app->reqHighScores = val;
			break;
            
		case MSG_CHECK_ACHIVEMENTS:			
			app->reqCheckAchivements = val;
			break;

		case MSG_PLATE_EDITTEXT_CHECK:
            app->mPlateEditTextCheckRequest = val;
			break;

		case MSG_STORE_READY:
			profileRepository::setMarketReady(val);
			if (val == 1)
			{
				mmen = dynamic_cast<mainMenu*>(app->mGui->getMenu(gui::MainMenu));				
				if (app->mActiveMenu == gui::MainMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
					mmen->enablePurchaseShortCutIfAvailable();
			}
		break;
		case MSG_ADD1_READY:
			profileRepository::setAdd1Ready(val);
		break;
		case MSG_ADD2_READY:
			profileRepository::setAdd2Ready(val);
		break;
		case MSG_ADD3_READY:
            
            
			profileRepository::setAdd3Ready(val);
            
            if (app->mActiveMenu == gui::PurchaseMenu && app->mCurrentStatus == UltimateRaceApp::MenuStatus)
            {
                menp = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));
                if (menp != NULL)
                {
                    menp->buttonWVideo->mEnabled = true;
                    menp->labelWVideo->mEnabled = true;
                    menp->labelWVideoVal->mEnabled = true;
                }
            }
			break;
		case MSG_STORE_GOLD1:
			app->reqGold1 = val;
		break;
		case MSG_STORE_GOLD2:
			app->reqGold2 = val;
		break;
		case MSG_STORE_GOLD3:
			app->reqGold3 = val;
		break;
		case MSG_STORE_GOLD4:
			app->reqGold4 = val;
		break;
		case MSG_STORE_GEM1:
			app->reqGem1 = val;
		break;
		case MSG_STORE_GEM2:
			app->reqGem2 = val;
		break;
		case MSG_FACEBOOK:
			app->reqLikeFace = val;
		break;
		case MSG_RATE_US:
			app->reqRateUs = val;
		break;
		case MSG_WATCH_VIDEO:
			app->reqWatchVideo = val;
		break;
		case MSG_MOREAPPS_REQ:
			app->reqMoreapps = val;
		break;
		case MSG_GOLD_PLUS:
			if (val > 0)
			{
				app->mProfile->mGold += val;
				if (val > 10000)
				{
					app->mProfile->mPurchaseCount ++;
					app->mProfile->mProVersion = 1;
				}
			}
			else
			{
				app->mProfile->mGold += val;
				app->mProfile->mPurchaseCount --;
				if (app->mProfile->mPurchaseCount <= 0)
					app->mProfile->mProVersion = 0;
			}
			app->mProfile->saveProfile();
		break;
		case MSG_GEM_PLUS:
			if (val > 0)
			{
				app->mProfile->mGem += val;
				app->mProfile->mPurchaseCount ++;
				app->mProfile->mProVersion = 1;
			}
			else
			{
				app->mProfile->mGem += val;
				app->mProfile->mPurchaseCount --;
				if (app->mProfile->mPurchaseCount <= 0)
					app->mProfile->mProVersion = 0;
			}
			app->mProfile->saveProfile();
		break;

		case MSG_BANNER_ACTIVE:
			app->reqBanner = val;
		break;
		case MSG_INTERSTITIAL:
			app->reqInterstitial = val;
		break;
        /*case MSG_MARKET_BUT_ENABLE:
            menp = dynamic_cast<purchaseMenu*>(app->mGui->getMenu(gui::PurchaseMenu));
			if (val == 0)
            {
                
                menp->buttonPurchaseGold1->mEnabled = true;
                menp->labelPur1->mEnabled = true;
                menp->labelPurVal1->mEnabled = true;
            }
            
            if (val == 6)
            {
                
                menp->buttonPurchaseGold1->mEnabled = false;
                menp->labelPur1->mEnabled = false;
                menp->labelPurVal1->mEnabled = false;
            }
        break;*/
            
            
	};
}


int getIntData(int index)
{
	if(!gAppOpened)
		return 0;

	int mi;
    
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
	onlineMenu* men;

	switch (index)
	{
		case MSG_CHART_INITED:
			return  app->mProfile->mChartInited;
			break;
		case MSG_CURRENT_STATUS:
			return  (int)app->mCurrentStatus;
			break;

		case MSG_SHARE:
			return app->reqShare;
			break;

		case MSG_EXIT_INFO:
			return app->reqExit;
			break;
			

		case MSG_HANDLE_INVITES:
			return  app->reqHandleInvites;
			break;

		case MSG_INVITE_REQ:
			return  app->reqInvite;
			break;

		case MSG_DISCONNECT_REQ:
			return  app->reqDisconnect;
			break;


		case MSG_PARTIPICANT_MODE:
			return  app->mParticipantMode;
			break;

		case MSG_STATUS_DATA_READY:
			return  app->userCarStatusDataReady;
			break;

		case MSG_LOADING_FINISHED:
				return  app->mLoadingFinished;
				break;

		case MSG_SIGN_OPERATION:
			return  app->reqSignOperation;
			break;

		case MSG_AUTOMATCH_REQ:
			return app->reqAutoMatch;
			break;

		case MSG_MIN_PLAYERS:
			return app->getNumberOfPlayerToStartGame();
			break;

		case MSG_PLATE_EDITTEXT_VISIBILITY:
			return app->mPlateEditTextVisibilityRequest;
            break;
            
		case MSG_HIGH_SCORE_LISTS:
			return app->reqHighScores;
            break;
            
		case MSG_PLATE_EDITTEXT_CHECK:
			return app->mPlateEditTextCheckRequest;
            break;
            
		case MSG_GAME_COUNT:
			return app->mProfile->mTotalRaceCount;
		break;

		case MSG_CAN_NAVIGATE:
			if (app->mActiveMenu == gui::MainMenu)
			{
				//engine::getInstance()->mSoundManager->stopAllSounds();
				return 0;
			}
			return 1;
		break;
            
		case MSG_CHECK_ACHIVEMENTS:			
			return app->reqCheckAchivements;
			break;

			
		case MSG_SCORE_TYPE_1:
			return app->mProfile->getPerfectCarCount();
		break;

		case MSG_SCORE_TYPE_2:
			return app->mProfile->mOnlineMedals;
		break;


		case MSG_CURRENT_CAR:
			mi =  app->mProfile->mActiveCar;
			return mi;
		break;

		case MSG_STORE_GOLD1:
			return app->reqGold1;
		break;
		case MSG_STORE_GOLD2:
			return app->reqGold2;
		break;
		case MSG_STORE_GOLD3:
			return app->reqGold3;
		break;
		case MSG_STORE_GOLD4:
			return app->reqGold4;
		break;
		case MSG_STORE_GEM1:
			return app->reqGem1;
		break;
		case MSG_STORE_GEM2:
			return app->reqGem2;
		break;
		case MSG_FACEBOOK:
			return app->reqLikeFace;
		break;
		case MSG_RATE_US:
			return app->reqRateUs;
		break;
		case MSG_WATCH_VIDEO:
			return app->reqWatchVideo;
		break;
		case MSG_MOREAPPS_REQ:
			return app->reqMoreapps;
		break;
		case MSG_PRO_VERSION:
			return app->mProfile->mProVersion;
		break;
		case MSG_BANNER_ACTIVE:
			return app->reqBanner;
		break;
		case MSG_INTERSTITIAL:
			return app->reqInterstitial;
		break;
            
	};
	return 0;
}

void sendAvatarTexture( char *bIn, int size, std::string owner, std::string nick)
{

	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		profilePicture pp;
		pp.mTextureBufferSize = size;
		pp.mOwnerid = owner;
		pp.mNickName = nick;
		pp.mTextureBuffer = NULL;
		if (size > 0)
		{
			pp.mTextureBuffer = new unsigned char[size];
			for(int i = 0; i < size; i++)
			{
				pp.mTextureBuffer[i] = bIn[i];
			}
		}
		
		app->mProfilePictures.push_back(pp);

	}

}


void sendPlateTexture( std::string text)
{

    
	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
        
        
		LOGE("Plate Texture Request Sended");
		app->createPlateTexture(text);
	}
    
}

void backPressed()
{
	if (engine::getInstance()->mGame != NULL)
	{	
		engine::getInstance()->mGame->backPressed();
	}
}

void refreshOrientation()
{


	
}

unsigned char* getNetwotkData( int index)
{
    UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
    
    
    
    
    
    unsigned char* data;
    if (index == 1)
    {
        data = app->mUserCarNetworkInfo.serialize();
    }
    else if (index == 2)
    {
        data = app->mUserCarReadyNetworkInfo.serialize();
    }
    else if (index == 3)
    {
        data = app->mUserCarStatusNetworkInfo.serialize();
    }
    
    
    return data;
}

void sendNetwotkData(unsigned char* jbIn, int size, std::string sender)
{
    UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);
    
    
    
    if (gApp != NULL)
    {
        unsigned char* data = jbIn;
        
        int type = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
        if (type == 1)
        {
            LOGE("multiplayerCarNetworkInfo NETWORK MESSAGE TAKEN");
            multiplayerCarNetworkInfo mesin;
            mesin.mPlayerNetworkId = sender;
            mesin.deserialize(data);
            app->mCarNetworkInfoMessages.push_back(mesin);
        }
        else if (type == 2)
        {
            LOGE("multiplayerCarReadyNetworkInfo NETWORK MESSAGE TAKEN");
            multiplayerCarReadyNetworkInfo mesin;
            mesin.mPlayerNetworkId = sender;
            mesin.deserialize(data);
            app->mCarReadyNetworkInfoMessages.push_back(mesin);
        }
        else if (type == 3)
        {
            multiplayerCarStatusNetworkInfo mesin;
            mesin.mPlayerNetworkId = sender;
            mesin.deserialize(data);
            app->mCarStatusNetworkInfoMessages.push_back(mesin);
        }
        else
        {
            LOGE("UNKNOWN NETWORK MESSAGE TYPE");
        }
        
    }
    
}

void sendAchivementStatus(int index, int val)
{
	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		app->mProfile->mAchivementStatus[index] = val;
        
        if (val == 2 && index >=5)
        {
            if (index % 2 == 1)
                app->mProfile->mGold += 250;
            else
                app->mProfile->mGold += 750;
        }
	}
}

int getAchivementStatus(int index)
{
	if (gApp != NULL)
	{
		UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(gApp);

		return app->mProfile->mAchivementStatus[index];
	}
    return 0;
}

#endif







