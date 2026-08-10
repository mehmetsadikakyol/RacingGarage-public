
#include "carPooler.h"
#include "UltimateRaceApp.h"

carPooler::carPooler()
{

	mPoolingTrackOffset = 40;
	
	reset();
}

void carPooler::reset()
{
	mTime = 0.0f;

	mRemainingTimeToPool = 0.0f;
}

void carPooler::update(float deltaTime)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);
	int userTrackIndex = app->mUserCar->mPreviousTrackIndex;
	
	if (app->mPaused || app->mPhyPaused)
		return;	

	mTime += deltaTime;


	if (mTime < 4)	
		return;

	/*if ((userTrackIndex % app->mGameModeManager->mLapTrackCount) >= app->mGameModeManager->mLapTrackCount - 5)
		return;
		*/


#ifdef TEST_SIGNLE_AI
	userTrackIndex = app->mAIRaceCars[0]->mPreviousTrackIndex;
#endif

	// gereksiz araclari kaldir
	for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
	{
		if (app->mAITrafficCars[i]->mAddedToScene)
		{
			// delete from back
			if (userTrackIndex > app->mAITrafficCars[i]->mPreviousTrackIndex + (mPoolingTrackOffset / 30))
			{
				app->mAITrafficCars[i]->mAddedToScene = false;
				app->mAITrafficCars[i]->getVehicle()->mPhyDisabledTime = 1000.0f;
			}

			// delete from front
			if (userTrackIndex < app->mAITrafficCars[i]->mPreviousTrackIndex - ((float)mPoolingTrackOffset * 1.5)) // cok dusuk ihtimal
			{
				app->mAITrafficCars[i]->mAddedToScene = false;
				app->mAITrafficCars[i]->getVehicle()->mPhyDisabledTime = 1000.0f;
			}

		}
	}


	

	mRemainingTimeToPool -= deltaTime;

	if (mRemainingTimeToPool < 0.0)
	{	
		// TODO try all lanes

		int lane = rand() % 5;
		int desiredLane;
		bool reverse = false;
		if (lane == 0)
		{
			desiredLane = -2;
			reverse = true;
		}
		if (lane == 1 || lane == 4)
		{
			desiredLane = -1;
			reverse = true;
		}
		if (lane == 2)
		{
			desiredLane = 1;						
		}
		if (lane == 3)
		{
			desiredLane = 2;					
		}

		
		matrix mat = getPoolTransform(userTrackIndex + mPoolingTrackOffset, 0.5, desiredLane, reverse);
					
		bool collided = false;
		for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
		{
			if (app->mAITrafficCars[i]->mAddedToScene)
			{
				matrix mat2 = app->mAITrafficCars[i]->getVehicle()->mActorTransform;
				vec3 pos1(mat.m[12], mat.m[13], mat.m[14]);
				vec3 pos2(mat2.m[12], mat2.m[13], mat2.m[14]);

				vec3 dif = pos2 -pos1;
				float len = dif.length();
				if (len < 5.0f)
				{
					collided = true;
					break;
				}
			}
		}


		
		if (!collided)
		{
			for (int i=0 ; i < app->mNumberOfTrafficCars; i++)
			{
				if (!app->mAITrafficCars[i]->mAddedToScene)
				{
					app->mAITrafficCars[i]->getVehicle()->setTransform(mat);


					app->mAITrafficCars[i]->mPreviousTrackIndex = userTrackIndex + mPoolingTrackOffset;
					app->mAITrafficCars[i]->mDesiredLane = desiredLane;
					app->mAITrafficCars[i]->mReverseDirection = reverse;

					app->mAITrafficCars[i]->mAddedToScene = true;
					app->mAITrafficCars[i]->getVehicle()->mPhyDisabledTime = 0.0f;
					app->mAITrafficCars[i]->getVehicle()->setDirty();




	
					int in, r, g, b;
					in = rand() % 8;
					app->mCarColors->getTrafficColor(in, &r, &g, &b);

					vec4 c;
					c.x = (float)r / 16.0f;
					c.y = (float)g / 16.0f;
					c.z = (float)b / 16.0f;
					c.w = 0.4f;

					app->mAITrafficCars[i]->getCarGraphics()->mColor.set(c.x, c.y, c.z, c.w);
					app->mAITrafficCars[i]->mSelectorEnable = false;
					break;

				}
			}
		}

		float luck = rand() % 2000;

		mRemainingTimeToPool = luck / 1000.0f;
	}
}

matrix carPooler::getPoolTransform(int index, float ratio, int lane, bool reverseDirection)
{
	UltimateRaceApp* app = dynamic_cast<UltimateRaceApp*>(engine::getInstance()->mGame);

	float desiredOffset = ((float)(lane) - 0.5f);
	if (lane < 0)
		desiredOffset = ((float)(lane) + 0.5f);

	vec3 p;
	vec3 pnext;
	vec3 dir;
	vec3 side;
	TrackPoint next;
	TrackPoint tp;

	tp = app->mTerrain->getTrackPoint(index);
	next = app->mTerrain->getTrackPoint(index + 1);
	dir = tp.mDirection;
	side = tp.mSide;
	if (reverseDirection)
	{
		dir.reverse();
		//side.reverse();
		next = app->mTerrain->getTrackPoint(index - 1);
	}

	p = tp.mCoord + side * desiredOffset * app->mTerrain->mLaneWidth;
	pnext = next.mCoord + side * desiredOffset * app->mTerrain->mLaneWidth;

	vec3 finalpos = p + (pnext - p) * ratio;

	float angle = atan2(dir.x, dir.z);
	matrix mat;
	mat.rotateY(-angle);
	mat.m[12] = finalpos.x;
	mat.m[13] = finalpos.y + 0.02f;
	mat.m[14] = finalpos.z;

	return mat;
}
