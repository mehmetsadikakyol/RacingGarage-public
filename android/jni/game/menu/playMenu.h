#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class playMenu : public baseMenu
{
	
public:

	 
	playMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:
	




public:



	button* buttonBack;

	button* buttonCareer;

	button* buttonRandomRace;

	button* buttonOnline;


	label* labelCareer;

	label* labelRandomRace;

	label* labelOnline;

};
