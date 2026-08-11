#pragma once

#include "../../msA/Engine/engine.h"
#include "../../msA/Graphics/dynamicModelBasement.h"
#include "car.h"




class userCar : public car
{
	
public:

	 
	userCar();

	virtual void update(float dt);

	virtual void load(int carIndex);
	
	virtual void poolerUpdate(float dt);

	bool nextCar();

	bool previousCar();

	void firstCar();

	float mMenuAngle;

	float calculateEnginePitch();

	float mMenuAngleSpeed;

	void setColor(int R, int G, int B);

	void getColor(int *R, int *G, int *B);

	void getDrivingAttributes();

	bool mOnWrongWay;

	void renderAsphaltEffect();

	dynamicModelBasement* mWheelAsphaltEffect;

	asphaltEffect mAspEffects[2];

	bool dirty;

	float mDataSendPeriod;

private:

	int mBadLaneCounter;
	float mReverseDirectionTimer;
	int mPreviousStatus;

	int mR;
	int mG;
	int mB;

	bool mPreTouchedVehicle;
	bool mPreTouchedSides;

	float mBrakeTimer;





};
