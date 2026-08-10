#pragma once

#include "../msA/Engine/engine.h"
#include <vector>


 

class carPooler
{
	
public:

	carPooler();
	
	void update(float deltaTime);

	void reset();

	matrix getPoolTransform(int index, float ratio, int lane, bool reverseDirection);

private:
	
	float mTime;

	int mPoolingTrackOffset;
	
	float mRemainingTimeToPool;


};
