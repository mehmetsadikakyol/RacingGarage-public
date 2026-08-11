package com.digitaldash.racinggarage;


import java.io.File;
import java.io.FileOutputStream;
import java.net.ConnectException;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;
import java.util.List;
import java.util.Timer;
import java.util.TimerTask;

import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;


import com.google.android.gms.ads.AdRequest;
import com.google.android.gms.ads.AdView;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.games.PlayGames;



import msA.Engine.game;


import android.content.ComponentName;
import android.content.Context;
import android.content.Intent;
import android.content.pm.ActivityInfo;
import android.content.pm.PackageInfo;
import android.content.pm.PackageManager;
import android.content.pm.PackageManager.NameNotFoundException;
import android.content.pm.ResolveInfo;
import android.graphics.Bitmap;
import android.graphics.Typeface;
import android.hardware.SensorManager;
import android.net.Uri;
import android.opengl.GLES20;
import android.opengl.GLSurfaceView;
import android.os.Environment;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.MotionEvent;
import android.view.View;
import android.widget.EditText;
import android.app.Activity;
import android.provider.Settings.System;
 
import com.android.billingclient.api.BillingFlowParams;
import com.android.billingclient.api.ProductDetails;
public class view extends GLSurfaceView {
   
 
	public Context mContext;
	
	public RacingGarageActivity mActivity;
	
	public int mWidth;
	public int mHeight;
	
	public float mRatio;
	public float mDensity;
	public float mScaledDensity;
	public boolean mSurfaceCreateMessageTaken;
	
	public renderer mRenderer;
	
	public float mSensorX;
	public float mSensorY;
	public float mSensorZ;
	
	public String mStoragePath;
	
	public boolean mBackPressed;
	
	public boolean mSurfaceCreated = false;
	
	public boolean mFirstSignMessage = false;
	
	public EditText editTextPlate;
	
	public boolean mSignedIn = false;
	
	boolean mSignInProgress = false;
	
	boolean mSignInClicked = false;
	
	public boolean mSendPlateData;
	
	public boolean mSendLoadingFinishData;
	
	public boolean mRoomClosed;
	
