#include "networkMessage.h"

networkMessage::networkMessage()
{      
	mMessageType = 0;
	mPlayerNetworkId = "null";
}

int networkMessage::getMessageHeader(unsigned char* data)
{
	int z = (data[0] << 24) + (data[1] << 16) + (data[2] << 8) + data[3];
	return z;
}
