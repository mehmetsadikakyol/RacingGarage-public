//
//  GameViewController.m
//  Racing Garage
//
//  Created by Digital Dash on 2.06.2016.
//  Copyright © 2016 Digital Dash. All rights reserved.
//

#import "GameViewController.h"
#import "msAengineInterface.h"
#import "GADBannerView.h"
#import "GADInterstitial.h"


@interface GameViewController () {
}
@property (strong, nonatomic) EAGLContext *context;
@property (strong, nonatomic) GLKBaseEffect *effect;
@property(nonatomic, strong) GADInterstitial *interstitial;

- (void)setupGL;
- (void)tearDownGL;
- (void)postUpdate;


@property (nonatomic, strong) NSString *leaderboardIdentifier;

// It updates the default leaderboard by reporting the player's score when a game ends.
-(void)reportScore : (NSString*) leaderBoardId : (int64_t) scoreP;

-(void)reportScores;

-(void)showLeaderboard;

-(void)showAchievements;

-(void)updateAchievement : (NSString*) achievementId : (int) index;

-(void)findAutoMatch : (int)numPlayers;

-(void)closeRoom;

-(void)sendReadySignal;

-(void)sendStatusData;

-(void)sendNetworkCarInfo;

-(void)retreivePlayerInfos;

-(void)sendScreenShot;

-(void)sendLink;

- (UIImage *)drawGlToImage;

@property (nonatomic, strong) NSString* mOwnerId;

@end

@implementation GameViewController

@synthesize adBanner = adBanner_;

