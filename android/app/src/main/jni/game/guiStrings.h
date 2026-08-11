#pragma once

#include "../msA/Engine/engine.h"
#include <vector>


 

class guiStrings
{
	
public:

	static void init();

	static std::string getString(int index);
	
	static void setLang(int index);

	static void setLang(std::string lang);

	static int getCurrentLang();

	static int getLangIndex(std::string lang);

	static std::string getLang();


private:
	




};
