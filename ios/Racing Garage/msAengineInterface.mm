//
//  msAengineInterface.m
//  Football Craft
//
//  Created by Raster Studios on 14.10.2013.
//  Copyright (c) 2013 Raster Studios. All rights reserved.
//

#import "msAengineInterface.h"
#import "sharedcode/game/interface.h"

@implementation msAengineInterface


+ (void)createApp : (NSString*) path : (NSString*) deviceId : (NSString*) cntry : (NSString*) savePath
{
    const char *cpath = [path fileSystemRepresentation];
    std::string appPath(cpath);
    
    const char *scpath = [savePath fileSystemRepresentation];
    std::string sappPath(scpath);
    
    std::string deviceID([deviceId UTF8String]);
    std::string countryCode([cntry UTF8String]);
    
    sendStringData(1, deviceID);
    sendStringData(2, countryCode);
    sendStringData(3, sappPath);
    
    createApp( appPath);
}

+ (void)initEngine: (int) width : (int) height 
{
    UIScreen *mainScreen = [UIScreen mainScreen];

    
    
    float den = [mainScreen scale];
    if ([[[UIDevice currentDevice] systemVersion] floatValue]  >= 8)
        den = [mainScreen nativeScale];
    
    
    NSLog(@"screen size : %i, %i, %f", width, height, den);
    
    engineInit(width, height, den);
    engineSurfaceCreated();
}

+ (void)restoreSurface
{
    engineSurfaceCreated();
}


+ (void)stepEngine
{
    engineStep();
}

+ (void)updateInput: (int) action : (int) pid : (float) x : (float) y
{
    updateInputManager( action,  pid, x,  y, 0);
}

+ (void)pauseGame
{
    pauseEngine();
}

+ (void)resumeGame
{
    resumeEngine();
}

+ (void)sendInt: (int) index : (int) val
{
    sendIntData(index, val);
}

+ (int)getInt: (int) index
{
    return getIntData(index);
}

+ (float)getFloat: (int) index
{
    return getFloatData(index);
}

+ (void)sendFloat: (int) index : (float) val
{
    sendFloatData(index, val);
}



+ (NSString*) getString: (int) index
{
    return [NSString stringWithCString:getStringData(index).c_str() encoding:NSUTF8StringEncoding];
}

+ (void)sendString: (int) index : (NSString*) val
{
    std::string vals([val UTF8String]);
    sendStringData(index, vals);
}


+ (void)sendPlate: (NSString*) plate
{
    std::string vals([plate UTF8String]);
    
    sendPlateTexture(vals);
}

+ (unsigned  char*)getNetwotkMsg: (int) index
{
    return getNetwotkData(index);
}

+ (void)sendNetwotkMsg: (unsigned  char*) pdata : (int) size : (NSString*) sender
{
    std::string vals([sender UTF8String]);
    sendNetwotkData(pdata, size, vals);
}

+ (void)sendPlayerInfo: (char*) bIn : (int) size : (NSString*) sender : (NSString*) nick
{
    std::string senders([sender UTF8String]);
    std::string nicks([nick UTF8String]);
    sendAvatarTexture(bIn, size, senders, nicks);
}

+ (void)sendAchivement: (int) index : (int) val
{
    sendAchivementStatus(index, val);
}

+ (int)getAchivement: (int) index
{
    return getAchivementStatus(index);
}
//
@end