- (void)viewDidLoad
{
    [super viewDidLoad];
    
    self.context = [[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES2];
    
    if (!self.context) {
        NSLog(@"Failed to create ES context");
    }
    
    GLKView *view = (GLKView *)self.view;
    view.context = self.context;
    view.drawableDepthFormat = GLKViewDrawableDepthFormat24;
    
    
    self.view.multipleTouchEnabled=YES;
    
    // set save path
    NSArray *paths = NSSearchPathForDirectoriesInDomains(NSDocumentDirectory, NSUserDomainMask, YES);
    NSString *savePath = ([paths count] > 0) ? [paths objectAtIndex:0] : nil;
    
    NSBundle *b = [NSBundle mainBundle];
    NSString *dir = [b resourcePath];
    NSArray *parts = [NSArray arrayWithObjects:
                      dir,  (void *)nil];
    NSString *path = [NSString pathWithComponents:parts];
    
    NSString *udid = [NSString stringWithFormat:@"%@%@", @"IOS", [[[UIDevice currentDevice] identifierForVendor] UUIDString]];
    NSLog(@"uuid : %@", udid);
    
    
    // country
    NSLocale *locale = [NSLocale currentLocale];
    NSString *mCountry = [locale objectForKey: NSLocaleCountryCode];
    
    
    [msAengineInterface createApp:path :udid:mCountry:savePath];
    
    /////////////////////////////////////////////////////////////////////////////////////////
    // create components
    
    CGRect screenBound = [[UIScreen mainScreen] bounds];
    CGSize screenSize = screenBound.size;
    int screenWidth = screenSize.height;
    int screenHeight = screenSize.width;
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
    {
        screenHeight  = screenSize.height;
        screenWidth = screenSize.width;
    }
    
    
    textFieldPlate = [[UITextField alloc] initWithFrame:CGRectMake(0.34  * screenWidth, 0.22 * screenHeight, 0.32 * screenWidth, 0.1 * screenHeight)];
    
    textFieldPlate.contentVerticalAlignment = UIControlContentVerticalAlignmentCenter;
    
    textFieldPlate.contentHorizontalAlignment = UIControlContentHorizontalAlignmentRight;
    
    
    textFieldPlate.layer.backgroundColor = [UIColor colorWithRed: 1 green: 1 blue: 1 alpha:0.9].CGColor;
    
    textFieldPlate.text = [msAengineInterface getString:5];
    
    [textFieldPlate addTarget:self action:@selector(onPlateEntered:) forControlEvents:UIControlEventEditingDidEndOnExit];
    
    [textFieldPlate addTarget:self action:@selector(onPlateChanged:) forControlEvents:UIControlEventEditingChanged];
    
    [textFieldPlate addTarget:self action:@selector(onPlateLeaved:) forControlEvents:UIControlEventEditingDidEnd];
    
    [self.view addSubview:textFieldPlate];
    
    textFieldPlate.hidden = YES;
    
    /////////////////////////////////////////////////////////////////////////////////////////
    motionManager = [[CMMotionManager alloc] init];
    motionManager.accelerometerUpdateInterval = 0.033;
    mSensorRegistered = false;
 
    
    for(int i = 0; i < 4; i++)
        mTouches[i] = nil;
    
    /////////////////////////////////////////////////////////////////////////////////////////
    [self setupGL];
    
    if ([self respondsToSelector:@selector(setNeedsStatusBarAppearanceUpdate)]) {
        // iOS 7
        [self performSelector:@selector(setNeedsStatusBarAppearanceUpdate)];
    } else {
        // iOS 6
        [[UIApplication sharedApplication] setStatusBarHidden:YES withAnimation:UIStatusBarAnimationSlide];
    }
    
    mInAppController[0] = [[InAppPurchaseController alloc] init : @"rg_purchase_50000_gold"];
    [mInAppController[0] loadProductsInfo];
    
    mInAppController[1] = [[InAppPurchaseController alloc] init : @"rg_purchase_100000_gold"];
    [mInAppController[1] loadProductsInfo];
    
    mInAppController[2] = [[InAppPurchaseController alloc] init : @"rg_purchase_250000_gold"];
    [mInAppController[2] loadProductsInfo];
    
    mInAppController[3] = [[InAppPurchaseController alloc] init : @"rg_purchase_750000_gold"];
    [mInAppController[3] loadProductsInfo];
    
    mInAppController[4] = [[InAppPurchaseController alloc] init : @"rg_purchase_25_gem"];
    [mInAppController[4] loadProductsInfo];
    
    mInAppController[5] = [[InAppPurchaseController alloc] init : @"rg_purchase_50_gem"];
    [mInAppController[5] loadProductsInfo];
    
    
    // if ! pro version
    if ([msAengineInterface getInt:45] == 0)
    {
        // ads
        {
            self.adBanner = [[GADBannerView alloc]
                             initWithAdSize:kGADAdSizeSmartBannerLandscape];
            self.adBanner.adUnitID = @"ca-app-pub-2521663686789318/7850709180";
            self.adBanner.delegate = self;
            [self.adBanner setRootViewController:self];
            [self.view addSubview:self.adBanner];
            //self.adBanner.center = CGPointMake(self.view.center.x, self.adBanner.center.y);
            GADRequest *r = [[GADRequest alloc] init];
            
            [self.adBanner loadRequest:r];
        }
        {
            self.interstitial = [self createAndLoadInterstitial];
        }
    }
    else
    {
        self.adBanner = nil;
        self.interstitial = nil;
    }
    

    
    
    mOrientationFactor = 1.0;
    
    mSendLoadingFinishData = false;
    mSignedIn = false;
    mSignInOperationActive = false;
    mMatchStarted = false;
    mRoomClosed = true;
    _leaderboardIdentifier = @"";
    
    [self authenticateLocalPlayer];
    
}

- (GADInterstitial *)createAndLoadInterstitial {
    
    GADInterstitial *interstitial =
    [[GADInterstitial alloc] initWithAdUnitID:@"ca-app-pub-2521663686789318/3280908784"];
    interstitial.delegate = self;
    [interstitial loadRequest:[GADRequest request]];
    [msAengineInterface sendInt:43 : 1];
    return interstitial;
    
    /*GADInterstitial *interstitial = [[GADInterstitial alloc] init];
    interstitial.adUnitID = @"ca-app-pub-2521663686789318/3280908784";
    interstitial.delegate = self;
    [interstitial loadRequest:[GADRequest request]];
    [msAengineInterface sendInt:43 : 1];
    return interstitial;*/
}

- (void)interstitialDidDismissScreen:(GADInterstitial *)interstitial {
    self.interstitial = [self createAndLoadInterstitial];
}

// We've received an ad successfully.
- (void)adViewDidReceiveAd:(GADBannerView *)adView
{
    NSLog(@"Received ad successfully");
}

- (void)adView:(GADBannerView *)view didFailToReceiveAdWithError:(GADRequestError *)error
{
    NSLog(@"Failed to receive ad with error: %@", [error localizedFailureReason]);
}


-(void) onPlateChanged:(UITextField *)textField
{
    if ([textField.text length] > 10)
    {
        textField.text = [textField.text substringToIndex:10];
    }
}

- (void)onPlateEntered:(UITextField *)textField
{
    [textField resignFirstResponder];
    NSString* plate = textField.text;
    [msAengineInterface sendPlate:plate];
}
-(void)onPlateLeaved:(UITextField *)textField
{
    [textField resignFirstResponder];
    NSString* plate = textField.text;
    [msAengineInterface sendPlate:plate];
}

- (BOOL)prefersStatusBarHidden {
    return YES;
}

- (void)dealloc
{
    [self tearDownGL];
    
    if ([EAGLContext currentContext] == self.context) {
        [EAGLContext setCurrentContext:nil];
    }
}

- (void)didReceiveMemoryWarning
{
    [super didReceiveMemoryWarning];
    
    if ([self isViewLoaded] && ([[self view] window] == nil)) {
        self.view = nil;
        
        [self tearDownGL];
        
        if ([EAGLContext currentContext] == self.context) {
            [EAGLContext setCurrentContext:nil];
        }
        self.context = nil;
    }
    
    // Dispose of any resources that can be recreated.
}



-(void)touchesBegan:(NSSet *)touches withEvent:(UIEvent *)event {
    
    
    for ( UITouch* touch in touches )
    {
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == nil)
            {
                index = i;
                mTouches[i] = touch;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:0:index:location.x:location.y];
        
    }
}

-(void)touchesEnded:(NSSet *)touches withEvent:(UIEvent *)event {
    
    for ( UITouch* touch in touches )
    {
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == touch)
            {
                index = i;
                mTouches[i] = nil;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:2:index:location.x:location.y];
        
    }
    
}

