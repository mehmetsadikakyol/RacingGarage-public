package com.digitaldash.racinggarage;


import com.google.android.gms.ads.*;
import com.google.android.gms.common.ConnectionResult;
import com.google.android.gms.common.api.GoogleApiClient;
import com.google.android.gms.common.images.ImageManager;
import com.google.android.gms.games.Games;
import com.google.android.gms.games.GamesActivityResultCodes;
import com.google.android.gms.games.GamesStatusCodes;
import com.google.android.gms.games.multiplayer.Invitation;
import com.google.android.gms.games.multiplayer.Multiplayer;
import com.google.android.gms.games.multiplayer.OnInvitationReceivedListener;
import com.google.android.gms.games.multiplayer.Participant;
import com.google.android.gms.games.multiplayer.realtime.RealTimeMessage;
import com.google.android.gms.games.multiplayer.realtime.RealTimeMessageReceivedListener;
import com.google.android.gms.games.multiplayer.realtime.Room;
import com.google.android.gms.games.multiplayer.realtime.RoomConfig;
import com.google.android.gms.games.multiplayer.realtime.RoomStatusUpdateListener;
import com.google.android.gms.games.multiplayer.realtime.RoomUpdateListener;

import com.digitaldash.racinggarage.R;


import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Handler;
import android.provider.MediaStore;
import android.annotation.SuppressLint;
import android.app.Activity;
import android.app.AlertDialog;

import android.widget.Button;
import android.view.View;
import android.view.MotionEvent;
import android.view.View.OnTouchListener;

import java.io.BufferedReader;
import java.io.ByteArrayOutputStream;
import java.io.FileNotFoundException;
import java.io.IOException;
import java.io.InputStream;
import java.io.InputStreamReader;
import java.net.HttpURLConnection;
import java.net.URL;
import java.text.SimpleDateFormat;
import java.util.ArrayList;
import java.util.Calendar;
import java.util.List;
import java.util.Timer;
import java.util.TimerTask;

import org.json.JSONArray;
import org.json.JSONObject;

import com.digitaldash.racinggarage.util.IabBroadcastReceiver;
import com.digitaldash.racinggarage.util.IabBroadcastReceiver.IabBroadcastListener;
import com.digitaldash.racinggarage.util.IabHelper;
import com.digitaldash.racinggarage.util.IabHelper.IabAsyncInProgressException;
import com.digitaldash.racinggarage.util.IabResult;
import com.digitaldash.racinggarage.util.Inventory;
import com.digitaldash.racinggarage.util.Purchase;

import msA.Engine.game;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.IntentFilter;
import android.content.IntentSender.SendIntentException;
import android.content.pm.ActivityInfo;
import android.graphics.Bitmap;
import android.graphics.BitmapFactory;
import android.graphics.drawable.BitmapDrawable;
import android.graphics.drawable.Drawable;
import android.hardware.Sensor;
import android.hardware.SensorEvent;
import android.hardware.SensorEventListener;
import android.hardware.SensorManager;
import android.text.Editable;
import android.text.InputFilter;
import android.text.TextWatcher;
import android.util.DisplayMetrics;
import android.util.Log;
import android.view.KeyCharacterMap;
import android.view.KeyEvent;
import android.view.ViewConfiguration;
import android.view.ViewGroup;
import android.view.Window;
import android.view.WindowManager;
import android.widget.EditText;
import android.widget.ImageView;
import android.widget.RelativeLayout;
import android.widget.Toast;

import com.chartboost.sdk.CBLocation;
import com.chartboost.sdk.Chartboost;
import com.chartboost.sdk.ChartboostDelegate;
import com.chartboost.sdk.InPlay.CBInPlay;
import com.chartboost.sdk.Libraries.CBLogging.Level;
import com.chartboost.sdk.Model.CBError.CBClickError;
import com.chartboost.sdk.Model.CBError.CBImpressionError;


import com.google.android.gms.*;

