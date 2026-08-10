#pragma once

#include "../../msA/Engine/engine.h"
#include "car.h"



class aiCar : public car
{
	
public:

	 
	aiCar();

	virtual void update(float dt) = 0;

	virtual void poolerUpdate(float dt) = 0;

	virtual void load(int carIndex, vec4 color) = 0;

	void calculateStear();

	void calculateSpeed();

	bool mReverseDirection;


protected:

	float mDesicionPeriod;

	float mSteer;

	

	vec3 mTargetTrackPoint;
	
	bool mCanChangeLine;

	bool mCantChangeLine;

	bool mCriticalSlowDown;

	


};