-(void)touchesCancelled:(NSSet *)touches withEvent:(UIEvent *)event {
    
    for ( UITouch* touch in touches )
    {
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == touch)
            {
                index = i;
                mTouches[i] = nil;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:2:index:location.x:location.y];
        
    }
    
}



-(void)touchesMoved:(NSSet *)touches withEvent:(UIEvent *)event {
    
    for ( UITouch* touch in touches )
    {
        
        CGPoint location = [touch locationInView:[touch view]];
        
        int index = -1;
        for(int i = 0; i < 4; i++)
            if(mTouches[i] == touch)
            {
                index = i;
                break;
            }
        
        if (index >= 0)
            [msAengineInterface updateInput:1:index:location.x:location.y];
        
    }
    
}



- (void)setupGL
{
    [EAGLContext setCurrentContext:self.context];
    
    CGRect screenBound = [[UIScreen mainScreen] bounds];
    CGSize screenSize = screenBound.size;
    int screenWidth = screenSize.width;
    int screenHeight = screenSize.height;
    
    NSLog(@"screen size : %i, %i", screenWidth, screenHeight);
    
    if (!mEngineInited)
    {
        mEngineInited = true;
        if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
        {
            [msAengineInterface initEngine:screenWidth:screenHeight];
        }
        else
        {
            [msAengineInterface initEngine:screenHeight:screenWidth];
        }
        
        
    }
    else
    {
        [msAengineInterface restoreSurface];
    }
    
    
    NSString* plate = textFieldPlate.text;
    [msAengineInterface sendPlate:plate];
    
    
    
}


- (void)tearDownGL
{
    [EAGLContext setCurrentContext:self.context];
}

- (void)postUpdate
{
    int statusdataready = [msAengineInterface getInt:64];
    int bannervis = [msAengineInterface getInt:46];
    
    
    if (bannervis != 0)
    {
        [msAengineInterface sendInt:46 : 0];
        if (self.adBanner != nil)
        {
            if (bannervis == 1)
                self.adBanner.hidden = NO;
            else
                self.adBanner.hidden = YES;
        }
    }
    
    if (statusdataready != 0)
    {
        [msAengineInterface sendInt:64 : 0];
        
        if (mRoomClosed == false)
        {
            [self sendStatusData];
        }
    }
    
}