public class RacingGarageActivity extends Activity 
implements SensorEventListener,
GoogleApiClient.ConnectionCallbacks,
GoogleApiClient.OnConnectionFailedListener,
RoomUpdateListener,
RoomStatusUpdateListener,
RealTimeMessageReceivedListener,
OnInvitationReceivedListener,
IabBroadcastListener
{
	
    
    private Handler mHandler = new Handler();
	
	public view mView;
	
	public boolean mExited;
	
	public boolean mAddInited;	
	
	public boolean mInitialized;
	
	public boolean mPaused;
	
	public int mOrientation;
	
	SensorManager mSensorManager;
	
	Sensor mAccelerometer;
	
	public boolean mSensorRegistered;
		
	public AdView mAdView;
	
	public InterstitialAd mInterstitialAd;
	
	public RelativeLayout mLayout;
	
	public boolean mChartboostInited;
	
	public boolean mFirstStart = true;

	boolean mHasPermanentMenuKey = true;
	boolean mHasBackKey = true;
	
	public long mLastCheckTime;
	
	String mRoomId;
	String mMyParticipantId;
	ArrayList<Participant> mParticipants;
	
	private static int REQUEST_CODE_RESOLVE_ERR = 9002;
	// request code for the "select players" UI// can be any number as long as it's unique
	final static int RC_SELECT_PLAYERS = 10000;
	
	String mIncomingInvitationId;
	// arbitrary request code for the waiting room UI.// This can be any integer that's unique in your Activity.
	final static int RC_WAITING_ROOM = 10002;
	
	// request code (can be any number, as long as it's unique)
	final static int RC_INVITATION_INBOX = 10001;
	
	// (arbitrary) request code for the purchase flow
    static final int RC_REQUEST_AI_APP = 10003;
	
	int mWaitingPlayerImageCount;
	
	public Timer mBackGroundTimer;
	
	boolean mSendMarketReadySignal;
	
	//The helper object
	IabHelper mHelper;

	// Provides purchase notification while this app is running
	IabBroadcastReceiver mBroadcastReceiver;
	
    /** Called when the activity is first created. 
     * @param RelativeLayout(this) */
    @Override
    public void onCreate(Bundle savedInstanceState) {
    
    
    	initValues();
    	
    	super.onCreate(savedInstanceState);
    	
    	initWindow();
    	
    	initChartboost();
    	
        initEditText();
  
        initAdMob();
           
        initInAppPurchase();
        
        initGooglePlayLibs();
        
        initAccelerometer();
     
	}
    
   
    
    private Runnable decor_view_settings = new Runnable()
    {
        @SuppressLint("NewApi")
		public void run() 
        {
        	if (getWindow().getDecorView() != null && !mHasPermanentMenuKey && !mHasBackKey)
        	{
        		try
        		{
	            getWindow().getDecorView().setSystemUiVisibility(
	                    View.SYSTEM_UI_FLAG_LAYOUT_STABLE
	                    | View.SYSTEM_UI_FLAG_LAYOUT_HIDE_NAVIGATION
	                    | View.SYSTEM_UI_FLAG_LAYOUT_FULLSCREEN
	                    | View.SYSTEM_UI_FLAG_HIDE_NAVIGATION
	                    | View.SYSTEM_UI_FLAG_FULLSCREEN
	                    | View.SYSTEM_UI_FLAG_IMMERSIVE_STICKY);
        		}
        		catch (Throwable t)
        		{
        			Log.e( "msA", "Error code for decorview :" + t.toString() );
        		}
        	}
        }
    };
    
    @Override 
    public boolean onKeyDown(int keyCode, KeyEvent event) 
    {
      
        if(keyCode == KeyEvent.KEYCODE_VOLUME_DOWN || keyCode == KeyEvent.KEYCODE_VOLUME_UP)
        {
            mHandler.postDelayed(decor_view_settings, 500);
        }

        return super.onKeyDown(keyCode, event);
    }
    
    @Override
    public void onWindowFocusChanged(boolean hasFocus) 
    {
        super.onWindowFocusChanged(hasFocus);

        if(hasFocus) 
        {
            mHandler.post(decor_view_settings);
        }
    }
    
   public void sendHighScores()
   {
	   // total distance drived
		double longestdrive = msA.Engine.game.getFloatData(14);
		if (longestdrive > 0.1)
		{
			long senddata = (long)(longestdrive * 10.0f);						
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIpLTpvP4EEAIQBA", senddata);
		}
		// longest drift
		double bestdrift = msA.Engine.game.getFloatData(13);
		if (bestdrift > 5.0)
		{
			long senddata = (long)(bestdrift*10.0f);
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIpLTpvP4EEAIQAg", senddata);
		}
		// best lap time
		double bestlap = msA.Engine.game.getFloatData(15);
		if (bestlap < 300.0)
		{
			long senddata = (long)(bestlap*10.0f);
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIpLTpvP4EEAIQAw", senddata);
		}
		
		// perfect cars
		int count = msA.Engine.game.getIntData(11);
		if (count > 0)
		{
			long senddata = (long)count;
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIpLTpvP4EEAIQBQ", senddata);
		}
		// online medals
		int medals = msA.Engine.game.getIntData(12);
		if (medals > 0)
		{
			long senddata = (long)medals;
			Games.Leaderboards.submitScore(mView.mGoogleApiClient, "CgkIpLTpvP4EEAIQBg", senddata);
		}
	   
   }
   
   @Override
   public void onSaveInstanceState(Bundle outState) {
	   //outState.putString("WORKAROUND_FOR_BUG_19917_KEY", "WORKAROUND_FOR_BUG_19917_VALUE");
	   //super.onSaveInstanceState(outState);
   }

    @Override    protected void onPause() {  
    
    	mPaused = true;
    	
    	mLastCheckTime = java.lang.System.currentTimeMillis();
    	
    	//if (!mExited)
    		msA.Engine.game.pauseEngine();
    	
    	super.onPause();
    	
    	if (mChartboostInited)
    		Chartboost.onPause(this);
    	
  

    	Log.i("Application", "Game Paused");
    	
    	if (mSensorRegistered)
    	{
    		mSensorManager.unregisterListener(this);
    		mSensorRegistered = false;
    	}
		  
    }     
    
     
    
    @Override    protected void onResume()
    {  
    
    	
    	super.onResume();      
    	
    	long deltaTime =  (java.lang.System.currentTimeMillis() - mLastCheckTime)  / 1000 ;
    	
    	msA.Engine.game.sendIntData(54, (int)deltaTime);
    	
    	if (mChartboostInited)
    		Chartboost.onResume(this);
    	
    	
    	mPaused = false;    	
    	
    	Calendar c = Calendar.getInstance();
    	SimpleDateFormat df = new SimpleDateFormat("dd-MMM-yyyy");
    	String formattedDate = df.format(c.getTime());
    	
    	msA.Engine.game.sendStringData(17, formattedDate);
    	
    	msA.Engine.game.resumeEngine();
    	
    	if (!mSensorRegistered)
    	{
    		mSensorManager.registerListener(this, mAccelerometer, SensorManager.SENSOR_DELAY_GAME);
    		mSensorRegistered = true;
    	}
		
    }     
    
 
   
	public void exitFromGame()
    {
    	mExited = true;
		
    	
    	 
		super.onBackPressed();
    }
    
    
    @Override 
    public void onBackPressed() { 
    	
    	boolean charthandle = false;
    	
    	if (mChartboostInited)
    		if (Chartboost.onBackPressed())
    			charthandle = true;
      
    	if(!charthandle) 
    	{
	        // Do Here what ever you want do on back press;
	    	int canNavigate = msA.Engine.game.getIntData(10);
	    	if (canNavigate == 1)
	    	{
	    		mView.mBackPressed = true;    		
	    	}
	    	else
	    	{
	    		// make exit request
	    		msA.Engine.game.sendIntData(7, 1);
	    	
	    		
	    	}
    	}
    	
    }
    
    @Override
    public void onAccuracyChanged(Sensor sensor, int accuracy) {
    // can be safely ignored for this demo
    }
    
    @Override
    public void onSensorChanged(SensorEvent event) {
    	
    	mOrientation = getWindowManager().getDefaultDisplay().getRotation();
    	
    	if (mOrientation == 0)
    	{
    		mView.mSensorX = event.values[1];
        	mView.mSensorY = -event.values[0];
    	}
    	else if(mOrientation == 1)
    	{
    		mView.mSensorX = event.values[0];
        	mView.mSensorY = event.values[1];
    	}
    	else if(mOrientation == 2)
    	{
    		mView.mSensorX = -event.values[1];
        	mView.mSensorY = event.values[0];
    	}
    	else if(mOrientation == 3)
    	{
    		mView.mSensorX = -event.values[0];
        	mView.mSensorY = -event.values[1];
    	}
    	else // unknown orientation 
        {
        	mView.mSensorX = event.values[0];
           	mView.mSensorY = event.values[1];
        }
    	
    	mView.mSensorZ = event.values[2];
    	
    	// normalize
    	mView.mSensorX /= 9.81f;
    	mView.mSensorY /= 9.81f;
    	mView.mSensorZ /= 9.81f;
    	
    	//Log.e("SENSOR", "y: " + mView.mSensorY);
    	
    }

	

	@Override
	protected void onDestroy() 
	{		
		super.onDestroy();
		if (mChartboostInited)
			Chartboost.onDestroy(this);
		
		if (mAdView != null)
			mAdView.destroy();
		
 
		 // very important:
        if (mBroadcastReceiver != null) {
            unregisterReceiver(mBroadcastReceiver);
        }

        // very important:       
        if (mHelper != null) {
            mHelper.disposeWhenFinished();
            mHelper = null;
        }
        
        android.os.Process.killProcess(android.os.Process.myPid()); 
	}
	
	 @Override    protected void onStart()
	 {  
		 super.onStart();	
		  
		 if (mFirstStart)
		 {
			 Log.e("msA", "first start google plat sign in");
			 mView.mSignInProgress = true;
			 mView.mGoogleApiClient.connect();
		 }
		 
		if (mChartboostInited)
		{
			Chartboost.onStart(this);
			Chartboost.cacheRewardedVideo(CBLocation.LOCATION_GAME_SCREEN);
			Chartboost.cacheMoreApps(CBLocation.LOCATION_GAME_SCREEN);
			Chartboost.cacheInterstitial(CBLocation.LOCATION_GAME_SCREEN);
			Log.e("msA", "mChartboost Requests done");
		}
		mFirstStart = false;
	 }
	
	 
	@Override
	protected void onStop() 
	{		
		super.onStop();
		
		//mView.mGoogleApiClient.disconnect();
		 
		if (mChartboostInited)
		{
			Chartboost.onStop(this);
		}
	}
	

	
	@Override
	public void onConnectionFailed(ConnectionResult arg0) {
		   if (arg0.hasResolution()) 
		   { 
		        try 
		        { 
		        	arg0.startResolutionForResult(this, REQUEST_CODE_RESOLVE_ERR);
		        } 
		        catch (SendIntentException e) 
		        {
		        	mView.mSignInProgress = true;
		        	mView.mGoogleApiClient.connect();
		        }
		    }
		   else
		   {
			   // Put code here to display the sign-in button
			   mView.mSignInProgress = false;
				
			   // show sign-in button, hide the sign-out button
			   if (mView.mSurfaceCreated)
				   msA.Engine.game.sendIntData(20, 0);
				
				if (mView.mSignInClicked)
    			{
	    			AlertDialog.Builder dlgAlert  = new AlertDialog.Builder(this);
	    			//dlgAlert.setMessage("Could not sign in G+. Error Code : " + arg0.getErrorCode());
	    			dlgAlert.setMessage("Could not sign in G+.");
	    			dlgAlert.setTitle("Racing Garage");	    			
	    			dlgAlert.setPositiveButton("Ok",
	    				    new DialogInterface.OnClickListener() {
	    				        public void onClick(DialogInterface dialog, int which) {
	    				          //dismiss the dialog  
	    				        }
	    				    });
	    			dlgAlert.setCancelable(true);
	    			dlgAlert.create().show();
    			}
		   }
		    // Save the result and resolve the connection failure upon a user click.

		    
		
		    
	}
 
	@Override
	public void onConnected(Bundle arg0) {
		
		// The player is signed in. Hide the sign-in button and allow the
	    // player to proceed.
		mView.mSignInProgress = false;
		
		// show sign-out button, hide the sign-in button
		if (mView.mSurfaceCreated)
		{
			msA.Engine.game.sendIntData(20, 1);
		}
		else 
			mView.mFirstSignMessage = true;
		
		if (mView.mGoogleApiClient != null && mView.mGoogleApiClient.isConnected())
		{ 
			//update high Scores			
			sendHighScores();
			
		}
			
		 Games.Invitations.registerInvitationListener(mView.mGoogleApiClient, this);
			 
	}
	

	@Override
	public void onConnectionSuspended(int arg0) {
		// Attempt to reconnect
		mView.mSignInProgress = true;
		mView.mGoogleApiClient.connect();
		
	}
	 
	  
	  @Override    protected void onRestart()
	    {  
		  super.onRestart();
	    }
	  
	    @Override
	    protected void onActivityResult(int requestCode, int resultCode, Intent data) {
	       
	    	
	    	if (requestCode == REQUEST_CODE_RESOLVE_ERR)
	    	{ 
	    		if (resultCode == RESULT_OK)
	    		{	    		
	    			mView.mSignInProgress = true;
	    			mView.mGoogleApiClient.connect();
	    		}
	    		else 
	    		{
	    			if (mView.mSignInClicked)
	    			{
		    			AlertDialog.Builder dlgAlert  = new AlertDialog.Builder(this);
		    			//dlgAlert.setMessage("Could not sign in G+. Error Code : " + resultCode);
		    			dlgAlert.setMessage("Could not sign in G+.");
		    			dlgAlert.setTitle("Racing Garage");	    			
		    			dlgAlert.setPositiveButton("Ok",
		    				    new DialogInterface.OnClickListener() {
		    				        public void onClick(DialogInterface dialog, int which) {
		    				          //dismiss the dialog  
		    				        }
		    				    });
		    			dlgAlert.setCancelable(true);
		    			dlgAlert.create().show();
	    			}
	    			
	    			mView.mSignInProgress = false;
	    			// show sign-in button, hide the sign-out button
	    			if (mView.mSurfaceCreated)
	    				msA.Engine.game.sendIntData(20, 0);
	    		}
	    	}
	    	else if (requestCode == RC_SELECT_PLAYERS) 
	    	{        
	    		if (resultCode != Activity.RESULT_OK) 
	    		{            
	    			// user canceled   
	    			msA.Engine.game.sendIntData(62, 1);
	    			return;        
	    		}        
	    		// get the invitee list        
	    		Bundle extras = data.getExtras();        
	    		final ArrayList<String> invitees = data.getStringArrayListExtra(Games.EXTRA_PLAYER_IDS);        
	    		// get auto-match criteria        
	    		Bundle autoMatchCriteria = null;  
	    		int minPlayers = msA.Engine.game.getIntData(63);
	    		
	    		int minAutoMatchPlayers = minPlayers - 1;        
	    		int maxAutoMatchPlayers = minPlayers - 1;        
	    		if (minAutoMatchPlayers > 0) 
	    		{            
	    			autoMatchCriteria = RoomConfig.createAutoMatchCriteria(minAutoMatchPlayers, maxAutoMatchPlayers, 0);        
	    		} 
	    		else 
	    		{            
	    			autoMatchCriteria = null;        
	    		}        
	    		// create the room and specify a variant if appropriate        
	    		RoomConfig.Builder roomConfigBuilder = makeBasicRoomConfigBuilder();        
	    		roomConfigBuilder.addPlayersToInvite(invitees);        
	    		if (autoMatchCriteria != null) 
	    		{            
	    			roomConfigBuilder.setAutoMatchCriteria(autoMatchCriteria);       
	    		}        
	    		RoomConfig roomConfig = roomConfigBuilder.build();        
	    		Games.RealTimeMultiplayer.create(mView.mGoogleApiClient, roomConfig);       
	    		// prevent screen from sleeping during handshake       
	    		getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);    
	    	}
	    	else if (requestCode == RC_WAITING_ROOM) 
	    	{
	            if (resultCode == Activity.RESULT_OK) 
	            {
	            	

	            }
	            else if (resultCode == Activity.RESULT_CANCELED)
	            {
	                // Waiting room was dismissed with the back button. The meaning of this
	                // action is up to the game. You may choose to leave the room and cancel the
	                // match, or do something else like minimize the waiting room and
	                // continue to connect in the background.

	                // in this example, we take the simple approach and just leave the room:
	            	msA.Engine.game.sendIntData(62, 1);
	                leaveRoom();
	            }
	            else if (resultCode == GamesActivityResultCodes.RESULT_LEFT_ROOM) {
	                // player wants to leave the room.
	            	msA.Engine.game.sendIntData(62, 1);
	            	leaveRoom();
	            }
	        }
	    	else if (requestCode == RC_INVITATION_INBOX) 
	    	{
	            if (resultCode != Activity.RESULT_OK) {
	                // canceled
	            	msA.Engine.game.sendIntData(62, 1);
	                return;
	            }

	            // get the selected invitation
	            Bundle extras = data.getExtras();
	            Invitation invitation =
	                extras.getParcelable(Multiplayer.EXTRA_INVITATION);

	            // accept it!
	            RoomConfig roomConfig = makeBasicRoomConfigBuilder()
	                    .setInvitationIdToAccept(invitation.getInvitationId())
	                    .build();
	            Games.RealTimeMultiplayer.join(mView.mGoogleApiClient, roomConfig);

	            // prevent screen from sleeping during handshake
	            getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);

	            // go to game screen
	        }
	    	else if  (!mHelper.handleActivityResult(requestCode, resultCode, data)) 
	            super.onActivityResult(requestCode, resultCode, data);
	        
 	    }
	    
	    
		public void initValues()
		{
			
	    	mInitialized = false;
	    	
	    	mChartboostInited = false;
	    	
	    	mExited = false;
	    	
	    	mSensorRegistered = false;    	
	    	
	    	mAddInited = false;
	    	
	    	mSendMarketReadySignal = false;
		}

		@SuppressLint("NewApi")
		public void initWindow()
		{
			
			mOrientation = getWindowManager().getDefaultDisplay().getRotation();
	    	
	    	Log.e( "msA", "Orientation" + Integer.toString(mOrientation) );
	    	
	    	//setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE); 
	    	setRequestedOrientation(ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE);
	    	
	    	//Remove title bar 
	    	this.requestWindowFeature(Window.FEATURE_NO_TITLE); 
	    	
	    	//Remove notification bar 
	    	this.getWindow().setFlags(WindowManager.LayoutParams.FLAG_FULLSCREEN, WindowManager.LayoutParams.FLAG_FULLSCREEN); 
	    	

	    	if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.ICE_CREAM_SANDWICH)
	    	{
	    		mHasPermanentMenuKey = ViewConfiguration.get(this).hasPermanentMenuKey();
	    		mHasBackKey = KeyCharacterMap.deviceHasKey(KeyEvent.KEYCODE_BACK);
	    	}    
	    	else 
	    	{
	    		mHasPermanentMenuKey = true;
	    	}
	    	
	    	
	    	mHandler.post(decor_view_settings);
	    	 
	        mView = new view(this);
	        
	        setContentView(mView);
		}
		

		
		public void initChartboost()
		{

			
		    mChartboostInited = true;
			Chartboost.startWithAppId(this, "<CHARTBOOST_APP_ID>", "<CHARTBOOST_APP_SIGNATURE>");
			Chartboost.setDelegate(delegate);
			Chartboost.onCreate(this);
			Log.e("msA", "mChartboostInited");
			msA.Engine.game.sendIntData(31, 1);
			
		}
	
		
		@SuppressWarnings("deprecation")
		public void initAccelerometer()
		{ 
			mSensorManager = (SensorManager) getSystemService(Context.SENSOR_SERVICE);
			mAccelerometer = mSensorManager.getDefaultSensor(Sensor.TYPE_ACCELEROMETER);
			mSensorManager.registerListener(this, mAccelerometer, SensorManager.SENSOR_DELAY_GAME);
			mSensorRegistered = true;	 
		}
		
		public void initGooglePlayLibs()
		{
	        // Create the Google Api Client with access to the Play Games services
	        mView.mGoogleApiClient = new GoogleApiClient.Builder(this)
	                .addConnectionCallbacks(this)
	                .addOnConnectionFailedListener(this)
	                .addApi(Games.API).addScope(Games.SCOPE_GAMES)
	                // add other APIs and scopes here as needed
	                .setViewForPopups(findViewById(android.R.id.content))
	                .build();
					
	        /*mGoogleApiClient = new GoogleApiClient.Builder(getApplicationContext())
	        .addConnectionCallbacks(this)
	        .addOnConnectionFailedListener(this)
	        .addApi(Plus.API).addScope(Plus.SCOPE_PLUS_LOGIN)
	        .addApi(Games.API).addScope(Games.SCOPE_GAMES)
	        .addApi(Drive.API).addScope(Drive.SCOPE_APPFOLDER)
	        .setViewForPopups(findViewById(android.R.id.content))
	        .build();*/
		}
		
		
		
		public void sendStatusData()
		{
			// yukleme bitti oyun baslasin
			byte[] message =  msA.Engine.game.getNetwotkData(3);
			
			Games.RealTimeMultiplayer.sendUnreliableMessageToOthers(mView.mGoogleApiClient, message,mRoomId);
			
		} 
		
		public void sendReadySignal()
		{
			// yukleme bitti oyun baslasin
			byte[] message =  msA.Engine.game.getNetwotkData(2);
			for (Participant p : mParticipants)
			{
				
			    if (!p.getParticipantId().equals(mMyParticipantId)) 
			    {
			        Games.RealTimeMultiplayer.sendReliableMessage(mView.mGoogleApiClient, null, message,
			                mRoomId, p.getParticipantId());
			    }
			}
		}  
		
		public void leaveRoom()
		{
			if (!mView.mRoomClosed)
			{
				mView.mRoomClosed = true;
			
				Games.RealTimeMultiplayer.leave(mView.mGoogleApiClient, this, mRoomId);        
				getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);    
			}
		}
		
		public void startQuickGame()
		{    
			// auto-match criteria to invite one random automatch opponent.   
			// You can also specify more opponents (up to 3). 
			int minPlayers = msA.Engine.game.getIntData(63);
			Bundle am = RoomConfig.createAutoMatchCriteria(minPlayers - 1, minPlayers - 1, 0); // except us    
			// build the room config:   
			RoomConfig.Builder roomConfigBuilder = makeBasicRoomConfigBuilder();    
			roomConfigBuilder.setAutoMatchCriteria(am);   
			
			RoomConfig roomConfig = roomConfigBuilder.build();    
			// create room:   
			Games.RealTimeMultiplayer.create(mView.mGoogleApiClient, roomConfig);   
			// prevent screen from sleeping during handshake   
			getWindow().addFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);    
			// go to game screen
			
		} 
		
		public void invite()
		{    
			int minPlayers = msA.Engine.game.getIntData(63);
			
			Intent intent = Games.RealTimeMultiplayer.getSelectOpponentsIntent(mView.mGoogleApiClient, minPlayers - 1, minPlayers - 1);
			startActivityForResult(intent, RC_SELECT_PLAYERS);
			
		} 
		
		// create a RoomConfigBuilder that's appropriate for your implementation
		private RoomConfig.Builder makeBasicRoomConfigBuilder() 
		{    
			return RoomConfig.builder(this)        
					.setMessageReceivedListener(this)        
					.setRoomStatusUpdateListener(this);
		}
		
		
		@Override
		public void onRoomCreated(int statusCode, Room room) 
		{    
			if (statusCode != GamesStatusCodes.STATUS_OK) 
			{        
				// let screen go to sleep        
				getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);        
				// show error message, return to main screen.
				
				msA.Engine.game.sendIntData(62, 1);
				
				return;
			}
			
			int mode = msA.Engine.game.getIntData(68);
			
			if (mView.mRoomClosed)
			{
				mMyParticipantId = room.getParticipantId(Games.Players.getCurrentPlayer(mView.mGoogleApiClient).getPlayerId());
				
				mRoomId = room.getRoomId();
				
				mView.mRoomClosed = false;
				
				msA.Engine.game.sendStringData(61, mMyParticipantId);
			}
			
			if (mode == 1)
			{
				int minPlayers = msA.Engine.game.getIntData(63);
				 // get waiting room intent
			    Intent i = Games.RealTimeMultiplayer.getWaitingRoomIntent(mView.mGoogleApiClient, room, minPlayers);
			    startActivityForResult(i, RC_WAITING_ROOM);
			}
		}
		 
		
		@Override
		public void onJoinedRoom(int statusCode, Room room) 
		{    
			if (statusCode != GamesStatusCodes.STATUS_OK) 
			{        
				// let screen go to sleep       
				getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);       
				// show error message, return to main screen.    
				msA.Engine.game.sendIntData(62, 1);
				
				return; 
			}
			
			int mode = msA.Engine.game.getIntData(68);
			
			if (mode == 1)
			{
				int minPlayers = msA.Engine.game.getIntData(63);
				 // get waiting room intent
			    Intent i = Games.RealTimeMultiplayer.getWaitingRoomIntent(mView.mGoogleApiClient, room, minPlayers);
			    startActivityForResult(i, RC_WAITING_ROOM);
			}
		} 
		@Override
		public void onRoomConnected(int statusCode, Room room) 
		{    
			if (statusCode != GamesStatusCodes.STATUS_OK) 
			{        
				// let screen go to sleep        
				getWindow().clearFlags(WindowManager.LayoutParams.FLAG_KEEP_SCREEN_ON);        
				// show error message, return to main screen.  
				msA.Engine.game.sendIntData(62, 1);
				
				return;
			}
		}
	
		
		// returns whether there are enough players to start the game
		boolean shouldStartGame(Room room) 
		{    
			int connectedPlayers = 0;    
			for (Participant p : room.getParticipants()) 
			{        
				if (p.isConnectedToRoom()) ++connectedPlayers;   
			}
			
			int minPlayers = msA.Engine.game.getIntData(63);
			return connectedPlayers >= minPlayers;
		}
		// Returns whether the room is in a state where the game should be canceled.
		boolean shouldCancelGame(Room room)
		{   
			return false;
		}
		@Override
		public void onPeersConnected(Room room, List<String> peers) 
		{    
			if (shouldStartGame(room)) 
			{      
				mParticipants = room.getParticipants();
				
				for (Participant p : room.getParticipants()) 
			    {
			    	if (p.getIconImageUri() != null)
			    	{
			    		ImageManager mgr = ImageManager.create(this);			    		    
			    		mgr.loadImage(new ImageManager.OnImageLoadedListener() {
			            public void onImageLoaded(Uri arg0, Drawable drawable, boolean arg2) 
			            {   
			               if (arg2)
			               {
				             try 
				             {
				                  Bitmap bitmap = ((BitmapDrawable) drawable).getBitmap();
				                  if (bitmap != null)
				    			  {
				    				ByteArrayOutputStream bytes = new ByteArrayOutputStream();
				    				bitmap.compress(Bitmap.CompressFormat.JPEG, 40, bytes);
				    				for (Participant pin : mParticipants) 
				    			    {
				    					if (pin.getIconImageUri().toString().equals(arg0.toString()))
				    					{
				    						msA.Engine.game.sendAvatarTexture(bytes.toByteArray(), bytes.size(), pin.getParticipantId(), pin.getDisplayName());
				    						break;
				    					}
				    			    }
				    				bitmap.recycle();
				    			  }
				                  
				               
				             } 
				             catch (Exception e) 
				             {
				                 Log.e("msA", e.toString());
				             }
			               }
			               else
			               {
			            	   try 
					           {
				            	   for (Participant pin : mParticipants) 
				    			   {
				    					if (pin.getIconImageUri().toString().equals(arg0.toString()))
				    					{
				    						msA.Engine.game.sendAvatarTexture(null, 0, pin.getParticipantId(), pin.getDisplayName());
				    						break;
				    					}
				    			   }
				               } 
					           catch (Exception e) 
					           {
					               Log.e("msA", e.toString());
					           }
			               }
			            }
			         }, p.getIconImageUri());
			    
			    	}
			    }
				
				
				// start game!  
				// yukleme basladi
				byte[] message = msA.Engine.game.getNetwotkData(1);
				for (Participant p : room.getParticipants()) 
				{
				    if (!p.getParticipantId().equals(mMyParticipantId)) 
				    {
				        Games.RealTimeMultiplayer.sendReliableMessage(mView.mGoogleApiClient, null, message,
				                mRoomId, p.getParticipantId());
				    }
				}
				 
				mView.mSendLoadingFinishData = true;
				
				
			} 
		}
		@Override
		public void onPeersDisconnected(Room room, List<String> peers) 
		{    
			if (shouldCancelGame(room)) 
			{        
				leaveRoom();  
			}
		} 
		@Override
		public void onPeerLeft(Room room, List<String> peers) 
		{    
			// peer left -- see if game should be canceled    
			if (shouldCancelGame(room)) 
			{        
				leaveRoom();    
			} 
		}
		@Override
		public void onPeerDeclined(Room room, List<String> peers) 
		{    
			// peer declined invitation -- see if game should be canceled    
			//if (shouldCancelGame(room)) 
			{   
				msA.Engine.game.sendIntData(62, 1);
				leaveRoom(); 
			}
		}
	 
		@Override
		public void onRealTimeMessageReceived(RealTimeMessage rtm) {
			 // get real-time message
		    byte[] b = rtm.getMessageData();
		    msA.Engine.game.sendNetwotkData(b, b.length,rtm.getSenderParticipantId());
		    
			
		}

		@Override
		public void onConnectedToRoom(Room arg0) {
			// TODO Auto-generated method stub
			if (mView.mRoomClosed)
			{
				mMyParticipantId = arg0.getParticipantId(Games.Players.getCurrentPlayer(mView.mGoogleApiClient).getPlayerId());
			
				mRoomId = arg0.getRoomId();
			
				mView.mRoomClosed = false;
			
				msA.Engine.game.sendStringData(61, mMyParticipantId);
			}
		}

		@Override
		public void onDisconnectedFromRoom(Room arg0) {
			// TODO Auto-generated method stub
			leaveRoom();
			
		}

		@Override
		public void onP2PConnected(String arg0) {
			// TODO Auto-generated method stub
			
		}

		@Override
		public void onP2PDisconnected(String arg0) {
			// TODO Auto-generated method stub
			
		}

		@Override
		public void onPeerInvitedToRoom(Room arg0, List<String> arg1) {
			// TODO Auto-generated method stub
			
		}

		@Override
		public void onPeerJoined(Room arg0, List<String> arg1) {
			// TODO Auto-generated method stub
			
		}

		@Override
		public void onRoomAutoMatching(Room arg0) {
			// TODO Auto-generated method stub
			
		}

		@Override
		public void onRoomConnecting(Room arg0) {
			// TODO Auto-generated method stub
			
		}

		@Override
		public void onLeftRoom(int arg0, String arg1) {
			// TODO Auto-generated method stub
			mView.mRoomClosed = true;
		}
		

		@Override
		public void onInvitationReceived(Invitation arg0) {
			
			msA.Engine.game.sendIntData(70, 1);
		}

		@Override
		public void onInvitationRemoved(String arg0) {
			// TODO Auto-generated method stub
			msA.Engine.game.sendIntData(70, 0);
			
		}
		
		public void handleInvites()
		{
			// launch the intent to show the invitation inbox screen
			msA.Engine.game.sendIntData(69, 1);
			Intent intent = Games.Invitations.getInvitationInboxIntent(mView.mGoogleApiClient);
			startActivityForResult(intent, RC_INVITATION_INBOX);
		}

	    void complain(String message) {
	        Log.e("msA", "**** racin garage in app Error: " + message);
	        //alert("Error: " + message);
	    }

	    void alert(String message) {
	        AlertDialog.Builder bld = new AlertDialog.Builder(this);
	        bld.setMessage(message);
	        bld.setNeutralButton("OK", null);
	        Log.d("msA", "Showing alert dialog: " + message);
	        bld.create().show();
	    }
	    
		public void initInAppPurchase()
		{
			String base64EncodedPublicKey = "<PLAY_LICENSE_KEY>";
			
			// Create the helper, passing it our context and the public key to verify signatures with
	        Log.d("msA", "Creating IAB helper.");
	        mHelper = new IabHelper(this, base64EncodedPublicKey);

	        // enable debug logging (for a production application, you should set this to false).
	        mHelper.enableDebugLogging(true);
	        
	        // Start setup. This is asynchronous and the specified listener
	        // will be called once setup completes.
	        Log.d("msA", "Starting setup.");
	        mHelper.startSetup(new IabHelper.OnIabSetupFinishedListener() {
	            public void onIabSetupFinished(IabResult result) {
	                Log.d("msA", "Setup finished.");

	                if (!result.isSuccess()) {
	                    // Oh noes, there was a problem.
	                    complain("Problem setting up in-app billing: " + result);
	                    return;
	                }
 
	                // Have we been disposed of in the meantime? If so, quit.
	                if (mHelper == null) return;

	                // Important: Dynamically register for broadcast messages about updated purchases.
	                // We register the receiver here instead of as a <receiver> in the Manifest
	                // because we always call getPurchases() at startup, so therefore we can ignore
	                // any broadcasts sent while the app isn't running.
	                // Note: registering this listener in an Activity is a bad idea, but is done here
	                // because this is a SAMPLE. Regardless, the receiver must be registered after
	                // IabHelper is setup, but before first call to getPurchases().
	                mBroadcastReceiver = new IabBroadcastReceiver(RacingGarageActivity.this);
	                IntentFilter broadcastFilter = new IntentFilter(IabBroadcastReceiver.ACTION);
	                registerReceiver(mBroadcastReceiver, broadcastFilter);

	                // IAB is fully set up. Now, let's get an inventory of stuff we own.
	                Log.d("msA", "Setup successful. Querying inventory.");
	                try {
	                    mHelper.queryInventoryAsync(mGotInventoryListener);
	                } catch (IabAsyncInProgressException e) {
	                    complain("Error querying inventory. Another async operation in progress.");
	                }
	                catch (NullPointerException e) {
	                	Log.e("NullPointer while refreshing inventory.", e.toString());
	                }
	            }
	        });
	
		}
		
		   // Listener that's called when we finish querying the items and subscriptions we own
	    IabHelper.QueryInventoryFinishedListener mGotInventoryListener = new IabHelper.QueryInventoryFinishedListener() {
	        public void onQueryInventoryFinished(IabResult result, Inventory inventory) {
	            Log.d("msA", "Query inventory finished.");

	            // Have we been disposed of in the meantime? If so, quit.
	            if (mHelper == null) return;

	            // Is it a failure?
	            if (result.isFailure()) {
	                complain("Failed to query inventory: " + result);
	                return;
	            }

	            Log.d("msA", "Query inventory was successful.");

	            /*
	             * Check for items we own. Notice that for each purchase, we check
	             * the developer payload to see if it's correct! See
	             * verifyDeveloperPayload().
	             */

	          
	            // Check for gas delivery -- if we own gas, we should fill up the tank immediately
	            //Purchase gasPurchase = inventory.getPurchase(SKU_GAS);
	          
	            mSendMarketReadySignal = true;
	            //send market ready signal
            	//msA.Engine.game.sendIntData(32, 1);    
	         
	        }
	    };
	    
	    /** Verifies the developer payload of a purchase. */
	    boolean verifyDeveloperPayload(Purchase p) {
	        String payload = p.getDeveloperPayload();

	        if (payload.equals("DD164"))
	        	return true;
	        return false;
	    }
		
	    @Override
	    public void receivedBroadcast() {
	        // Received a broadcast notification that the inventory of items has changed
	        Log.d("msA", "Received broadcast notification. Querying inventory.");
	        try {
	            mHelper.queryInventoryAsync(mGotInventoryListener);
	        } catch (IabAsyncInProgressException e) {
	            complain("Error querying inventory. Another async operation in progress.");
	        }
	    }
		

	    
		public void initAdMob()
		{
	    	
	    	// check pro version
	    	if (msA.Engine.game.getIntData(45) == 0)
	    	{
	    		// smart banner
	    		{
			    	mAdView  = new AdView(this);
			    	
					mAdView.setAdUnitId("ca-app-pub-2521663686789318/8165753586");
					mAdView.setAdSize(AdSize.SMART_BANNER);	
	         		mAdView.setVisibility(View.VISIBLE);  	
					mLayout.addView(mAdView);     		
	    		}
	    		// Interstitial
	    		{
				  	mInterstitialAd = new InterstitialAd(this);
		           	mInterstitialAd.setAdUnitId("ca-app-pub-2521663686789318/9642486788");		            
		           	// Create an ad request.
		           	AdRequest.Builder adRequestBuilder = new AdRequest.Builder();		
		           	// Optionally populate the ad request builder.
		           	//adRequestBuilder.addTestDevice(AdRequest.DEVICE_ID_EMULATOR);	   		           
		           	
		           	// Set an AdListener.
		           	mInterstitialAd.setAdListener(new AdListener() {
			                 @Override
			                 public void onAdLoaded() 
			                 {
			                	 // add 1 ready
			                	 msA.Engine.game.sendIntData(43, 1);
			     		
			                	 Log.e("adds", "new banner ready");
			                 }
				              @Override
				             public void onAdClosed() 
				              {
				                 // Proceed to the next level.
				                 //goToNextLevel();
				             }
				         });
		                
		           	mInterstitialAd.loadAd(adRequestBuilder.build());
	    		}
	    		mLayout.invalidate();	
	    		{
	         		AdRequest.Builder adRequest = new AdRequest.Builder();
	         		mAdView.loadAd(adRequest.build());
	    		}
	    	}
	    	else
	    	{
	    		mAdView = null;
	    		mInterstitialAd = null;
	    	}

		}	
		
		
		public void initEditText()
		{
			 DisplayMetrics metrics = new DisplayMetrics();
			 getWindowManager().getDefaultDisplay().getMetrics(metrics);
		        
		     float mWidth = metrics.widthPixels;
			 float mHeight =  metrics.heightPixels;
				
			 mLayout =  new RelativeLayout(this);
			
			 mView.editTextPlate = new EditText(this);             
			 mView.editTextPlate.setSingleLine();
			 mView.editTextPlate.setText(msA.Engine.game.getStringData(5));
			 mView.editTextPlate.setTextColor(0xFF444444);
	        //editTextPlate.setTextSize(mMainMenu.getTrueFontSize(24));
	        //editTextPlate.setTypeface(mMainMenu.mTypeFace);
	         mView.editTextPlate.setFilters(new InputFilter[] {new InputFilter.LengthFilter(10) });
		        
	         TextWatcher twPlate = new TextWatcher() {
		    	    public void afterTextChanged(Editable s){    	    	
		    	    	mView.mSendPlateData = true;    	    	
		    	    }
		    	    public void  beforeTextChanged(CharSequence s, int start, int count, int after){
		    	      // you can check for enter key here
		    	    }
		    	    public void  onTextChanged (CharSequence s, int start, int before,int count) {
		    	    } 
		    	};
		    	
		     mView.editTextPlate.addTextChangedListener(twPlate); 
		    	
		     RelativeLayout.LayoutParams lpeditTextPlate = new RelativeLayout.LayoutParams((int) (0.32f * mWidth), (int) (0.13 * mHeight));
		     lpeditTextPlate.leftMargin = (int) (0.34f * mWidth);
		     lpeditTextPlate.topMargin = (int) (0.22f * mHeight);
		     mLayout.addView(mView.editTextPlate, lpeditTextPlate);
		     addContentView(mLayout, new ViewGroup.LayoutParams(ViewGroup.LayoutParams.WRAP_CONTENT, ViewGroup.LayoutParams.WRAP_CONTENT));
		    	
		     mView.editTextPlate.setVisibility(View.GONE);
		        
		}
		
		
	
	    
	    private ChartboostDelegate delegate = new ChartboostDelegate() {

			@Override
			public boolean shouldRequestInterstitial(String location) {
				//Log.i(TAG, "SHOULD REQUEST INTERSTITIAL '"+ (location != null ? location : "null"));		
				return true;
			}
		
			@Override
			public boolean shouldDisplayInterstitial(String location) {
				//Log.i(TAG, "SHOULD DISPLAY INTERSTITIAL '"+ (location != null ? location : "null"));
				return true;
			}
		
			@Override
			public void didCacheInterstitial(String location) {
				if (Chartboost.hasInterstitial(CBLocation.LOCATION_GAME_SCREEN))
				{
					msA.Engine.game.sendIntData(44, 1);
				}
			}
		
			@Override
			public void didFailToLoadInterstitial(String location, CBImpressionError error) {
				//Log.i(TAG, "DID FAIL TO LOAD INTERSTITIAL '"+ (location != null ? location : "null")+ " Error: " + error.name());
				//Toast.makeText(getApplicationContext(), "INTERSTITIAL '"+location+"' REQUEST FAILED - " + error.name(), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public void didDismissInterstitial(String location) {
				
			}
		
			@Override
			public void didCloseInterstitial(String location) {
				// user reklami kapadi
				if (mView.mCloseAds)
					exitFromGame();
			}
		
			@Override
			public void didClickInterstitial(String location) {
				// user reklama tikladi
				//if (mView.mCloseAds)
					//exitFromGame();
			}
		
			@Override
			public void didDisplayInterstitial(String location) {
				
			}
		
			@Override
			public boolean shouldRequestMoreApps(String location) {
				//Log.i(TAG, "SHOULD REQUEST MORE APPS: " +  (location != null ? location : "null"));
				return true;
			}
		
			@Override
			public boolean shouldDisplayMoreApps(String location) {
				//Log.i(TAG, "SHOULD DISPLAY MORE APPS: " +  (location != null ? location : "null"));
				return true;
			}
		
			@Override
			public void didFailToLoadMoreApps(String location, CBImpressionError error) {
				//Log.i(TAG, "DID FAIL TO LOAD MOREAPPS " +  (location != null ? location : "null")+ " Error: "+ error.name());
				//Toast.makeText(getApplicationContext(), "MORE APPS REQUEST FAILED - " + error.name(), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public void didCacheMoreApps(String location) {
				Log.e("MORE MORE", "READY READY");
				msA.Engine.game.sendIntData(52, 1);
				//Log.i(TAG, "DID CACHE MORE APPS: " +  (location != null ? location : "null"));
			}
		
			@Override
			public void didDismissMoreApps(String location) {
				//Log.i(TAG, "DID DISMISS MORE APPS " +  (location != null ? location : "null"));
			}
		
			@Override
			public void didCloseMoreApps(String location) {
				//Log.i(TAG, "DID CLOSE MORE APPS: "+  (location != null ? location : "null"));
			}
		
			@Override
			public void didClickMoreApps(String location) {
				//Log.i(TAG, "DID CLICK MORE APPS: "+  (location != null ? location : "null"));
			}
		
			@Override
			public void didDisplayMoreApps(String location) {
				//Log.i(TAG, "DID DISPLAY MORE APPS: " +  (location != null ? location : "null"));
			}
		
			@Override
			public void didFailToRecordClick(String uri, CBClickError error) {
				//Log.i(TAG, "DID FAILED TO RECORD CLICK " + (uri != null ? uri : "null") + ", error: " + error.name());
				//Toast.makeText(getApplicationContext(), "FAILED TO RECORD CLICK " + (uri != null ? uri : "null") + ", error: " + error.name(), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public boolean shouldDisplayRewardedVideo(String location) {
				//Log.i(TAG, String.format("SHOULD DISPLAY REWARDED VIDEO: '%s'",  (location != null ? location : "null")));
				return true;
			}
		
			@Override
			public void didCacheRewardedVideo(String location) 
			{
				Log.e("msA", "videolar haziiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiir");
				if (Chartboost.hasRewardedVideo(CBLocation.LOCATION_GAME_SCREEN))
				{
					msA.Engine.game.sendIntData(50, 1);
				}
				
			}
		
			@Override
			public void didFailToLoadRewardedVideo(String location,
					CBImpressionError error) {
				//Log.i(TAG, String.format("DID FAIL TO LOAD REWARDED VIDEO: '%s', Error:  %s",  (location != null ? location : "null"), error.name()));
				//Toast.makeText(getApplicationContext(), String.format("DID FAIL TO LOAD REWARDED VIDEO '%s' because %s", location, error.name()), Toast.LENGTH_SHORT).show();
			}
		
			@Override
			public void didDismissRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID DISMISS REWARDED VIDEO '%s'",  (location != null ? location : "null")));
			}
		
			@Override
			public void didCloseRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID CLOSE REWARDED VIDEO '%s'",  (location != null ? location : "null")));
			}
		
			@Override
			public void didClickRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID CLICK REWARDED VIDEO '%s'",  (location != null ? location : "null")));
			}
		
			@Override
			public void didCompleteRewardedVideo(String location, int reward) {
				
				msA.Engine.game.sendIntData(41, reward);
			}
			
			@Override
			public void didDisplayRewardedVideo(String location) {
				//Log.i(TAG, String.format("DID DISPLAY REWARDED VIDEO '%s' FOR REWARD", location));
			}
			
			@Override
			public void willDisplayVideo(String location) {
				//Log.i(TAG, String.format("WILL DISPLAY VIDEO '%s", location));
			}
			
		};








}
