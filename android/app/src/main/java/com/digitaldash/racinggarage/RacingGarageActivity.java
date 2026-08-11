package com.digitaldash.racinggarage;


import com.google.android.gms.ads.*;
import com.google.android.gms.ads.interstitial.InterstitialAd;
import com.google.android.gms.ads.interstitial.InterstitialAdLoadCallback;
import com.google.android.gms.games.PlayGames;
import com.google.android.gms.games.PlayGamesSdk;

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

import com.android.billingclient.api.BillingClient;
import com.android.billingclient.api.BillingClient.*;
import com.android.billingclient.api.BillingClientStateListener;
import com.android.billingclient.api.PurchasesUpdatedListener;
import com.android.billingclient.api.BillingResult;
import com.android.billingclient.api.Purchase;
import com.android.billingclient.api.BillingClient.BillingResponseCode;
import com.android.billingclient.api.ProductDetails;
import com.android.billingclient.api.QueryProductDetailsParams;
import com.android.billingclient.api.QueryProductDetailsParams.Product;
import com.android.billingclient.api.QueryProductDetailsResult;
import com.android.billingclient.api.ProductDetailsResponseListener;
import com.android.billingclient.api.PendingPurchasesParams;
import com.android.billingclient.api.ConsumeParams;
import com.android.billingclient.api.ConsumeResponseListener;
import com.android.billingclient.api.AcknowledgePurchaseParams;

import com.digitaldash.racinggarage.util.Security;

import msA.Engine.game;
import android.content.Context;
import android.content.DialogInterface;
import android.content.Intent;
import android.content.IntentFilter;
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



import com.google.android.gms.*;

