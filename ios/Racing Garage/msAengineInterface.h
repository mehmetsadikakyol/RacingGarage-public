//
//  msAengineInterface.h
//  Football Craft
//
//  Created by Raster Studios on 14.10.2013.
//  Copyright (c) 2013 Raster Studios. All rights reserved.
//

#import <Foundation/Foundation.h>
#import <UIKit/UIKit.h>
#import <GLKit/GLKit.h>
#import <CoreMotion/CoreMotion.h>

@interface msAengineInterface : NSObject
{
    
}

+ (void)createApp : (NSString*) path : (NSString*) deviceId : (NSString*) cntry : (NSString*) savePath;

+ (void)initEngine: (int) width : (int) height;

+ (void)restoreSurface;

+ (void)stepEngine;

+ (void)updateInput: (int) action : (int) pid : (float) x : (float) y;

+ (void)pauseGame;

+ (void)resumeGame;

+ (NSString*) getString: (int) index;

+ (int)getInt: (int) index;

+ (float)getFloat: (int) index;

+ (void)sendString: (int) index : (NSString*) val;

+ (void)sendInt: (int) index : (int) val;

+ (void)sendFloat: (int) index : (float) val;

+ (void)sendPlate: (NSString*) plate;

+ (unsigned  char*)getNetwotkMsg: (int) index;

+ (void)sendNetwotkMsg: (unsigned  char*) pdata : (int) size : (NSString*) sender;

+ (void)sendPlayerInfo: (char*) bIn : (int) size : (NSString*) sender : (NSString*) nick;

+ (void)sendAchivement: (int) index : (int) val;

+ (int)getAchivement: (int) index;


@end