    public view(Context context) 
    {
    		
    	
    	
        super(context);

        mRoomClosed = true;
        
        mSurfaceCreateMessageTaken = false;
        
        mSendLoadingFinishData = false;
        
        mSensorX = 0.0f; 
    	mSensorY = 0.0f;
    	mSensorZ = 0.0f;
    	mSendPlateData = false;
    	mBackPressed = false;
        
        Log.e( "msA", "View Started" );
        
        mContext = context;
        
        mActivity = (RacingGarageActivity) context;
        
        PackageInfo info = null;
        try 
        {          
        	info = getContext().getPackageManager().getPackageInfo(mContext.getPackageName(), 0);        	
        } 
        catch( NameNotFoundException e )
        {
           Log.e( "CRITICAL ERROR", e.toString() );
           return;
        }
         
        

    
		String state = Environment.getExternalStorageState();
		if(Environment.MEDIA_MOUNTED.equals(state)) 
		{
		    File baseDirFile = context.getExternalFilesDir(null);
		    if(baseDirFile == null) 
		    {
		    	mStoragePath = context.getFilesDir().toString();
		    } 
		    else 
		    {
		    	mStoragePath = baseDirFile.toString();
		    }
		} 
		else 
		{
			mStoragePath = context.getFilesDir().toString();
		}
		 
		File dir = new File (mStoragePath);  
     	if (!dir.exists())
        {
     		dir.mkdirs();
        } 
     	
        
      	
		String deviceID = "AND" + System.getString(mContext.getContentResolver(), System.ANDROID_ID);
		
		String countryCode = mContext.getResources().getConfiguration().locale.getCountry();
		
		msA.Engine.game.sendStringData(1, deviceID);
		msA.Engine.game.sendStringData(2, countryCode);
		msA.Engine.game.sendStringData(3, mStoragePath);
		
        msA.Engine.game.createApp(info.applicationInfo.sourceDir);

        this.setKeepScreenOn(true); 
        
        DisplayMetrics metrics = new DisplayMetrics();
        ((Activity) context).getWindowManager().getDefaultDisplay().getMetrics(metrics);
        
    	mWidth = metrics.widthPixels;
		mHeight =  metrics.heightPixels;
		mDensity = metrics.density;
		mScaledDensity = metrics.scaledDensity;
		
		mRatio = (float) mWidth / mHeight;       
		
		setEGLContextClientVersion(2); 
		    
		eglConfigChooser mChooser = new eglConfigChooser();	    
	    setEGLConfigChooser(mChooser);
	  
		mRenderer = new renderer(); 
		mRenderer.init(this);
		setRenderer(mRenderer);
		
		Log.e( "msA", "View ended" );
    }
    

   
   
    
    public boolean onTouchEvent(final MotionEvent event) 
    {
       
    	int index = event.getActionIndex();

 
        int eventaction = event.getAction();  
        int actioncode = eventaction & MotionEvent.ACTION_MASK;
        
    	for (int i = 0; i < event.getPointerCount(); i++)
    	{  		
    		
            if (index == i)
            {
	            if (actioncode == MotionEvent.ACTION_DOWN || actioncode == MotionEvent.ACTION_POINTER_DOWN)
	            {           
	            	// finger touches the screen            	 	
	            	game.updateInputManager(0, event.getPointerId(i), event.getX(i), event.getY(i), 0);	            	
	            }	
	            else if (actioncode == MotionEvent.ACTION_MOVE )
	            { 
	            	game.updateInputManager(1, event.getPointerId(i), event.getX(i), event.getY(i), 0);	            	
	            }
	            else if (actioncode == MotionEvent.ACTION_UP || actioncode == MotionEvent.ACTION_POINTER_UP || actioncode == MotionEvent.ACTION_CANCEL)
	            { 
	            	game.updateInputManager(2, event.getPointerId(i), event.getX(i), event.getY(i), 0);
	            }
            }
            else
            {
	            if (actioncode == MotionEvent.ACTION_MOVE )
	            { 
	            	game.updateInputManager(1, event.getPointerId(i), event.getX(i), event.getY(i), 0);	            	
	            }
            }
     	}
        return true;
    }
    

     static class renderer implements GLSurfaceView.Renderer {
    
    	public boolean mPaused;
    	public view mView;
    	
    	public long startTime;
    	public long endTime;
    	
    	
    	
    	public void init(view v)
    	{
    		mPaused = false;
    		
    		mView = v;
    		//Thread.currentThread().setPriority(Thread.MAX_PRIORITY);
    		
    		startTime = java.lang.System.currentTimeMillis();
    	}
    	
