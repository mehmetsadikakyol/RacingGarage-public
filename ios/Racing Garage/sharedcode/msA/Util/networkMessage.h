#pragma once

#include <string>

class networkMessage
{
public:
	networkMessage();

	int getMessageHeader(unsigned char* data);

	virtual void deserialize(unsigned char* data) = 0;

	virtual unsigned char* serialize() = 0;

	int mMessageType;

	std::string mPlayerNetworkId;	
};

