#pragma once

#include "../msA/Engine/engine.h"



class carColors
{
	
public:

	 
	carColors();

	void getColor(int index, int *R, int *G, int *B);

	int getIndex(int R, int G, int B);

	void getTrafficColor(int index, int *R, int *G, int *B);

	vec4 getNeonColor(int index);

private:

	int mColor[25][3];

	int mTrafficColor[8][3];

	vec4 mNeonColors[8];


};
