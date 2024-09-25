#pragma once
#include <cmath>

class Vector2
{
public:
	float x, y;

	inline Vector2()
	{
		x = y = 0.0f;
	}

	inline Vector2(float _x, float _y)
	{
		x = _x; y = _y;
	}

	inline Vector2 operator+(float v) const
	{
		return Vector2(x + v, y + v);
	}

	float distance(Vector2 b) const
	{
		return sqrtf(powf(b.x - x, 2) + powf(b.y - y, 2));
	}

	inline Vector2 operator-(float v) const
	{
		return Vector2(x - v, y - v);
	}

	inline Vector2& operator+=(float v)
	{
		x += v; y += v; return *this;
	}

	inline Vector2& operator*=(float v)
	{
		x *= v; y *= v; return *this;
	}

	inline Vector2& operator/=(float v)
	{
		x /= v; y /= v; return *this;
	}

	inline Vector2 operator-(const Vector2& v) const
	{
		return Vector2(x - v.x, y - v.y);
	}

	inline Vector2 operator+(const Vector2& v) const
	{
		return Vector2(x + v.x, y + v.y);
	}

	inline Vector2& operator+=(const Vector2& v)
	{
		x += v.x; y += v.y; return *this;
	}

	inline Vector2& operator-=(const Vector2& v)
	{
		x -= v.x; y -= v.y; return *this;
	}

	inline Vector2 operator/(float v) const
	{
		return Vector2(x / v, y / v);
	}

	inline Vector2 operator*(float v) const
	{
		return Vector2(x * v, y * v);
	}

	inline Vector2 operator/(const Vector2& v) const
	{
		return Vector2(x / v.x, y / v.y);
	}

	inline bool zero() const
	{
		return x == 0.f && y == 0.f;
	}

	bool Near(const Vector2& other, const float radius) const
	{
		const float dx = other.x - this->x;
		const float dy = other.y - this->y;

		const float sqr_distance = dx * dx + dy * dy;

		const float sqr_radius = radius * radius;

		return sqr_distance <= sqr_radius;
	}

	Vector2 normalize()
	{
		if (x > 89.f)
			x -= 180.f;
		else if (x < -89.f)
			x += 180.f;
		while (y < -180.0f)
			y += 360.0f;
		while (y > 180.0f)
			y -= 360.0f;
		return *this;
	}
};

class Vector3
{
public:
	float x, y, z;

	float length_sqr() const
	{
		return (x * x) + (y * y) + (z * z);
	}

	float length() const
	{
		return (float)sqrt(length_sqr());
	}

	bool Near(const Vector3& other, const float radius) const
	{
		const float dx = other.x - this->x;
		const float dy = other.y - this->y;
		const float dz = other.z - this->z;

		const float sqr_distance = dx * dx + dy * dy + dz * dz;

		const float sqr_radius = radius * radius;

		return sqr_distance <= sqr_radius;
	}

	inline Vector3()
	{
		x = y = z = 0.0f;
	}

	inline Vector3(float X, float Y, float Z)
	{
		x = X; y = Y; z = Z;
	}

	inline float operator[](int i) const
	{
		return ((float*)this)[i];
	}

	inline Vector3& operator+=(float v)
	{
		x += v; y += v; z += v;
		return *this;
	}

	inline Vector3& operator-=(float v)
	{
		x -= v; y -= v; z -= v;
		return *this;
	}

	inline bool operator==(const Vector3& other) const { return x == other.x && y == other.y && z == other.z; }

	inline bool operator!=(const Vector3& other) const { return x != other.x || y != other.y || z != other.z; }

	inline Vector3& operator-=(const Vector3& v)
	{
		x -= v.x; y -= v.y; z -= v.z;
		return *this;
	}

	inline Vector3 operator*(float v) const
	{
		return Vector3(x * v, y * v, z * v);
	}

	inline Vector3 operator/(float v) const
	{
		return { x / v, y / v, z / v };
	}

	inline Vector3 operator*(const Vector3& V) const
	{
		return { x * V.x, y * V.y, z * V.z };
	}

	inline Vector3 operator/(const Vector3& V) const
	{
		return { x / V.x, y / V.y, z / V.z };
	}

	inline Vector3& operator+=(const Vector3& v)
	{
		x += v.x; y += v.y; z += v.z;
		return *this;
	}

	inline Vector3 operator-(const Vector3& v) const
	{
		return { x - v.x, y - v.y, z - v.z };
	}

	inline Vector3 operator+(const Vector3& v) const
	{
		return { x + v.x, y + v.y, z + v.z };
	}

	inline Vector3& operator/=(float v)
	{
		x /= v; y /= v; z /= v;
		return *this;
	}

	inline bool Zero()
	{
		return x == 0 && y == 0 && z == 0;
	}

	inline float Dot(Vector3 v)
	{
		return x * v.x + y * v.y + z * v.z;
	}

	inline float Length()
	{
		return sqrtf(x * x + y * y + z * z);
	}
	auto empty() -> bool { return x == 0 && y == 0 && z == 0; }
	inline float Distance(const Vector3& Other) const
	{
		const Vector3& a = *this;

		float dx = (a.x - Other.x);
		float dy = (a.y - Other.y);
		float dz = (a.z - Other.z);

		return sqrtf((dx * dx) + (dy * dy) + (dz * dz));
	}

	inline Vector3 Normalize()
	{
		Vector3 vector;
		float length = this->Length();

		if (length != 0)
		{
			vector.x = x / length;
			vector.y = y / length;
			vector.z = z / length;
		}
		else
		{
			vector.x = 0.0f, vector.y = 0.0f, vector.z = 1.0f;
		}

		return vector;
	}
};

class Square2 {
public:
	Vector2 pos, size;

	Square2()
	{
		this->pos = {0, 0};
		this->size = {50, 50};
	}

	Square2(Vector2 pos_, Vector2 size_): pos(), size()
	{
		this->pos = pos_;
		this->size = size_;
	}

	Vector2 middle() {
		return { this->pos.x + (this->size.x / 2) , this->pos.y + (this->size.y / 2) };
	}
	Vector2 rb_corner() {
		return { this->pos.x + this->size.x , this->pos.y + this->size.y };
	}
};