- (void)update
{
    if ([msAengineInterface getInt:9] != 3)
    {
        if (mSensorRegistered == true)
        {
            mSensorRegistered = false;
            [motionManager stopAccelerometerUpdates];
        }
        
        
        int plateVisReq = [msAengineInterface getInt:4];
        int highScoresVisReq = [msAengineInterface getInt:6];
        int plateChkReq = [msAengineInterface getInt:8];
        int interstitialvis = [msAengineInterface getInt:47];
        //int singoperation = [msAengineInterface getInt:21];
        int checkAchivement = [msAengineInterface getInt:16];
        //int reqAutoMatch = [msAengineInterface getInt:60];
        int loadfinished = [msAengineInterface getInt:65];
        int reqDisconnect = [msAengineInterface getInt:66];
        int reqInvite = [msAengineInterface getInt:67];
        //int reqHandleInvites = [msAengineInterface getInt:71];
        int gold1req = [msAengineInterface getInt:33];
        int gold2req = [msAengineInterface getInt:34];
        int gold3req = [msAengineInterface getInt:35];
        int gold4req = [msAengineInterface getInt:36];
        int gem1req = [msAengineInterface getInt:37];
        int gem2req = [msAengineInterface getInt:38];
        int facelike = [msAengineInterface getInt:39];
        int watchvideo = [msAengineInterface getInt:40];
        int rateus = [msAengineInterface getInt:49];
        int moreapps = [msAengineInterface getInt:53];
        int sharescore = [msAengineInterface getInt:19];
        
        if (sharescore != 0)
        {
            [msAengineInterface sendInt:19 : 0];
            
            [self sendScreenShot];
        }
        
        if (interstitialvis != 0)
        {
            [msAengineInterface sendInt:47 : 0];
            if (self.interstitial != nil)
            {
                if (interstitialvis == 1)
                {
                    if ([self.interstitial isReady])
                    {
                        [self.interstitial presentFromRootViewController:self];
                    }
                }
                else if (interstitialvis == 3)
                {
                    // do nothing for admob.it will auto load
                }

            }
        }


        if (moreapps != 0)
        {
            [msAengineInterface sendInt:53 : 0];

            NSURL *url = [ [ NSURL alloc ] initWithString: @"https://itunes.apple.com/us/developer/digital-dash/id1087558294" ];
            
            
            [[UIApplication sharedApplication] openURL:url
                                              options:@{}
                                    completionHandler:nil];
        }

        if (watchvideo != 0)
        {
            [msAengineInterface sendInt:40 : 0];
        }
        
        if (plateVisReq != 0)
        {
            [msAengineInterface sendInt:4:0];
            if (plateVisReq == 1)
                textFieldPlate.hidden = NO;
            else
                textFieldPlate.hidden = YES;
        }
        
        if (plateChkReq != 0)
        {
            [msAengineInterface sendInt:8:0];
            NSString* plateText = [msAengineInterface getString:5];
            textFieldPlate.text = plateText;
            [textFieldPlate setNeedsDisplay];
            
            NSString* plate = textFieldPlate.text;
            [msAengineInterface sendPlate:plate];
        }
        
        if (facelike != 0)
        {
            [msAengineInterface sendInt:39 : 0];
            
            NSURL *url = [ [ NSURL alloc ] initWithString: @"https://www.facebook.com/digitaldashgames" ];
            
            [[UIApplication sharedApplication] openURL:url
                                              options:@{}
                                    completionHandler:nil];
        }
        
        if (highScoresVisReq != 0)
        {
            [msAengineInterface sendInt:6:0];
            if (mSignedIn == true)
            {
                [self reportScores];
                [self showLeaderboard];
            }
            else
            {
                [self authenticateLocalPlayer];
            }
        }
        
        
        if (checkAchivement != 0)
        {
            [msAengineInterface sendInt:16:0];
            if (mSignedIn == true)
            {
                
                
                for (int i = 0; i < 15; i++)
                {
                    int status = [msAengineInterface getAchivement:i];
                    
                    if (status == 1)
                    {
                        NSString* achievement_id = @"";
                    
                        if (i == 0)
                            achievement_id = @"finish_amateur_levels";
                        else if (i == 1)
                            achievement_id = @"finish_medium_levels";
                        else if (i == 2)
                            achievement_id = @"finish_elite_levels";
                        else if (i == 3)
                            achievement_id = @"finish_professional_levels";
                        else if (i == 4)
                            achievement_id = @"finish_beyond_levels";
                        else if (i == 5)
                            achievement_id = @"drift_100m";
                        else if (i == 6)
                            achievement_id = @"drift_250m";
                        else if (i == 7)
                            achievement_id = @"finish_lap_under_90s";
                        else if (i == 8)
                            achievement_id = @"finish_lap_under_80s";
                        else if (i == 9)
                            achievement_id = @"drive_over_100kms";
                        else if (i == 10)
                            achievement_id = @"drive_over_250kms";
                        else if (i == 11)
                            achievement_id = @"upgrade_1_perfect_car";
                        else if (i == 12)
                            achievement_id = @"upgrade_3_perfect_car";
                        else if (i == 13)
                            achievement_id = @"own_10_online_medals";
                        else if (i == 14)
                            achievement_id = @"own_25_online_medals";
                    
                        [self updateAchievement : achievement_id : i];
                    }
                }

                
                
            }
            else
            {
                [self authenticateLocalPlayer];
            }
        }

        if (reqInvite != 0)
        {
            [msAengineInterface sendInt:67:0];
            if (mSignedIn == true)
            {
                int minPlayers = [msAengineInterface getInt:63];
                
                [self findAutoMatch: minPlayers];
            }
            else
            {
                [self authenticateLocalPlayer];
            }
        }

        if (loadfinished != 0)
        {
            [msAengineInterface sendInt:65:0];
            if (mSendLoadingFinishData)
            {
                [self sendReadySignal];
                mSendLoadingFinishData = false;
            }				
        }
        
        if (reqDisconnect != 0)
        {
            [msAengineInterface sendInt:66:0];
            [self closeRoom];
        }
        
        if (rateus != 0)
        {
            [msAengineInterface sendInt:49 : 0];
         
            NSURL *url = [ [ NSURL alloc ] initWithString: @"https://itunes.apple.com/us/app/racing-garage/id1087558295" ];
         
            [[UIApplication sharedApplication] openURL:url
                                              options:@{}
                                    completionHandler:nil];
        }
        
        if (gold1req != 0)
        {
            [msAengineInterface sendInt:33 : 0];
            [mInAppController[0] makePurchase: mInAppController[0]->mProduct];
        }
        if (gold2req != 0)
        {
            [msAengineInterface sendInt:34 : 0];
            [mInAppController[1] makePurchase: mInAppController[1]->mProduct];
        }
        if (gold3req != 0)
        {
            [msAengineInterface sendInt:35 : 0];
            [mInAppController[2] makePurchase: mInAppController[2]->mProduct];
        }
        if (gold4req != 0)
        {
            [msAengineInterface sendInt:36 : 0];
            [mInAppController[3] makePurchase: mInAppController[3]->mProduct];
        }
        if (gem1req != 0)
        {
            [msAengineInterface sendInt:37 : 0];
            [mInAppController[4] makePurchase: mInAppController[4]->mProduct];
        }
        if (gem2req != 0)
        {
            [msAengineInterface sendInt:38 : 0];
            [mInAppController[5] makePurchase: mInAppController[5]->mProduct];
        }
        
        // buy
        if (mInAppController[0].mSendBuyItemSignal == true)
        {
            mInAppController[0].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 50000];
        }
        if (mInAppController[1].mSendBuyItemSignal == true)
        {
            mInAppController[1].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 100000];
        }
        if (mInAppController[2].mSendBuyItemSignal == true)
        {
            mInAppController[2].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 250000];
        }
        if (mInAppController[3].mSendBuyItemSignal == true)
        {
            mInAppController[3].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:41: 750000];
        }
        if (mInAppController[4].mSendBuyItemSignal == true)
        {
            mInAppController[4].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:42: 25];
        }
        if (mInAppController[5].mSendBuyItemSignal == true)
        {
            mInAppController[5].mSendBuyItemSignal = false;
            [msAengineInterface sendInt:42: 50];
        }
        
        
        
        if (mInAppController[0].mProductTaken)
        {
            // send market ready signal
            [msAengineInterface sendInt:32: 1];
        }
        
        
    }
    else
    {
        if (mSensorRegistered == false)
        {
            mSensorRegistered = true;
            [motionManager startAccelerometerUpdates];
        }
    }
    
    
    

    

    

    

    

    
    /*for (int i = 0; i < 6; i++)
     {
     if (mInAppController[i].mSendBuyButtonEnableSignal == true) // dusun
     {
     [msAengineInterface sendInt:48: i];
     mInAppController[i].mSendBuyButtonEnableSignal = false;
     }
     
     if (mInAppController[i].mSendBuyButtonDisableSignal == true) // dusun
     {
     [msAengineInterface sendInt:48: i + 6];
     mInAppController[i].mSendBuyButtonDisableSignal = false;
     }
     }*/
    
    
    /*if (self.mInAppController.mSendBuyCancelSignal == true) // bir hata oldu
     {
     SkillsMenu* sklMenu = [self.mFcViewController getMenu:4];
     [sklMenu buycancel];
     self.mInAppController.mSendBuyCancelSignal = false;
     }*/
 

    

    
    
    
}



