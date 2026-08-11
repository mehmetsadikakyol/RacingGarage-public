#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class upgradeMenu : public baseMenu
{
	
public:

	 
	upgradeMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:
	




public:



	button* buttonBack;

	label* labelMaxSpeed;
	label* labelAcceleration;
	label* labelHandling;
	label* labelNitro;

	progressBar* progressBarMaxSpeed;
	progressBar* progressBarAcceleration;
	progressBar* progressBarHandling;
	progressBar* progressBarNitro;


	label* labelMaxSpeedVal;
	label* labelAccelerationVal;
	label* labelHandlingVal;
	label* labelNitroVal;

	button* buttonUpgradeMaxSpeed;
	button* buttonUpgradeAcceleration;
	button* buttonUpgradeHandling;
	button* buttonUpgradeNitro;

	label* labelMaxSpeedNextVal;
	label* labelAccNextVal;
	label* labelHandlingNextVal;
	label* labelNitroNextVal;

	label* labelGold;
	image* imageGold;

	label* labelGem;
	image* imageGem;

	label* labelMaxSpeedGold;
	image* imageMaxSpeedGold;
	label* labelAccGold;
	image* imageAccGold;
	label* labelHandlingGold;
	image* imageHandlingGold;
	label* labelNitroGold;
	image* imageNitroGold;
};