public class RacingGarageActivity extends Activity
implements SensorEventListener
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

	public boolean mFirstStart = true;

	boolean mHasPermanentMenuKey = true;
	boolean mHasBackKey = true;
	
	public long mLastCheckTime;
	
	// (arbitrary) request code for the purchase flow
    static final int RC_REQUEST_AI_APP = 10003;

	public Timer mBackGroundTimer;
	
	boolean mSendMarketReadySignal;

	public List<ProductDetails> productDetailsArray = new ArrayList<>();

	public BillingClient billingClient;
	
    /** Called when the activity is first created. 
     * @param RelativeLayout(this) */
    @Override
    public void onCreate(Bundle savedInstanceState) {
    
    
    	initValues();
    	
    	super.onCreate(savedInstanceState);
    	
    	initWindow();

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
			PlayGames.getLeaderboardsClient(this).submitScore("CgkIpLTpvP4EEAIQBA", senddata);
		}
		// longest drift
		double bestdrift = msA.Engine.game.getFloatData(13);
		if (bestdrift > 5.0)
		{
			long senddata = (long)(bestdrift*10.0f);
			PlayGames.getLeaderboardsClient(this).submitScore("CgkIpLTpvP4EEAIQAg", senddata);
		}
		// best lap time
		double bestlap = msA.Engine.game.getFloatData(15);
		if (bestlap < 300.0)
		{
			long senddata = (long)(bestlap*10.0f);
			PlayGames.getLeaderboardsClient(this).submitScore("CgkIpLTpvP4EEAIQAw", senddata);
		}

		// perfect cars
		int count = msA.Engine.game.getIntData(11);
		if (count > 0)
		{
			long senddata = (long)count;
			PlayGames.getLeaderboardsClient(this).submitScore("CgkIpLTpvP4EEAIQBQ", senddata);
		}
		// online medals
		int medals = msA.Engine.game.getIntData(12);
		if (medals > 0)
		{
			long senddata = (long)medals;
			PlayGames.getLeaderboardsClient(this).submitScore("CgkIpLTpvP4EEAIQBg", senddata);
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

		if (mAdView != null)
			mAdView.destroy();

		if (billingClient != null) {
			billingClient.endConnection();
		}

        android.os.Process.killProcess(android.os.Process.myPid());
	}
	
	 @Override    protected void onStart()
	 {
		 super.onStart();

		 if (mFirstStart)
		 {
			 Log.e("msA", "first start google play sign in");
			 mView.mSignInProgress = true;
			 signIn();
		 }

		mFirstStart = false;
	 }


	@Override
	protected void onStop()
	{
		super.onStop();
	}

	public void signIn()
	{
		PlayGames.getGamesSignInClient(this).signIn()
			.addOnCompleteListener(new com.google.android.gms.tasks.OnCompleteListener<com.google.android.gms.games.AuthenticationResult>() {
				@Override
				public void onComplete(com.google.android.gms.tasks.Task<com.google.android.gms.games.AuthenticationResult> task) {
					if (task.isSuccessful() && task.getResult().isAuthenticated())
					{
						onSignInSuccess();
					}
					else
					{
						onSignInFailure();
					}
				}
			});
	}

	public void onSignInSuccess()
	{
		mView.mSignInProgress = false;
		mView.mSignedIn = true;

		// show sign-out button, hide the sign-in button
		if (mView.mSurfaceCreated)
		{
			msA.Engine.game.sendIntData(20, 1);
		}
		else
			mView.mFirstSignMessage = true;

		//update high Scores
		sendHighScores();
	}

	public void onSignInFailure()
	{
		mView.mSignInProgress = false;
		mView.mSignedIn = false;

		// show sign-in button, hide the sign-out button
		if (mView.mSurfaceCreated)
			msA.Engine.game.sendIntData(20, 0);

		if (mView.mSignInClicked)
		{
			AlertDialog.Builder dlgAlert  = new AlertDialog.Builder(this);
			dlgAlert.setMessage("Could not sign in to Play Games.");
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

	  @Override    protected void onRestart()
	    {
		  super.onRestart();
	    }

	    @Override
	    protected void onActivityResult(int requestCode, int resultCode, Intent data) {

	    	super.onActivityResult(requestCode, resultCode, data);

 	    }
	    
	    
		public void initValues()
		{
			
	    	mInitialized = false;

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
	        PlayGamesSdk.initialize(this);
		}
		
		
		
		// Real-time multiplayer was removed: Google shut down the Play Games
		// real-time multiplayer service, so there is no API left to port this
		// to. These stay as no-ops so any leftover UI buttons calling into
		// them (native side) don't crash; the buttons themselves should be
		// removed from the game UI separately.
		public void sendStatusData()
		{
		}

		public void sendReadySignal()
		{
		}

		public void leaveRoom()
		{
		}

		public void startQuickGame()
		{
		}

		public void invite()
		{
		}

		public void handleInvites()
		{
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
	    
		private boolean verifyValidSignature(String signedData, String signature) {
			String base64Key = "<PLAY_LICENSE_KEY>";
			return Security.verifyPurchase(base64Key, signedData, signature);
		}

		private void handlePurchase(Purchase purchase) {

			if (purchase.getPurchaseState() == Purchase.PurchaseState.PURCHASED)
			{
				if (!verifyValidSignature(purchase.getOriginalJson(), purchase.getSignature())) {
					return;
				}
				if (!purchase.isAcknowledged())
				{
					ConsumeParams consumeParams = ConsumeParams.newBuilder()
							.setPurchaseToken(purchase.getPurchaseToken())
							.build();

					String productId = purchase.getProducts().get(0);
					final int rewardCode;
					final int rewardAmount;

					if (productId.equals("rg_purchase_50000_gold"))
					{
						rewardCode = 41; rewardAmount = 50000;
					}
					else if (productId.equals("rg_purchase_100000_gold"))
					{
						rewardCode = 41; rewardAmount = 100000;
					}
					else if (productId.equals("rg_purchase_250000_gold"))
					{
						rewardCode = 41; rewardAmount = 250000;
					}
					else if (productId.equals("rg_purchase_750000_gold"))
					{
						rewardCode = 41; rewardAmount = 750000;
					}
					else if (productId.equals("rg_purchase_25_gem"))
					{
						rewardCode = 42; rewardAmount = 50;
					}
					else if (productId.equals("rg_purchase_50_gem"))
					{
						rewardCode = 42; rewardAmount = 100;
					}
					else
					{
						rewardCode = 0; rewardAmount = 0;
					}

					billingClient.consumeAsync(consumeParams, new ConsumeResponseListener() {
						@Override
						public void onConsumeResponse(BillingResult billingResult, String purchaseToken) {
							if (billingResult.getResponseCode() == BillingClient.BillingResponseCode.OK && rewardCode != 0) {
								msA.Engine.game.sendIntData(rewardCode, rewardAmount);
							}
						}
					});
				}
			}
		}

		private PurchasesUpdatedListener purchasesUpdatedListener = new PurchasesUpdatedListener() {
			@Override
			public void onPurchasesUpdated(BillingResult billingResult, List<Purchase> purchases) {
				if (billingResult.getResponseCode() == BillingResponseCode.OK && purchases != null) {
					for (Purchase purchase : purchases) {
						handlePurchase(purchase);
					}
				}
			}
		};

		public void initInAppPurchase()
		{
			billingClient = BillingClient.newBuilder(this)
				.setListener(purchasesUpdatedListener)
				.enablePendingPurchases(PendingPurchasesParams.newBuilder().enableOneTimeProducts().build())
				.build();

			billingClient.startConnection(new BillingClientStateListener() {
				@Override
				public void onBillingSetupFinished(BillingResult billingResult) {
					if (billingResult.getResponseCode() == BillingResponseCode.OK) {

						List<String> productIdList = new ArrayList<>();
						productIdList.add("rg_purchase_50000_gold");
						productIdList.add("rg_purchase_100000_gold");
						productIdList.add("rg_purchase_250000_gold");
						productIdList.add("rg_purchase_750000_gold");
						productIdList.add("rg_purchase_25_gem");
						productIdList.add("rg_purchase_50_gem");

						List<Product> productList = new ArrayList<>();
						for (String productId : productIdList) {
							productList.add(Product.newBuilder()
									.setProductId(productId)
									.setProductType(BillingClient.ProductType.INAPP)
									.build());
						}
						QueryProductDetailsParams params = QueryProductDetailsParams.newBuilder()
								.setProductList(productList)
								.build();
						billingClient.queryProductDetailsAsync(params,
								new ProductDetailsResponseListener() {
									@Override
									public void onProductDetailsResponse(BillingResult billingResult,
																		 QueryProductDetailsResult queryProductDetailsResult) {
										if (billingResult.getResponseCode() == BillingResponseCode.OK)
										{
											productDetailsArray = new ArrayList<ProductDetails>();
											for (ProductDetails details : queryProductDetailsResult.getProductDetailsList())
											{
												productDetailsArray.add(details);
											}
											mSendMarketReadySignal = true;
										}
									}
								});
					} else {
						complain("Problem setting up in-app billing: " + billingResult);
					}
				}

				@Override
				public void onBillingServiceDisconnected() {
				}
			});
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
	    			mInterstitialAd = null;
	    			loadInterstitialAd();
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

	    	msA.Engine.game.sendIntData(31, 1);
		}

		public void loadInterstitialAd()
		{
			InterstitialAd.load(this, "ca-app-pub-2521663686789318/9642486788",
					new AdRequest.Builder().build(),
					new InterstitialAdLoadCallback() {
						@Override
						public void onAdLoaded(InterstitialAd ad) {
							mInterstitialAd = ad;
							mInterstitialAd.setFullScreenContentCallback(new FullScreenContentCallback() {
								@Override
								public void onAdDismissedFullScreenContent() {
									mInterstitialAd = null;
								}
								@Override
								public void onAdFailedToShowFullScreenContent(AdError adError) {
									mInterstitialAd = null;
								}
							});
							// add 1 ready
							msA.Engine.game.sendIntData(43, 1);
							Log.e("adds", "new banner ready");
						}
						@Override
						public void onAdFailedToLoad(LoadAdError loadAdError) {
							mInterstitialAd = null;
						}
					});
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
		
}
