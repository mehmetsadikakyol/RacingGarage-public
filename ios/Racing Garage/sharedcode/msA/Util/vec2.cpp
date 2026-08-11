#include "vec2.h"


vec2::vec2()
{
	x = 0.0f;
	y = 0.0f;
}

vec2::vec2(float a, float b)
{
	x = a;
	y = b;
}

void vec2::set(float a, float b)
{
	x = a;
	y = b;
}


ivec2::ivec2()
{
	x = 0;
	y = 0;
}

ivec2::ivec2(int a, int b)
{
	x = a;
	y = b;
}

void ivec2::set(int a, int b)
{
	x = a;
	y = b;
}
