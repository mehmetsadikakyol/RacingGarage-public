#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class achivementCompletedMenu : public baseMenu
{
	
public:

	 
	achivementCompletedMenu(int w, int h);

	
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


	button* buttonBack;
	

	label* labelAchivementInfo;

	label* labelAllLevelsInfo;

	label* labeldataheader1;
	label* labeldata1;
	image* imagedata1;

	label* labeldataheader5;
	label* labeldata5;
	image* imagedata5;

	
};
