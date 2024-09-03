#pragma once

class Color4
{
public:
	float r, g, b, a;

	Color4() {
		r = g = b = a = 0;
	}

	Color4(float r, float g, float b, float a = 255) {
		this->r = r;
		this->g = g;
		this->b = b;
		this->a = a;
	}


	Color4 operator+(const Color4& input) const {
		return Color4{ r + input.r, g + input.g, b + input.b,a + input.a };
	}

	Color4 operator-(const Color4& input) const {
		return Color4{ r - input.r, g - input.g, b - input.b,a - input.a };
	}

	Color4 operator/(float input) const {
		return Color4{ r / input, g / input, b / input,a / input };
	}

	Color4 operator*(float input) const {
		return Color4{ r * input, g * input, b * input,a * input };
	}

	Color4& operator-=(const Color4& v) {
		r -= v.r;
		g -= v.g;
		b -= v.b;
		a -= v.a;

		return *this;
	}

	Color4& operator+=(const Color4& v) {
		r += v.r;
		g += v.g;
		b += v.b;
		a += v.a;

		return *this;
	}

	Color4& operator/=(float input) {
		r /= input;
		g /= input;
		b /= input;
		a /= input;

		return *this;
	}

	Color4& operator*=(float input) {
		r *= input;
		g *= input;
		b *= input;
		a *= input;

		return *this;
	}

	bool operator==(const Color4& input) const {
		return r == input.r && g == input.g && b == input.b && a == input.a;
	}
};