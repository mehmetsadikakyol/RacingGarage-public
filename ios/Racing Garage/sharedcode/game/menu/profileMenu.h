#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"




class profileMenu : public baseMenu
{
	
public:

	 
	profileMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void update();

	virtual void back();



private:
	




public:



	button* buttonBack;

	
	label* labelSound;

	label* labelGraphics;
	
	label* labelLanguage;

	label* labelCurrentLanguage;

	button* buttonLangNext;

	button* buttonLangPre;


	tapButton* tapButtonSoundOn;

	tapButton* tapButtonSoundOff;

	tapButton* tapButtonGraphicsHigh;

	tapButton* tapButtonGraphicsLow;

	label* labelControl;

	tapButton* tapButtonControlTilt;

	tapButton* tapButtonControlTouch;

	label* labelSensitivity;

	progressBar* progressSensitivity;

	button* buttonPlus;
	button* buttonMinus;

};
