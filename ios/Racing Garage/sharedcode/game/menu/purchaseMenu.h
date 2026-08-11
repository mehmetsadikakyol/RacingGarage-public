#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"


 

class purchaseMenu : public baseMenu
{
	
public:

	 
	purchaseMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

private:
	




public:


	button* buttonBack;


	button* buttonPurchaseGold1;

	button* buttonPurchaseGold2;

	button* buttonPurchaseGold3;

	button* buttonPurchaseGold4;

	button* buttonPurchaseGem1;

	button* buttonPurchaseGem2;

	button* buttonFlike;

	button* buttonWVideo;

	label* labelPur1;
	label* labelPurVal1;
	label* labelPur2;
	label* labelPurVal2;
	label* labelPur3;
	label* labelPurVal3;
	label* labelPur4;
	label* labelPurVal4;
	label* labelPur5;
	label* labelPurVal5;
	label* labelPur6;
	label* labelPurVal6;
	label* labelFlike;
	label* labelFlikeVal;
	label* labelWVideo;
	label* labelWVideoVal;

	label* labelFree1;
	label* labelFree2;

	int mLikeReason;
    int mLikeOperation;
};
