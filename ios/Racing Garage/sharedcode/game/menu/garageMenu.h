#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class garageMenu : public baseMenu
{
	
public:

	 
	garageMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();


private:
	




public:

	button* buttonNextCar;

	button* buttonPreviousCar;

	button* buttonBack;

	button* buttonSnapShot;

	image* imageColors[8];

	image* imageColorWindows[8];

	image* imageOffColor;

	image* imageColorSelectedWindows[8];

	tapButton* tapButtonColor;

	tapButton* tapButtonPlate;

	tapButton* tapButtonDriving;

	tapButton* tapButtonLamp;

	label* labelCarInfo;

	label* labelCarPrice;

	button* buttonUnlockCar;

	button* buttonUnlockColors[4];

	image* imageGemUnlockColors[4];

	int mColorIndex;

	int mNeonColorIndex;

	image* imageCarPrice;
	image* imageCarGemPrice;

	label* labelCarGemPrice;

	label* labelGold;
	image* imageGold;
	button* buttonPurchase;

	label* labelGem;
	image* imageGem;
	button* buttonPurchaseGem;



	label* labelMaxSpeed;
	label* labelAcceleration;
	label* labelHandling;
	label* labelNitro;

	progressBar* progressBarMaxSpeed;
	progressBar* progressBarAcceleration;
	progressBar* progressBarHandling;
	progressBar* progressBarNitro;

	button* buttonUpgrade;


	label* labelMaxSpeedVal;
	label* labelAccelerationVal;
	label* labelHandlingVal;
	label* labelNitroVal;

};
