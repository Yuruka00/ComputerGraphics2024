#pragma once

class Vector2
{
public:
	Vector2() {};
	Vector2(float _x, float _y) : x(_x), y(_y) {};

	float x = 0.f;
	float y = 0.f;
};


class Vector3
{
public:
	Vector3() {};
	Vector3(float _x, float _y, float _z) : x(_x), y(_y), z(_z) {};

	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float norm();
	Vector3 normalized();


	void operator+=(Vector3 other);
	void operator-=(Vector3 other);
	Vector3 operator+(Vector3 other);
	Vector3 operator-(Vector3 other);
	Vector3 operator*(float scalar);
	Vector3 operator/(float scalar);

	Vector3 operator-();
};

float Vector3::norm()
{
	return sqrt(x * x + y * y + z * z);
}
Vector3 Vector3::normalized()
{
	float vNorm = norm();
	if (vNorm < 1e-6)
		return Vector3();
	return Vector3(x / vNorm, y / vNorm, z / vNorm);
}

void Vector3::operator+=(Vector3 other)
{
	x += other.x;
	y += other.y;
	z += other.z;
}

void Vector3::operator-=(Vector3 other)
{
	x -= other.x;
	y -= other.y;
	z -= other.z;
}

Vector3 Vector3::operator+(Vector3 other)
{
	Vector3 result = Vector3(x + other.x, y + other.y, z + other.z);
	return result;
}

Vector3 Vector3::operator-(Vector3 other)
{
	Vector3 result = Vector3(x - other.x, y - other.y, z - other.z);
	return result;
}

Vector3 Vector3::operator*(float scalar)
{
	Vector3 result = Vector3(x * scalar, y * scalar, z * scalar);
	return result;
}
Vector3 Vector3::operator/(float scalar)
{
	Vector3 result = Vector3(x / scalar, y / scalar, z / scalar);
	return result;
}

Vector3 Vector3::operator-()
{
	Vector3 result = Vector3(-x, -y, -z);
	return result;
}






class Vector4
{
public:
	Vector4() {};
	Vector4(float _x, float _y, float _z, float _w) : x(_x), y(_y), z(_z), w(_w) {};

	float x = 0.f;
	float y = 0.f;
	float z = 0.f;
	float w = 1.f;
};