      	private void shareScreenshot() 
    	{
    		

    	    try {
    	        // image naming and path  to include sd card  appending name you choose for file
    	        String snapshotPath = mView.mStoragePath  + "/snapshot.jpg";
    	     
    	        // create bitmap screen capture
    	        /*final RacingGarageActivity act = (RacingGarageActivity)mView.mContext;
    	        View v1 = act.getWindow().getDecorView().getRootView();
    	        v1.setDrawingCacheEnabled(true);
    	        Bitmap bitmap = Bitmap.createBitmap(v1.getDrawingCache());
    	        v1.setDrawingCacheEnabled(false);*/
    	        
    	        /*mView.setDrawingCacheEnabled(true);
    	        Bitmap bitmap = Bitmap.createBitmap(mView.getDrawingCache());
    	        mView.setDrawingCacheEnabled(false);*/
    	        
    	        int screenshotSize = mView.mWidth * mView.mHeight;
    	        ByteBuffer bb = ByteBuffer.allocateDirect(screenshotSize * 4);
    	        bb.order(ByteOrder.nativeOrder());
    	        GLES20.glReadPixels(0, 0, mView.mWidth, mView.mHeight, GLES20.GL_RGBA, GLES20.GL_UNSIGNED_BYTE, bb);
    	        int pixelsBuffer[] = new int[screenshotSize];
    	        bb.asIntBuffer().get(pixelsBuffer);
    	        bb = null;

    	        for (int i = 0; i < screenshotSize; ++i) 
    	        {
    	            // The alpha and green channels' positions are preserved while the      red and blue are swapped
    	            pixelsBuffer[i] = ((pixelsBuffer[i] & 0xff00ff00)) |    ((pixelsBuffer[i] & 0x000000ff) << 16) | ((pixelsBuffer[i] & 0x00ff0000) >> 16);
    	        }

    	        Bitmap bitmap = Bitmap.createBitmap(mView.mWidth, mView.mHeight, Bitmap.Config.ARGB_8888);
    	        bitmap.setPixels(pixelsBuffer, screenshotSize-mView.mWidth, -mView.mWidth, 0, 0, mView.mWidth, mView.mHeight);

    	        File imageFile = new File(snapshotPath);

    	        FileOutputStream outputStream = new FileOutputStream(imageFile);
    	        bitmap.compress(Bitmap.CompressFormat.JPEG, 40, outputStream);
    	       
    	        outputStream.flush();
    	        outputStream.close();
    	        
    	        
    	        Uri uri = Uri.parse("file:///" + snapshotPath);
    	       
    	        Intent shareIntent2 = new Intent(android.content.Intent.ACTION_SEND);    	        
    	        shareIntent2.setType("text/plain");
    	        shareIntent2.putExtra(android.content.Intent.EXTRA_TEXT, "https://play.google.com/store/apps/details?id=com.digitaldash.racinggarage");    	  
    	        shareIntent2.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);	  
    	        mView.mContext.startActivity(Intent.createChooser(shareIntent2, "Share Racing Garage Link"));
    	     

    	        Intent shareIntent = new Intent(android.content.Intent.ACTION_SEND);
    	        shareIntent.setType("image/jpeg");    	       
    	        shareIntent.putExtra(Intent.EXTRA_STREAM, uri);
    	        shareIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);
    	        mView.mContext.startActivity(Intent.createChooser(shareIntent, "Share Your Car Picture"));
    	        


    	       
    	       /* PackageManager pm = mView.getContext().getPackageManager();
    	  
    	        List<ResolveInfo> activityList = pm.queryIntentActivities(shareIntent, 0);
    	  
    	          for (final ResolveInfo app : activityList) 
    	  
    	          {
    	  
    	              if ((app.activityInfo.name).contains("facebook")) 
    	  
    	              {
    	  
    	                final ActivityInfo activity = app.activityInfo;
    	  
    	                final ComponentName name = new ComponentName(activity.applicationInfo.packageName, activity.name);
    	  
    	               shareIntent.addCategory(Intent.CATEGORY_LAUNCHER);
    	  
    	               shareIntent.setFlags(Intent.FLAG_ACTIVITY_NEW_TASK | Intent.FLAG_ACTIVITY_RESET_TASK_IF_NEEDED);
    	  
    	               shareIntent.setComponent(name);
    	  
    	               mView.getContext().startActivity(shareIntent);
    	  
    	               break;
    	  
    	             }
    	  
    	           }*/
    	          
    	       
    	    }
    	    catch (Throwable e) 
    	    {
    	        // Several error may come out with file handling or OOM
    	        e.printStackTrace();
    	    }
    	}
      	
    	private void launchPurchase(RacingGarageActivity act, String productId)
    	{
    		if (act.productDetailsArray == null || act.productDetailsArray.size() == 0)
    			return;

    		ProductDetails toPurchaseProduct = null;
    		for (int i = 0; i < act.productDetailsArray.size(); i++) {
    			ProductDetails details = act.productDetailsArray.get(i);
    			if (details.getProductId().equals(productId)) {
    				toPurchaseProduct = details;
    			}
    		}
    		if (toPurchaseProduct == null)
    			return;

    		String offerToken = toPurchaseProduct.getOneTimePurchaseOfferDetails().getOfferToken();

    		BillingFlowParams.ProductDetailsParams productDetailsParams =
    				BillingFlowParams.ProductDetailsParams.newBuilder()
    						.setProductDetails(toPurchaseProduct)
    						.setOfferToken(offerToken)
    						.build();

    		BillingFlowParams billingFlowParams = BillingFlowParams.newBuilder()
    				.setProductDetailsParamsList(java.util.Collections.singletonList(productDetailsParams))
    				.build();

    		act.billingClient.launchBillingFlow(act, billingFlowParams);
    	}

    	public void updateGameRequest()
    	{
    		final RacingGarageActivity act = (RacingGarageActivity)mView.mContext;

    		class UpdateUIText implements Runnable
            {
             
				public EditText mEditText;
				public String mStr;
            	public UpdateUIText(EditText editText, String str)
            	{
            		mEditText = editText;
            		mStr = str;
            	}
            	public void run() 
            	{            		
            		mEditText.setText(mStr);
            	}
            }
			
			class UpdateUI implements Runnable
            {
             
				public EditText mEditText;
				public int visibility;
            	public UpdateUI(EditText editText, int vis)
            	{
            		mEditText = editText;
            		visibility = vis;
            	}
            	public void run() 
            	{
            		
            		mEditText.setVisibility(visibility);
            	}
            }
			
			class UpdateGoogleIn implements Runnable
            {
				public int mOperationType;
				
            	public UpdateGoogleIn(int operation)
            	{
            		mOperationType = operation;
            	}
            	public void run() 
            	{
            		if (mOperationType == 1)
            		{
            			if (!mView.mSignInProgress)
            			{
            				mView.mSignInClicked = true;
            				mView.mSignInProgress = true;
            				act.signIn();
            			}
            		}
            		else if(mOperationType == 2)
            		{
            			if (mView.mSignedIn)
            			{
            				mView.mSignInClicked = false;
            				mView.mSignInProgress = false;
            				mView.mSignedIn = false;
            		        // show sign-in button, hide the sign-out button
            				msA.Engine.game.sendIntData(20, 0);
            		     }
            		}
            		
            	}
            }
			
			
			
			class UpdateInterstitial implements Runnable
            {
             
				public InterstitialAd mInterstitialAd;
				public int reqType;
			
            	public UpdateInterstitial(InterstitialAd ad, int req)
            	{
            		mInterstitialAd = ad;
            		reqType = req;
            		
            	}
            	public void run()
            	{
            		if (reqType == 1 && mInterstitialAd != null)
            		{
	     				mInterstitialAd.show(act);
            		}
            	}
            }
			
			class MultiplayerRunnable implements Runnable
            {
             
				public int reqType;
			
            	public MultiplayerRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		if (reqType == 1)
            		{
		     			act.startQuickGame();
            		}
            		else if (reqType == 2)
            		{
		     			act.sendReadySignal();
            		}
            		else if (reqType == 3)
            		{
		     			act.sendStatusData();
            		}
            		else if (reqType == 4)
            		{
		     			act.leaveRoom();
            		}
            		else if (reqType == 5)
            		{
		     			act.invite();
            		}
            		else if (reqType == 6)
            		{
		     			act.handleInvites();
            		}
            	}
            }
			
			class UpdateExitRequest implements Runnable
            {
             	public UpdateExitRequest()
            	{
        		
            	}
            	public void run() 
            	{	
            		act.exitFromGame();
            	}
            }
			
			
			 if (act.mSendMarketReadySignal == true)
			 {
				 act.mSendMarketReadySignal = false;
	            //send market ready signal
				 msA.Engine.game.sendIntData(32, 1); 
			 }
			int plateVisReq = msA.Engine.game.getIntData(4);
			int highScoresVisReq = msA.Engine.game.getIntData(6);
			int plateChkReq = msA.Engine.game.getIntData(8);			
			int interstitialvis = msA.Engine.game.getIntData(47);
			int singoperation = msA.Engine.game.getIntData(21);
			int checkAchivement = msA.Engine.game.getIntData(16);
			int reqAutoMatch = msA.Engine.game.getIntData(60);
			int loadfinished = msA.Engine.game.getIntData(65);
			int reqDisconnect = msA.Engine.game.getIntData(66);
			int reqInvite = msA.Engine.game.getIntData(67);
			int reqHandleInvites = msA.Engine.game.getIntData(71);
			int gold1req = msA.Engine.game.getIntData(33);
			int gold2req = msA.Engine.game.getIntData(34);
			int gold3req = msA.Engine.game.getIntData(35);
			int gold4req = msA.Engine.game.getIntData(36);
			int gem1req = msA.Engine.game.getIntData(37);
			int gem2req = msA.Engine.game.getIntData(38);
			int facelike = msA.Engine.game.getIntData(39);
			int watchvideo = msA.Engine.game.getIntData(40);
			int rateus = msA.Engine.game.getIntData(49);
			int moreapps = msA.Engine.game.getIntData(53);
			int sharescore = msA.Engine.game.getIntData(19);
			int exitReq = msA.Engine.game.getIntData(7);
			
			if (exitReq != 0)
			{
				msA.Engine.game.sendIntData(7, 0);
				act.runOnUiThread(new UpdateExitRequest());
			}
			
			if (sharescore != 0)
			{
				msA.Engine.game.sendIntData(19, 0);
				
				shareScreenshot();
			}
			
			if (reqDisconnect != 0)
			{ 
				msA.Engine.game.sendIntData(66, 0);
				act.runOnUiThread(new MultiplayerRunnable(4));						
			}
			
			if (loadfinished != 0)
			{
				msA.Engine.game.sendIntData(65, 0);	
				if (mView.mSendLoadingFinishData)
				{
					act.runOnUiThread(new MultiplayerRunnable(2));
					mView.mSendLoadingFinishData = false;
				}				
			}
			
			
			
			if (singoperation != 0)
			{
				msA.Engine.game.sendIntData(21, 0);	
				act.runOnUiThread(new UpdateGoogleIn(singoperation));	
			}
			
			if (reqHandleInvites != 0)
			{
				msA.Engine.game.sendIntData(71, 0);	
				try
				{								
					if (mView.mSignedIn) 
	    			{ 
						act.runOnUiThread(new MultiplayerRunnable(6));
		    		}
					else
					{
						act.runOnUiThread(new UpdateGoogleIn(1));	
					}
				}
				catch(Exception e)
				{
				}
			}
			
			if (reqInvite != 0)
			{
				msA.Engine.game.sendIntData(67, 0);	
				try
				{								
					if (mView.mSignedIn) 
	    			{ 
						act.runOnUiThread(new MultiplayerRunnable(5));
		    		}
					else
					{
						act.runOnUiThread(new UpdateGoogleIn(1));	
					}
				}
				catch(Exception e)
				{
				}
			}
			if (reqAutoMatch != 0)
			{
				msA.Engine.game.sendIntData(60, 0);	
				try
				{								
					if (mView.mSignedIn) 
	    			{ 
						act.runOnUiThread(new MultiplayerRunnable(1));
		    		}
					else
					{
						act.runOnUiThread(new UpdateGoogleIn(1));	
					}
				}
				catch(Exception e)
				{
				}
				
			}
			
		
		      
			if (checkAchivement != 0)
			{ 
				msA.Engine.game.sendIntData(16, 0);	
				try
				{								
					if (mView.mSignedIn) 
	    			{ 
						for (int i = 0; i < 15; i++)
		                {
		                    int status = msA.Engine.game.getAchivementStatus(i);
		                    		
		                    if (status == 1)
		                    {
								String achievement_id = "";
								if (i == 0)
									achievement_id = "CgkIpLTpvP4EEAIQAQ";
								else if (i == 1)
									achievement_id = "CgkIpLTpvP4EEAIQBw";
								else if (i == 2)
									achievement_id = "CgkIpLTpvP4EEAIQCA";
								else if (i == 3)
									achievement_id = "CgkIpLTpvP4EEAIQCQ";
								else if (i == 4)
									achievement_id = "CgkIpLTpvP4EEAIQCg";
								else if (i == 5)
			                        achievement_id = "CgkIpLTpvP4EEAIQDQ";
			                    else if (i == 6)
			                        achievement_id = "CgkIpLTpvP4EEAIQEg";
			                    else if (i == 7)
			                        achievement_id = "CgkIpLTpvP4EEAIQDg";
			                    else if (i == 8)
			                        achievement_id = "CgkIpLTpvP4EEAIQEw";
			                    else if (i == 9)
			                        achievement_id = "CgkIpLTpvP4EEAIQDw";
			                    else if (i == 10)
			                        achievement_id = "CgkIpLTpvP4EEAIQFA";
			                    else if (i == 11)
			                        achievement_id = "CgkIpLTpvP4EEAIQEA";
			                    else if (i == 12)
			                        achievement_id = "CgkIpLTpvP4EEAIQFQ";
			                    else if (i == 13)
			                        achievement_id = "CgkIpLTpvP4EEAIQEQ";
			                    else if (i == 14)
			                        achievement_id = "CgkIpLTpvP4EEAIQFg";	
								
								PlayGames.getAchievementsClient(act).unlock(achievement_id);
								
								msA.Engine.game.sendAchivementStatus(i, 2);
		                    }
		                }
		    		}
				}
				catch(Exception e)
				{
					//mView.mGoogleApiClient.reconnect();  
				}
			}
			
			
			
			
			
			if (interstitialvis != 0)
			{
				msA.Engine.game.sendIntData(47, 0);	
				if (interstitialvis == 1 && act.mInterstitialAd != null)
				{					
					act.runOnUiThread(new UpdateInterstitial(act.mInterstitialAd, interstitialvis));				
				}
				else if (interstitialvis == 3)
				{
					if (act.mInterstitialAd == null)
					{
						act.runOnUiThread(new Runnable() {
							public void run() {
								act.loadInterstitialAd();
							}
						});
					}
				}
			}
			
			if (facelike != 0)
			{
				msA.Engine.game.sendIntData(39, 0);				
				mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://www.facebook.com/digitaldashgames")));
			}
			if (rateus != 0)
			{
				msA.Engine.game.sendIntData(49, 0);				
				mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://play.google.com/store/apps/details?id=com.digitaldash.racinggarage")));
			}
			if (moreapps != 0)
			{
				msA.Engine.game.sendIntData(53, 0);
				mView.mContext.startActivity(new Intent(Intent.ACTION_VIEW, Uri.parse("https://play.google.com/store/apps/developer?id=Digital+Dash")));
			}
			
			if (gold1req != 0)
			{
				msA.Engine.game.sendIntData(33, 0);
				launchPurchase(act, "rg_purchase_50000_gold");
			}

			if (gold2req != 0)
			{
				msA.Engine.game.sendIntData(34, 0);
				launchPurchase(act, "rg_purchase_100000_gold");
			}
			if (gold3req != 0)
			{
				msA.Engine.game.sendIntData(35, 0);
				launchPurchase(act, "rg_purchase_250000_gold");
			}
			if (gold4req != 0)
			{
				msA.Engine.game.sendIntData(36, 0);
				launchPurchase(act, "rg_purchase_750000_gold");
			}
			if (gem1req != 0)
			{
				msA.Engine.game.sendIntData(37, 0);
				launchPurchase(act, "rg_purchase_25_gem");
			}
			if (gem2req != 0)
			{
				msA.Engine.game.sendIntData(38, 0);
				launchPurchase(act, "rg_purchase_50_gem");
			}

			if (watchvideo != 0)
			{
				msA.Engine.game.sendIntData(40, 0);
			}
			
			
			if (plateChkReq != 0)
			{
				msA.Engine.game.sendIntData(8, 0);	
				String currentPlateText = msA.Engine.game.getStringData(5);
				if (currentPlateText.compareTo(mView.editTextPlate.getText().toString()) != 0)
				{
					act.runOnUiThread(new UpdateUIText(mView.editTextPlate, currentPlateText));						
				}
			}
			
			if (plateVisReq != 0)
			{
				msA.Engine.game.sendIntData(4, 0);	
				if (plateVisReq == 1)
					act.runOnUiThread(new UpdateUI(mView.editTextPlate, View.VISIBLE));					
				else
					act.runOnUiThread(new UpdateUI(mView.editTextPlate, View.GONE));				
			}
			
			if (highScoresVisReq != 0)
			{
				msA.Engine.game.sendIntData(6, 0);	
				try
				{								
					if (mView.mSignedIn) 
	    			{ 
						//update high Scores first
						act.sendHighScores();
						
						final int REQUEST_LEADERBOARD = 1;
						PlayGames.getLeaderboardsClient(act).getAllLeaderboardsIntent()
							.addOnSuccessListener(new com.google.android.gms.tasks.OnSuccessListener<Intent>() {
								public void onSuccess(Intent intent) {
									act.startActivityForResult(intent, REQUEST_LEADERBOARD);
								}
							});
		    		}
				}
				catch(Exception e)
				{
				}
			
			}
			
			if (mView.mSendPlateData)
			{
				mView.mSendPlateData = false;
				sendPlate(mView.editTextPlate.getText().toString());
			}
			
    	}
    	
    	public void updatePostGameRequest()
    	{
    		final RacingGarageActivity act = (RacingGarageActivity)mView.mContext;
    		
    		class UpdateBanner implements Runnable
            {
             
				public AdView mAdView;
				public int visibility;
            	public UpdateBanner(AdView ad, int vis)
            	{
            		mAdView = ad;
            		visibility = vis;
            	}
            	public void run() 
            	{
            		
            		mAdView.setVisibility(visibility);
            	}
            }
    		
    		class MultiplayerRunnable implements Runnable
            {
             
				public int reqType;
			
            	public MultiplayerRunnable(int req)
            	{
    
            		reqType = req;
            		
            	}
            	public void run() 
            	{
            		if (reqType == 1)
            		{
		     			act.startQuickGame();
            		}
            		else if (reqType == 2)
            		{
		     			act.sendReadySignal();
            		}
            		else if (reqType == 3)
            		{
		     			act.sendStatusData();
            		}
            		else if (reqType == 4)
            		{
		     			act.leaveRoom();
            		}
            		else if (reqType == 5)
            		{
		     			act.invite();
            		}
            		else if (reqType == 6)
            		{
		     			act.handleInvites();
            		}
            	}
            	
            	
            }
    		
    		int statusdataready = msA.Engine.game.getIntData(64);
    		int bannervis = msA.Engine.game.getIntData(46);
			
    		
    		if (bannervis != 0)
			{
				msA.Engine.game.sendIntData(46, 0);	
				if (act.mAdView != null)
				{
					if (bannervis == 1)
						act.runOnUiThread(new UpdateBanner(act.mAdView, View.VISIBLE));					
					else
						act.runOnUiThread(new UpdateBanner(act.mAdView, View.GONE));
				}
			}
			
			if (statusdataready != 0)
			{
				msA.Engine.game.sendIntData(64, 0);
				
				if (!mView.mRoomClosed)
				{
					if (mView.mSignedIn)
					{
						act.runOnUiThread(new MultiplayerRunnable(3));
					}
				}
			}
    		
    	}
    	
		@Override
		public void onDrawFrame(GL10 gl) 
		{
			
			final RacingGarageActivity act = (RacingGarageActivity)mView.mContext;
			
			if (mPaused) 
				return;
			
			if (act.mPaused) 
				return;
			
			if (act.mExited)
				return;
			
			if (mView.mSurfaceCreateMessageTaken)
			{
				mView.mSurfaceCreateMessageTaken = false;
				createSurface();
			}
			
			// if !gameplaystatus
			if (msA.Engine.game.getIntData(9) != 3)
			{
		    	if (act.mSensorRegistered)
		    	{
		    		act.mSensorManager.unregisterListener(act);
		    		act.mSensorRegistered = false;
		    	}
		    	
		    	updateGameRequest();
			}
			else
			{
				if (!act.mSensorRegistered)
		    	{
		    		act.mSensorManager.registerListener(act, act.mAccelerometer, SensorManager.SENSOR_DELAY_GAME);
		    		act.mSensorRegistered = true;
		    	}
			}
		
			
			
			game.updateInputManager(3, 0, mView.mSensorX , mView.mSensorY, mView.mSensorZ );
			
			if(mView.mBackPressed)
			{
				msA.Engine.game.backPressed();
				mView.mBackPressed = false;
			}
			
			if (act.mPaused) 
				return;
				
			msA.Engine.game.step();
			
		
			updatePostGameRequest();
			
			
			endTime = java.lang.System.currentTimeMillis();
		    long dt = endTime - startTime;
		    
		    if (dt < 33)
		    {
				try 
				{
					Thread.yield();
					Thread.sleep(33 - dt);					
				} 
				catch (InterruptedException e) 
				{
					// TODO Auto-generated catch block
					//e.printStackTrace();
				}
		    }
		    
		    startTime = java.lang.System.currentTimeMillis();
			

			
			
		}
		@Override
		public void onSurfaceChanged(GL10 gl, int width, int height) 
		{
			
			
			mView.mWidth = width;
		    mView.mHeight =  height;
		    
			if (mView.mSurfaceCreateMessageTaken)
			{
				Log.e("MSA", "Surface changed : " + Integer.toString(width) + ", " + Integer.toString(height));
				mView.mSurfaceCreateMessageTaken = false;
				createSurface();
			}			
			
			
		}
		
		public void createSurface()
		{
			msA.Engine.game.init(mView.mWidth, mView.mHeight, 1);
						
			msA.Engine.game.surfaceCreated();
			
			mView.mSurfaceCreated = true;
			
			if (mView.mFirstSignMessage)
				msA.Engine.game.sendIntData(20, 1);
			
			String str = msA.Engine.game.getStringData(5);
			
			class UpdateUI implements Runnable
            {
             
				public EditText mEditText;
				public String mStr;
            	public UpdateUI(EditText editText, String str)
            	{
            		mEditText = editText;
            		mStr = str;
            	}
            	public void run() 
            	{            		
            		mEditText.setText(mStr);
            	}
            }
			
			final RacingGarageActivity act = (RacingGarageActivity)mView.mContext;
			act.runOnUiThread(new UpdateUI(mView.editTextPlate, str));
			
			sendPlate(str);

		}
		
		@Override
		public void onSurfaceCreated(GL10 gl, EGLConfig arg1)
		{
			mView.mSurfaceCreateMessageTaken = true;
	        DisplayMetrics metrics = new DisplayMetrics();
	        ((Activity) mView.mContext).getWindowManager().getDefaultDisplay().getMetrics(metrics);
	        
	        mView.mWidth = metrics.widthPixels;
	        mView.mHeight =  metrics.heightPixels;
		
		}
		
		void sendPlate(String PlateText)
		{
	    	msA.Engine.game.sendPlateTexture(PlateText);	

		}
    }

}
