
#include "mainMenu.h"



baseMenu::baseMenu(int w, int h)
{
	mWidth = w;
	mHeight = h;

	mEnabled = true;

	mTextColor[0] = 0.6;
	mTextColor[1] = 1.0;
	mTextColor[2] = 0.8;
	mTextColor[3] = 0.75;

	mDownTextColor[0] = 0.9;
	mDownTextColor[1] = 1.0;
	mDownTextColor[2] = 1.0;
	mDownTextColor[3] = 0.8;
	
	mTextColor[0] = 0.65;
	mTextColor[1] = 1.0;
	mTextColor[2] = 0.9;
	mTextColor[3] = 0.9;

	mDownTextColor[0] = 0.9;
	mDownTextColor[1] = 1.0;
	mDownTextColor[2] = 1.0;
	mDownTextColor[3] = 1.0;

	mDisabledTextColor[0] = 0.4;
	mDisabledTextColor[1] = 0.4;
	mDisabledTextColor[2] = 0.4;
	mDisabledTextColor[3] = 0.7;





	mFont = NULL;
}

void baseMenu::resizeImage(float height, float aspect, float centerx, float centery, image* img)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	img->resize(x, y, width , height);
}

void baseMenu::resizeButton(float height, float aspect, float centerx, float centery, button* but)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	but->resize(x, y, width , height);
}

void baseMenu::refreshLabel(float centerx, label* lbl)
{
	float w,h;
	lbl->mFont->getTextSize(lbl->mText, &w, &h);

	float width = w / (float)mWidth;
	float height = h / (float)mHeight;

	float x = centerx - width * 0.5;

	lbl->mLeft = x;
}

label* baseMenu::createLabel(CBitmapFont* font, float centerx, float centery, std::string text, bool pressable)
{
	float w,h;
	font->getTextSize(text, &w, &h);

	float width = w / (float)mWidth;
	float height = h / (float)mHeight;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	label* b = new label(x, y, text.c_str());
	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	if (pressable)
		b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	else
		b->setDownTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);

	b->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);

	b->mFont = font;
	engine::getInstance()->mGuiManager->addComponent(b);

	return b;
}

image* baseMenu::createImage(float height, float aspect, float centerx, float centery, float depth, std::string fileName)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	image* b = new image(x, y, width , height, depth);
	b->setTextureName(0, fileName);
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

button* baseMenu::createButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	button* b = new button(x, y, width , height, depth, "");
	b->setTextureName(0, fileName);
	b->setDownTextureName(downFileName);
	//b->mDisabledTextureName = "assets/gui/images/buttondisable.png";

	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	b->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

tapButton* baseMenu::createTapButton(float height, float aspect, float centerx, float centery, float depth, std::string fileName, std::string downFileName)
{
	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	tapButton* b = new tapButton(x, y, width , height, depth, "");
	b->setTextureName(0, fileName);
	b->setDownTextureName(downFileName);
	//b->mDisabledTextureName = "assets/gui/images/buttondisable.png";

	b->setTextColor(mTextColor[0], mTextColor[1], mTextColor[2], mTextColor[3]);
	b->setDownTextColor(mDownTextColor[0], mDownTextColor[1], mDownTextColor[2], mDownTextColor[3]);
	b->setDisabledTextColor(mDisabledTextColor[0], mDisabledTextColor[1], mDisabledTextColor[2], mDisabledTextColor[3]);


	b->mFont = mFont;
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

button* baseMenu::createGameButton(float height, float aspect, float centerx, float centery, float depth)
{

	float width = ((height * (float)mHeight) * aspect) / (float)mWidth;

	float x = centerx - width * 0.5;
	float y = centery - height * 0.5;

	button* b = new button(x, y, width , height, depth, "");
	engine::getInstance()->mGuiManager->addComponent(b);


	return b;
}

void baseMenu::update()
{

}

void baseMenu::onScroll(float delta)
{
}

void baseMenu::updateData()
{

}
