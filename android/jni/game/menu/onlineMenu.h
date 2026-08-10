#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/ext/BitmapFontClass.h"
#include "baseMenu.h"
#include "../gameLevel.h"




class onlineMenu : public baseMenu
{
	
public:

	 
	onlineMenu(int w, int h);

	
	virtual void enable();

	virtual void disable();

	virtual void createComponents();

	virtual void onLanguageChanged();

	virtual void back();

	virtual void update();

private:
	




public:


	button* buttonBack;

	button* buttonAutoMatch;

	button* buttonInviteFriends;
    
    button* buttonStart;

	button* buttonShowInitations;

	button* buttonPreviousMode;

	button* buttonNextMode;

	label* labelMode;

	label* labelRacers;

	label* labelPrize;
	
	image* imageInvites;

	int mOnlineInvites;

	image* imageMedal;

	OnlineChallengeType mCurrentMode;


};
