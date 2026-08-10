#pragma once

#include "../../msA/Engine/engine.h"
#include "aiCar.h"



class trafficCar : public aiCar
{
	
public:

	 
	trafficCar();

	virtual void update(float dt);

	virtual void load(int carIndex, vec4 color);
	
	virtual void poolerUpdate(float dt);

	bool mAddedToScene;

	
private:



};