- (void)glkView:(GLKView *)view drawInRect:(CGRect)rect
{
    if (mSensorRegistered == true)
    {
        mSensorX = motionManager.accelerometerData.acceleration.x;
        mSensorY = motionManager.accelerometerData.acceleration.y;
    
        UIInterfaceOrientation ori = [[UIApplication sharedApplication] statusBarOrientation];

        if (ori == UIInterfaceOrientationLandscapeLeft)
        {
            mOrientationFactor = 1.0f;
        }
        else if (ori == UIInterfaceOrientationLandscapeRight)
        {
            mOrientationFactor = -1.0f;
        }
    
        [msAengineInterface updateInput:3:0:mSensorX * mOrientationFactor: mSensorY * mOrientationFactor];
    }
    
    [msAengineInterface stepEngine];
    
    [self postUpdate];
    
    
}


-(void)authenticateLocalPlayer
{
    if (mSignInOperationActive == false)
    {
        mSignInOperationActive = true;
        GKLocalPlayer *localPlayer = [GKLocalPlayer localPlayer];
    
        
        
        localPlayer.authenticateHandler = ^(UIViewController *viewController, NSError *error){
        if (viewController != nil)
        {
            [self presentViewController:viewController animated:YES completion:nil];
        }
        else
        {
            if ([GKLocalPlayer localPlayer].authenticated)
            {
                [[GKLocalPlayer localPlayer] registerListener:self];
                
                
                _mOwnerId = localPlayer.playerID;
                mSignedIn = true;
                [msAengineInterface sendInt:20: 1];
                
                NSLog(@"assign ettim id : %@", _mOwnerId);
                
                // Get the default leaderboard identifier.
                [[GKLocalPlayer localPlayer] loadDefaultLeaderboardIdentifierWithCompletionHandler:^(NSString *leaderboardIdentifier, NSError *error)
                {
                    
                    if (error != nil)
                    {
                        NSLog(@"%@", [error localizedDescription]);
                    }
                    else
                    {
                        _leaderboardIdentifier = leaderboardIdentifier;
                        
                        [self reportScores];
                    }
                }];
            }
            
            else
            {
                mSignedIn = false;
                [msAengineInterface sendInt:20: 0];
            }
        }
        };
        mSignInOperationActive = false;
    }
}


-(void)reportScores
{
    // total distance drived
    double longestdrive = [msAengineInterface getFloat:14];
    if (longestdrive > 0.1)
    {
        int64_t senddata = (int64_t)(longestdrive * 10.0f);
        [self reportScore: @"total_drive_distance" : senddata];
    }
    // longest drift
    double bestdrift = [msAengineInterface getFloat:13];
    if (bestdrift > 5.0)
    {
        int64_t senddata = (int64_t)(bestdrift*10.0f);
        [self reportScore: @"longest_drift" : senddata];
    }
    // best lap time
    double bestlap = [msAengineInterface getFloat:15];
    if (bestlap < 300.0)
    {
        int64_t senddata = (int64_t)(bestlap*10.0f);
       [self reportScore: @"best_lap_time" : senddata];
    }
    
    // perfect cars
    int count = [msAengineInterface getInt:11];
    if (count > 0)
    {
        int64_t senddata = (int64_t)count;
        [self reportScore: @"number_of_perfect_cars" : senddata];
    }
    // online medals
    int medals = [msAengineInterface getInt:12];
    if (medals > 0)
    {
        int64_t senddata = (int64_t)medals;
        [self reportScore: @"online_medal_count" : senddata];
    }

}

