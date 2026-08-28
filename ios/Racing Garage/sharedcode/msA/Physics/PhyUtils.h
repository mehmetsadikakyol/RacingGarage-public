#pragma once

#include <vector>
#include "../util/mathutil.h"
#include "../Graphics/Model.h"
#include <PxPhysicsAPI.h>

using namespace physx;

static PxDefaultAllocator gDefaultAllocatorCallback;

#define SAMPLE_ALLOC(x)	gDefaultAllocatorCallback.allocate(x, 0, __FILE__, __LINE__)

class PhyUtils
{

	public:

		static matrix getMatrixTransform(PxTransform trans);

		static PxTransform getPhyTransform(matrix trans);
};





