#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class careerMenu : public baseMenu
{
	
public:

	 
	careerMenu(int w, int h);

	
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

	label* labelStage;

	label* labelInfo;

	button* buttonPreviousCareer;

	button* buttonNextCareer;

	label* labelCareer;

};