-(void)reportScore : (NSString*) leaderBoardId : (int64_t) scoreP
{
    // Create a GKScore object to assign the score and report it as a NSArray object.
    GKScore *score = [[GKScore alloc] initWithLeaderboardIdentifier:leaderBoardId];
    score.value = scoreP;
    
    [GKScore reportScores:@[score] withCompletionHandler:^(NSError *error)
    {
        if (error != nil)
        {
            NSLog(@"%@", [error localizedDescription]);
        }
    }];
}


-(void)showLeaderboard
{
    GKGameCenterViewController *gcViewController = [[GKGameCenterViewController alloc] init];
    
    gcViewController.gameCenterDelegate = self;
    
    
    gcViewController.viewState = GKGameCenterViewControllerStateLeaderboards;
    //gcViewController.leaderboardIdentifier = _leaderboardIdentifier;
    
    
    [self presentViewController:gcViewController animated:YES completion:nil];
}


-(void)gameCenterViewControllerDidFinish:(GKGameCenterViewController *)gameCenterViewController
{
    [gameCenterViewController dismissViewControllerAnimated:YES completion:nil];
}

-(void)showAchievements
{
    GKGameCenterViewController *gcViewController = [[GKGameCenterViewController alloc] init];
    
    gcViewController.gameCenterDelegate = self;
    
    gcViewController.viewState = GKGameCenterViewControllerStateAchievements;
    
    [self presentViewController:gcViewController animated:YES completion:nil];
}

-(void)updateAchievement : (NSString*) achievementId : (int) index
{

    GKAchievement *scoreAchievement = [[GKAchievement alloc] initWithIdentifier:achievementId];
    scoreAchievement.percentComplete = 100;
    
    
    NSArray *achievements =  @[scoreAchievement];
    
    [GKAchievement reportAchievements:achievements withCompletionHandler:^(NSError *error)
     {
        if (error != nil)
        {
            NSLog(@"%@", [error localizedDescription]);
        }
        else
        {
            [msAengineInterface sendAchivement:index:2];
            
        }
    }];
}

-(void)findAutoMatch : (int)numPlayers
{
    if (mRoomClosed == false || mSignedIn == false) return;
    
    mMatchStarted = false;
    
    self.match = nil;
    [self dismissViewControllerAnimated:NO completion:nil];
    
    GKMatchRequest *request = [[GKMatchRequest alloc] init];
    request.minPlayers = numPlayers;
    request.maxPlayers = numPlayers;
    
    GKMatchmakerViewController *mmvc =
    [[GKMatchmakerViewController alloc] initWithMatchRequest:request];
    mmvc.matchmakerDelegate = self;
    
    [self presentViewController:mmvc animated:YES completion:nil];
}

