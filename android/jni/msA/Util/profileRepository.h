#pragma once

#include <string>

class profileRepository
{
	
public:
	
	static void setCountryCode(std::string val);

	static std::string getCountryCode();

	static void setMobileId(std::string val);

	static std::string getMobileId();

	static void setSavePath(std::string val);

	static std::string getSavePath();

	static void setMarketReady(int val);

	static int getMarketReady();

	static void setAdd1Ready(int val);

	static int getAdd1Ready();

	static void setAdd2Ready(int val);

	static int getAdd2Ready();

	static void setAdd3Ready(int val);

	static int getAdd3Ready();

};
 
