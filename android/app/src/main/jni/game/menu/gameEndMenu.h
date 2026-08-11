#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class gameEndMenu : public baseMenu
{
	
public:

	 
	gameEndMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:
	




public:

	label* labelGold;
	image* imageGold;

	label* labelGem;
	image* imageGem;
	image* imageMedal;


	button* buttonBack;
	

	label* labeldataheader1;
	label* labeldata1;
	image* imagedata1;

	button* buttonCup;

	label* labeldataheader2;
	label* labeldata2;
	image* imagedata2;

	label* labeldataheader3;
	label* labeldata3;
	image* imagedata3;

	label* labeldataheader4;
	label* labeldata4;
	image* imagedata4;

	label* labeldataheader6;
	label* labeldata6;
	image* imagedata6;

	label* labeldataheader5;
	label* labeldata5;
	image* imagedata5; // gem
	image* imagedata5_2; // medal

	
};