// The user has cancelled matchmaking
- (void)matchmakerViewControllerWasCancelled:(GKMatchmakerViewController *)viewController {
    [viewController dismissViewControllerAnimated:YES completion:nil];
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

// Matchmaking has failed with an error
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFailWithError:(NSError *)error {
    [viewController dismissViewControllerAnimated:YES completion:nil];
    NSLog(@"Error finding match: %@", error.localizedDescription);
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

// A peer-to-peer match has been found, the game should start
- (void)matchmakerViewController:(GKMatchmakerViewController *)viewController didFindMatch:(GKMatch *)match {
    [viewController dismissViewControllerAnimated:YES completion:nil];
    self.match = match;
    match.delegate = self;
    
    // once buraya geldini varsayiyorum. onroomcreated gibi
    [msAengineInterface sendString:61: _mOwnerId];
    mRoomClosed = false;
    
    if (match.expectedPlayerCount == 0 && mMatchStarted == false)
    {
        mMatchStarted = true;
        [self retreivePlayerInfos];
        [self sendNetworkCarInfo];
        
        
        
    }
}

// The match received data sent from the player.
- (void)match:(GKMatch *)match didReceiveData:(NSData *)data fromPlayer:(NSString *)playerID {
    if (_match != match) return;
    
    int len = (int)data.length;
    unsigned char* pdata = (unsigned char*)[data bytes];
    
    [msAengineInterface sendNetwotkMsg:pdata :len :playerID];
    
}

// The player state changed (eg. connected or disconnected)
- (void)match:(GKMatch *)match player:(NSString *)playerID didChangeState:(GKPlayerConnectionState)state {
    if (_match != match) return;
    
   
    
    switch (state)
    {
        case GKPlayerStateConnected:
            // handle a new player connection.
            NSLog(@"Player connected!");
        
        
            if (match.expectedPlayerCount == 0 && mMatchStarted == false)
            {
                mMatchStarted = true;
                NSLog(@"Ready to start match!");
                
                [self retreivePlayerInfos];
                [self sendNetworkCarInfo];
            }
            
            break;
        
        case GKPlayerStateDisconnected:
            // a player just disconnected.
            NSLog(@"Player disconnected!");
            if ([msAengineInterface getInt:9] != 3 && mRoomClosed == false)
            {
                [msAengineInterface sendInt: 62 : 1];
                [self closeRoom];
            }
        
            break;
    }
}

// The match was unable to connect with the player due to an error.
- (void)match:(GKMatch *)match connectionWithPlayerFailed:(NSString *)playerID withError:(NSError *)error {
    
    if (_match != match) return;
    
    NSLog(@"Failed to connect to player with error: %@", error.localizedDescription);
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

// The match was unable to be established with any players due to an error.
- (void)match:(GKMatch *)match didFailWithError:(NSError *)error {
    
    if (_match != match) return;
    
    NSLog(@"Match failed with error: %@", error.localizedDescription);
    [msAengineInterface sendInt: 62 : 1];
    [self closeRoom];
}

-(void)closeRoom
{
    if (mRoomClosed == false)
    {
        mRoomClosed = true;
        [_match disconnect];
    }
}

-(void)sendReadySignal
{
    unsigned char* msg = [msAengineInterface getNetwotkMsg:2];
    
    NSData *packet = [NSData dataWithBytes: (const void *)msg length: 4];
    
    NSError *error;
    [_match sendDataToAllPlayers: packet withDataMode: GKMatchSendDataReliable error: &error];
    if (error != nil)
    {
        // handle the error
    }
}

-(void)sendStatusData
{
    unsigned char* msg = [msAengineInterface getNetwotkMsg:3];
    
    NSData *packet = [NSData dataWithBytes: (const void *)msg length: 108];
    
    
    NSError *error;
    [_match sendDataToAllPlayers: packet withDataMode: GKMatchSendDataUnreliable error: &error];
    if (error != nil)
    {
        // handle the error
    }
}

-(void)sendNetworkCarInfo
{
    unsigned  char* msg = [msAengineInterface getNetwotkMsg:1];
    
    
    NSData *packet = [NSData dataWithBytes: (const void *)msg length: 32];
    
    NSError *error;
    [_match sendDataToAllPlayers: packet withDataMode: GKMatchSendDataReliable error: &error];
    if (error != nil)
    {
        // handle the error
    }
    
    mSendLoadingFinishData = true;
}


-(void)player:(GKPlayer *)player didAcceptInvite:(GKInvite *)invite
{
    mMatchStarted = false;
    [msAengineInterface sendInt: 69 : 1];
    
    GKMatchmakerViewController *mmvc =
    [[GKMatchmakerViewController alloc] initWithInvite:invite];
    mmvc.matchmakerDelegate = self;
    
    [self presentViewController:mmvc animated:YES completion:nil];
    
}


-(void)player:(GKPlayer *)player didRequestMatchWithPlayers:(NSArray *)playerIDsToInvite
{
   /* mMatchStarted = false;
    //......insert some cleanup code for managing view controllers
    GKMatchRequest *match = [[GKMatchRequest alloc]init];
    match.playersToInvite = playerIDsToInvite;
    
    GKMatchmakerViewController *mmvc = [[GKMatchmakerViewController alloc]initWithMatchRequest:match];
    mmvc.matchmakerDelegate = self;
    [[[[[UIApplication sharedApplication]delegate]window]rootViewController]presentViewController:mmvc animated:YES completion:nil];*/
}

-(void)retreivePlayerInfos
{
    
        
    GKLocalPlayer *localPlayer = [GKLocalPlayer localPlayer];
    [localPlayer loadPhotoForSize:GKPhotoSizeSmall withCompletionHandler:^(UIImage *photo, NSError *error)
     {
         if (error != nil)
         {
             NSLog(@"%@", error.localizedDescription);
             [msAengineInterface sendPlayerInfo: NULL : 0 : localPlayer.playerID : localPlayer.alias];
         }
         else
         {
             if (photo != nil)
             {
                 UIGraphicsBeginImageContext(photo.size);
                 [photo drawInRect:CGRectMake(0,0,photo.size.width,photo.size.height)];
                 
                 UIImage *newImage = UIGraphicsGetImageFromCurrentImageContext();
                 UIGraphicsEndImageContext();
                 
                 NSData *imageData = UIImageJPEGRepresentation(newImage, 0.5f);
                 int len = (int)[imageData length];
                 char *byteData= (char*)malloc(len);
                 [imageData  getBytes:byteData length:len];
                 
                 [msAengineInterface sendPlayerInfo: byteData : len : localPlayer.playerID : localPlayer.alias]; //isit alias
             }
             else
             {
                 [msAengineInterface sendPlayerInfo: NULL : 0 : localPlayer.playerID : localPlayer.alias];
             }
         }
         
         
         
     }];

    NSLog(@"id sayisi %i", (int)_match.playerIDs.count);

     
    [GKPlayer loadPlayersForIdentifiers:_match.playerIDs
                  withCompletionHandler:^(NSArray *players, NSError *error)
     {
  
         if ( players != nil && error == nil)
         {
              NSLog(@"donen player sayisi %i", (int)players.count);
             
             for (GKPlayer* player in players)
             {
                 if (player != nil)
                 {
                 NSLog(@"bu da player adi %@", player.alias);
                 
                 [player loadPhotoForSize:GKPhotoSizeSmall withCompletionHandler:^(UIImage *photo, NSError *error)
                  {
                      if (error != nil)
                      {
                          NSLog(@"%@", error.localizedDescription);
                          [msAengineInterface sendPlayerInfo: NULL : 0 : player.playerID : player.alias];
                      }
                      else
                      {
                          if (photo != nil)
                          {
                              UIGraphicsBeginImageContext(photo.size);
                              [photo drawInRect:CGRectMake(0,0,photo.size.width,photo.size.height)];
                              
                              UIImage *newImage = UIGraphicsGetImageFromCurrentImageContext();
                              UIGraphicsEndImageContext();
                              
                              NSData *imageData = UIImageJPEGRepresentation(newImage, 0.5f);
                              int len = (int)[imageData length];
                              char *byteData= (char*)malloc(len);
                              [imageData  getBytes:byteData length:len];
                              
                              [msAengineInterface sendPlayerInfo: byteData : len : player.playerID : player.alias]; //isit alias
                          }
                          else
                          {
                              [msAengineInterface sendPlayerInfo: NULL : 0 : player.playerID : player.alias];
                          }
                      }
                      
                      
                      
                  }];
                 }
                 
             }
             
         }
         
         
     }];

    
 
   
}

-(void)sendLink
{
    NSString *str = @"https://itunes.apple.com/us/app/racing-garage/id1087558295";
    
    
    NSURL *url = [NSURL URLWithString:str];
    
    NSArray* dataToShare2 = @[url];
    NSArray * excludeActivities2 = @[UIActivityTypeAssignToContact, UIActivityTypeCopyToPasteboard, UIActivityTypePostToWeibo, UIActivityTypePrint, UIActivityTypeMessage];
    
    UIActivityViewController* activityViewController2 =
    [[UIActivityViewController alloc] initWithActivityItems:dataToShare2
                                      applicationActivities:nil];
    
    activityViewController2.excludedActivityTypes = excludeActivities2;
    
    if ( [activityViewController2 respondsToSelector:@selector(popoverPresentationController)] )
    {
        // iOS8
        activityViewController2.popoverPresentationController.sourceView = self.view;
    }
    
    [self presentViewController:activityViewController2 animated:YES completion:^{}];


}
-(void)sendScreenShot
{

    
    UIImage *finalImage = [self drawGlToImage];

    
    {
        NSArray* dataToShare = @[finalImage];
        NSArray * excludeActivities = @[UIActivityTypeAssignToContact, UIActivityTypeCopyToPasteboard, UIActivityTypePostToWeibo, UIActivityTypePrint, UIActivityTypeMessage];
        
        UIActivityViewController* activityViewController =
        [[UIActivityViewController alloc] initWithActivityItems:dataToShare
                                          applicationActivities:nil];
        
        activityViewController.excludedActivityTypes = excludeActivities;
        
        if ( [activityViewController respondsToSelector:@selector(popoverPresentationController)] )
        {
            // iOS8
            activityViewController.popoverPresentationController.sourceView = self.view;
        }
        
        if([[UIApplication sharedApplication] respondsToSelector:(@selector(setCompletionWithItemsHandler:))]){
            [activityViewController setCompletionWithItemsHandler:^(NSString *activityType, BOOL completed, NSArray *returnedItems, NSError *activityError) {
                if(completed){
                    // Out of scope of question
                    [self sendLink];
                }
            }];
        }else{
            [activityViewController setCompletionHandler:^(NSString *activityType, BOOL completed) {
                if(completed){
                    // Out of scope of question
                    [self sendLink];
                }
            }];
        }
   
        [self presentViewController:activityViewController animated:YES completion:^{  }];
    }
  
    
}

- (UIImage *)drawGlToImage
{
    UIScreen *mainScreen = [UIScreen mainScreen];
    
    float den = [mainScreen scale];
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
        den = [mainScreen nativeScale];

    
    int s = den;
    
    
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    
    
    int width = viewport[2];
    int height = viewport[3];
    
    int myDataLength = width * height * 4;
    GLubyte *buffer = (GLubyte *) malloc(myDataLength);
    GLubyte *buffer2 = (GLubyte *) malloc(myDataLength);
    glReadPixels(0, 0, width, height, GL_RGBA, GL_UNSIGNED_BYTE, buffer);
    for(int y1 = 0; y1 < height; y1++) {
        for(int x1 = 0; x1 <width * 4; x1++) {
            buffer2[(height - 1 - y1) * width * 4 + x1] = buffer[y1 * 4 * width + x1];
        }
    }
    free(buffer);
    
    CGDataProviderRef provider = CGDataProviderCreateWithData(NULL, buffer2, myDataLength, NULL);
    int bitsPerComponent = 8;
    int bitsPerPixel = 32;
    int bytesPerRow = 4 * width;
    CGColorSpaceRef colorSpaceRef = CGColorSpaceCreateDeviceRGB();
    CGBitmapInfo bitmapInfo = kCGBitmapByteOrderDefault | kCGImageAlphaNoneSkipLast;
    CGColorRenderingIntent renderingIntent = kCGRenderingIntentDefault;
    CGImageRef imageRef = CGImageCreate(width, height, bitsPerComponent, bitsPerPixel, bytesPerRow, colorSpaceRef, bitmapInfo, provider, NULL, NO, renderingIntent);
    CGColorSpaceRelease(colorSpaceRef);
    CGDataProviderRelease(provider);
    UIImage *image = [ UIImage imageWithCGImage:imageRef scale:s orientation:UIImageOrientationUp ];
    return image;
}


@end
