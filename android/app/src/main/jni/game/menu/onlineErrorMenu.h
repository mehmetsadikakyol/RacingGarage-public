#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class onlineErrorMenu : public baseMenu
{
	
public:

	 
	onlineErrorMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:
	




public:



	button* buttonBack;

	button* buttonErrorOk;


	label* labelErrorLine1;
	label* labelErrorLine2;

	

};
