#include "vec3.h"


vec3::vec3()
{
	x = 0.0f;
	y = 0.0f;
	z = 0.0f;
}

vec3::vec3(float a, float b, float c)
{
	x = a;
	y = b;
	z = c;
}

void vec3::set(float a, float b, float c)
{
	x = a;
	y = b;
	z = c;
}

void vec3::reverse()
{
	x = -x;
	y = -y;
	z = -z;
}

/** Binary vector add. */
const vec3 vec3::operator + (const vec3& rhs) const
{
	return vec3(x + rhs.x, y + rhs.y, z + rhs.z);
}

/** Binary vector subtract. */
const vec3 vec3::operator - (const vec3& rhs) const
{
	return vec3(x - rhs.x, y - rhs.y, z - rhs.z);
}

/** Dot product. */
float vec3::operator * (const vec3& rhs) const
{
	return x*rhs.x+ y*rhs.y+ z*rhs.z;
}

/** Cross product. */
const vec3 vec3::operator ^ (const vec3& rhs) const
{
	return vec3(
		y*rhs.z - z*rhs.y,
		z*rhs.x - x*rhs.z ,
		x*rhs.y - y*rhs.x);
}

/** Multiply by scalar. */
const vec3 vec3::operator * (float rhs) const
{
	return vec3(x*rhs, y*rhs, z*rhs);
}


/** Divide by scalar. */
const vec3 vec3::operator / (float rhs) const
{
	return vec3(x/rhs, y/rhs, z/rhs);
}



/** Length of the vector = sqrt( vec . vec ) */
float vec3::length() const
{
	return sqrtf( x*x + y*y + z*z );
}


/** Normalize the vector so that it has length unity.
* Returns the previous length of the vector.
*/
float vec3::normalize()
{
	float norm = vec3::length();
	if (norm>0.0)
	{
		float inv = 1.0f/norm;
		x *= inv;
		y *= inv;
		z *= inv;
	}                
	return( norm );
}
