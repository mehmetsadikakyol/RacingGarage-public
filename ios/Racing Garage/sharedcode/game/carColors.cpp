
#include "carColors.h"
#include "UltimateRaceApp.h"

extern int gScreenShotMode;
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
carColors::carColors()
{

	//kirmizi
	mColor[0][0] = 16; // used
	mColor[0][1] = 0;
	mColor[0][2] = 0;

	//altin
	mColor[1][0] = 12; // used
	mColor[1][1] = 10;
	mColor[1][2] = 8;

	//acik mavi
	mColor[2][0] = 0; // used
	mColor[2][1] = 10;
	mColor[2][2] = 16;

	// acik gri
	mColor[3][0] = 11; // used
	mColor[3][1] = 11;
	mColor[3][2] = 11;


	//koyu gri
	mColor[4][0] = 4;
	mColor[4][1] = 8;
	mColor[4][2] = 0;

	//siyah
	mColor[5][0] = 0; // used
	mColor[5][1] = 0;
	mColor[5][2] = 0;

	// tam mavi
	mColor[6][0] = 0;
	mColor[6][1] = 1;
	mColor[6][2] = 5;

	//orta kirmizi
	mColor[7][0] = 10;
	mColor[7][1] = 0;
	mColor[7][2] = 0;

	//beyaz
	mColor[8][0] = 15; // used
	mColor[8][1] = 15;
	mColor[8][2] = 15;

	//orta gri
	mColor[9][0] = 16; // used
	mColor[9][1] = 12;
	mColor[9][2] = 4;


	mColor[10][0] = 8;
	mColor[10][1] = 0;
	mColor[10][2] = 2;


	//kirmizimsi turuncu
	mColor[11][0] = 16;
	mColor[11][1] = 4;
	mColor[11][2] = 0;


	// turkuaz
	mColor[12][0] = 6;
	mColor[12][1] = 3;
	mColor[12][2] = 8;


	//taksi sarisi
	mColor[13][0] = 7; // used
	mColor[13][1] = 7;
	mColor[13][2] = 7;

	//mavi
	mColor[14][0] = 0;
	mColor[14][1] = 2;
	mColor[14][2] = 10;

	//acik yesil
	mColor[15][0] = 7;
	mColor[15][1] = 14;
	mColor[15][2] = 0;


	//turuncu
	mColor[16][0] = 16;
	mColor[16][1] = 8;
	mColor[16][2] = 0;

	//sari
	mColor[17][0] = 16;
	mColor[17][1] = 14;
	mColor[17][2] = 0;



	//lacivert
	mColor[18][0] = 1;
	mColor[18][1] = 1;
	mColor[18][2] = 2;

	//elektirk kirmizi
	/*mColor[19][0] = 4;
	mColor[19][1] = 0;
	mColor[19][2] = 1;*/

	// gridir
	mColor[19][0] = 12;
	mColor[19][1] = 14;
	mColor[19][2] = 16;


	// yesil
	mColor[20][0] = 2;
	mColor[20][1] = 16;
	mColor[20][2] = 0;


	// en koyu kir
	mColor[21][0] = 16;
	mColor[21][1] = 0;
	mColor[21][2] = 3;

	//koyu buz mavisi
	mColor[22][0] = 4;
	mColor[22][1] = 6;
	mColor[22][2] = 8;


	

	//mavi
	mColor[23][0] = 0;
	mColor[23][1] = 3;
	mColor[23][2] = 16;


	// son
	mColor[24][0] = 3;
	mColor[24][1] = 3;
	mColor[24][2] = 3;


	mTrafficColor[0][0] = 0; // OK
	mTrafficColor[0][1] = 10;
	mTrafficColor[0][2] = 14;

	mTrafficColor[1][0] = 14; //OK
	mTrafficColor[1][1] = 14;
	mTrafficColor[1][2] = 14;

	mTrafficColor[2][0] = 4; //OK
	mTrafficColor[2][1] = 0;
	mTrafficColor[2][2] = 16;

	mTrafficColor[3][0] = 16; //OK
	mTrafficColor[3][1] = 0;
	mTrafficColor[3][2] = 0;

	mTrafficColor[4][0] = 7; // OK
	mTrafficColor[4][1] = 13;
	mTrafficColor[4][2] = 0;

	mTrafficColor[5][0] = 16; //OK
	mTrafficColor[5][1] = 4;
	mTrafficColor[5][2] = 0;

	mTrafficColor[6][0] = 16; // OK
	mTrafficColor[6][1] = 12;
	mTrafficColor[6][2] = 4;

	mTrafficColor[7][0] = 16;
	mTrafficColor[7][1] = 4;
	mTrafficColor[7][2] = 0;

	float activeHeight = 0.75f; // aslinda artik color
	
	#ifdef SCREEN_SHOT_MODE
	if (gScreenShotMode == 1)
	{
		activeHeight = 0.0f;
	}
#endif
	mNeonColors[0].set(0.0,0.0,0.0,activeHeight); // siyah
	mNeonColors[1].set(0.1,0.1,1.0,activeHeight); // mavi
	mNeonColors[2].set(1.0,0.1,0.1,activeHeight); // kirmizi
	mNeonColors[3].set(0.1,1.0,0.1,activeHeight); // yesil
	mNeonColors[4].set(1.0,0.7,0.2,activeHeight); // turuncumsu sari
	mNeonColors[5].set(0.2,0.7,1.0,activeHeight); // yesilimsi mavi	
	mNeonColors[6].set(0.7,0.2,1.0,activeHeight); // pembemsi mavi
	mNeonColors[7].set(0.2,1.0,0.7,activeHeight); // mavimsi yesil
	

}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
vec4 carColors::getNeonColor(int index)
{
	return mNeonColors[index];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carColors::getTrafficColor(int index, int *R, int *G, int *B)
{
	(*R) = mTrafficColor[index][0];
	(*G) = mTrafficColor[index][1];
	(*B) = mTrafficColor[index][2];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
void carColors::getColor(int index, int *R, int *G, int *B)
{
	(*R) = mColor[index][0];
	(*G) = mColor[index][1];
	(*B) = mColor[index][2];
}
//--------------------------------------------------------------------------------------
//
//--------------------------------------------------------------------------------------
int carColors::getIndex(int R, int G, int B)
{
	int index = -1;
	for (int i = 0; i < 25; i++)
	{
		if (mColor[i][0] == R && mColor[i][1] == G && mColor[i][2] == B)
			return i;
	}
	return index;
}
