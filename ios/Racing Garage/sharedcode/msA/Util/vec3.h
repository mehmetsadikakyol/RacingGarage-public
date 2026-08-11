#pragma once
 

#include <math.h>

class vec3{

public:
	vec3();
	
	vec3(const vec3 & src) { x = src.x; y = src.y; z = src.z;}
		
	vec3(float a, float b, float c);
	
	void set(float a, float b, float c);

	void reverse();
	
	float x, y, z;
	
	/** Binary vector add. */
	const vec3 operator + (const vec3& rhs) const;
	
	/** Binary vector subtract. */
	const vec3 operator - (const vec3& rhs) const;
	
	/** Dot product. */
	float operator * (const vec3& rhs) const;
	
	/** Cross product. */
	const vec3 operator ^ (const vec3& rhs) const;
	
	/** Multiply by scalar. */
	const vec3 operator * (float rhs) const;
	
	/** Divide by scalar. */
	const vec3 operator / (float rhs) const;
	
	/** Length of the vector = sqrt( vec . vec ) */
	float length() const;


	/** Normalize the vector so that it has length unity.
	* Returns the previous length of the vector.
	*/
	float normalize();
};
