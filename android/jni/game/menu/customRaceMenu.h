#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"




class customRaceMenu : public baseMenu
{

public:


	customRaceMenu(int w, int h);


	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:





public:


	image* imageStages[4];

	button* buttonBack;

	button* buttonStart;

	button* buttonPreviousLevel;

	button* buttonNextLevel;

	label* labelInfo;

	
	button* buttonPreviousCareer;

	button* buttonNextCareer;

	label* labelCareer;

	button* buttonPreviousDirection;

	button* buttonNextDirection;

	label* labelDirection;

};
