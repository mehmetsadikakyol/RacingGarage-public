#pragma once

#include "../msA/Engine/engine.h"
#include "../msA/Graphics/ext/BitmapFontClass.h"
#include "../msA/Graphics/uniform.h"
#include "../msA/Graphics/emitter.h"
#include "menu/baseMenu.h"
#include "menu/mainMenu.h"
#include "menu/gameMenu.h"
#include "menu/garageMenu.h"
#include "menu/playMenu.h"
#include "menu/profileMenu.h"
#include "menu/snapShotMenu.h"
#include "menu/purchaseMenu.h"
#include "menu/UpgradeMenu.h"
#include "menu/gameEndMenu.h"
#include "menu/careermenu.h"
#include "menu/onlinemenu.h"
#include "menu/achivementCompletedMenu.h"
#include "menu/onlineErrorMenu.h"
#include "menu/customRaceMenu.h"
#include "menu/dayBonusMenu.h"





class gui 
{
	
public:

	enum MenuEnum
		{
				MainMenu				= 0,
				GameMenu				= 1,
				GarageMenu				= 2,
				PlayMenu				= 3,
				ProfileMenu				= 4,				
				SnapShotMenu			= 5,
				PurchaseMenu			= 6,
				UpgradeMenu				= 7,
				GameEndMenu				= 8,
				CareerMenu				= 9,
				OnlineMenu				= 10,
				AchivementCompletedMenu = 11,
				OnlineErrorMenu			= 12,
				CustomRaceMenu			= 13,
				DayBonusMenu			= 14,
				MENU_COUNT				= 15,

		};
	 
	gui();

	void update();
	
	void createGui(int w, int h);

	void onSurfaceCreated();

	void onSurfaceChanged(int w, int h);

	void enableMenu();

	void disableMenu();

	void setMenu(MenuEnum menu);

	baseMenu* getMenu(MenuEnum menu);

	void changeLang(std::string lang);

	void render();

	void backPressed();

	void onScroll(float delta);

	void updateData();

private:
	

	bool mEnabled;
	bool mSurfaceCreated;

	int mWidth;
	int mHeight;

	int mChoosenFontSize;
	int mSmallFontSize;
	int mBigFontSize;


	uniform* uGlowColor;
	uniform* uOpenLampColor;
	uniform* uEyePosUniformMetalic;
	uniform* uSpecular;
	uniform* uLVPMatrix;
	uniform* uEyePosUniformMetalicRecShd;
	uniform* uSpecularLightDirRecShd;


	emitter* createSparkEmitter();

public:

	emitter* sparkEmitter;

	model* menuModel;	
	model* menuModelDoor;
	model* menuModelLampsGlow;
	model* menuModelZemin;
	model* menuModelMetal;
	model* menuModelTop;

	baseMenu* mCurrentMenu;

	baseMenu* menuList[MENU_COUNT];

	CBitmapFont* mNormalFont;
	CBitmapFont* mSmallFont;
	CBitmapFont* mBigFont;

	float mNormalFontScale;
	float mBigFontScale;

};
