#pragma once

namespace ns_gl {
	template<typename T>
	struct Vec2 {
		T _x;
		T _y;

		Vec2() : _x(-1), _y(-1) {}

		Vec2(T x, T y) : _x(x), _y(y) {}
	};

	using iVec2 = Vec2<int>;
	using fVec2 = Vec2<float>;

	using byte = unsigned char;
} // ns_gl