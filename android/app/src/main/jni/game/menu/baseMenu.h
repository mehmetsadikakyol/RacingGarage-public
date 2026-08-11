#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "../guiStrings.h"
#include "../../msA/Gui/tapButton.h"
#include "../../msA/Gui/progressBar.h"




class baseMenu
{
	
public:

	 
	baseMenu(int w, int h);

	virtual void update();

	virtual void enable() = 0;

	virtual void disable() = 0;
	
	virtual void createComponents() = 0;

	virtual void onLanguageChanged() = 0;

	virtual void back() = 0;

	virtual void onScroll(float delta);

	virtual void updateData();

	button* createButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName);

	tapButton* createTapButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName);

	button* createGameButton(float height, float aspect, float centerx, float centery, float depth);

	image* createImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName);

	label* createLabel(CBitmapFont* font, float centerx, float centery, std::string text, bool pressable = false);

	void refreshLabel(float centerx, label* lbl);

	void resizeImage(float height, float aspect, float centerx, float centery, image* img);

	void resizeButton(float height, float aspect, float centerx, float centery, button* but);

	int mWidth;
	int mHeight;

	bool mEnabled;

	float mTextColor[4];
	float mDownTextColor[4];
	float mDisabledTextColor[4];

	CBitmapFont* mFont;
	CBitmapFont* mSmallFont;


private:
	


public:


	

};
