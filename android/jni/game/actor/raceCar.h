#pragma once

#include "../../msA/Engine/engine.h"
#include "aiCar.h"



class raceCar : public aiCar
{
	
public:

	 
	raceCar();

	virtual void update(float dt);

	virtual void load(int carIndex, vec4 color);
	
	virtual void poolerUpdate(float dt);

	float mReverseDirectionTimer;
	
private:



};
