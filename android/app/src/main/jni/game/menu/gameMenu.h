#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


void resume_click();

void pause_click();

void brake_on();

void brake_up();


class gameMenu : public baseMenu
{
	
public:

	 
	gameMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:
	





public:

	
	button* buttonPause;

	button* buttonBrake;

	button* buttonSmallBrake1;
	button* buttonSmallBrake2;

	button* buttonNos;

	button* buttonSmallNos1;
	button* buttonSmallNos2;

	image* imageSpeedBack;

	image* imageReverseTimeBack;

	image* imageTimeBack;

	image* imagePosBack;

	progressBar* progressBarNitro;

	image* imagePopUpBack;

	button* buttonResume;

	button* buttonExit;

	button* buttonRestart;

	button* buttonCamera;

	button* buttonTurnLeft;

	button* buttonTurnRight;

	bool mNosHandled;
};
