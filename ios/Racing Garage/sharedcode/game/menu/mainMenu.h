#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 
void askForExit();

class mainMenu : public baseMenu
{
	
public:

	 
	mainMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

	void enablePurchaseShortCutIfAvailable();

private:
	




public:

	button* buttonSignIn;
	button* buttonSignOut;


	bool mMoreAppsReady;

	button* buttonMoreApps;

	button* buttonGoToPurchaseMenu;
	button* buttonGoToBonusMenu;
	
	button* buttonPlay;

	label* labelPlay;

	button* buttonProfile;

	label* labelProfile;

	button* buttonGarage;

	label* labelGarage;

	button* buttonHighScores;

	label* labelHighScores;


	image* imageHeader;

	image* imageHeader2;

	image* imagePopUpBack;

	label* exitInfo;

	button* buttonYes;

	button* buttonNo;
};
