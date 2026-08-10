#pragma once

#include "../msA/Util/definitions.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h> 
#include <math.h>

#include <stdio.h>
#include <sstream>

#ifndef IS_ANDROID



#ifdef IS_PC

void createApp();

#endif

#ifdef IS_OSX

void createApp(std::string pkgname);

#endif

void engineStep();

void engineInit(int width, int height, float density);

void engineSurfaceCreated();

void updateInputManager( int action, int pid, float x, float y, float z);

void pauseEngine();

void resumeEngine();

int getIntData(int index);

void sendIntData(int index, int val);

float getFloatData(int index);

void sendFloatData(int index, float val);

std::string getStringData(int index);

void sendStringData(int index, std::string val);

void sendPlateTexture( std::string text);

void sendAvatarTexture(/*Byte *bIn,*/ char *bIn, int size, std::string owner, std::string nick);


void backPressed();

void refreshOrientation();

unsigned char* getNetwotkData( int index);

void sendNetwotkData(unsigned char* jbIn, int size, std::string sender);

void sendAchivementStatus(int index, int val);

int getAchivementStatus(int index);
	


#endif



