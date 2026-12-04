#pragma once

#include "gl_math.hpp"

namespace ns_gl {

struct RGBA {
	byte _b;
	byte _g;
	byte _r;
	byte _a;

	RGBA(byte r = 255, byte g = 255, byte b = 255, byte a = 255) : _b(b), _g(g), _r(r), _a(a) {}
};

struct Point {
	int _x;
	int _y;
	RGBA _color;
	FVec2 _uv;

	Point(int x = 0, int y = 0, RGBA color = RGBA(0, 0, 0, 0), FVec2 uv = FVec2(0.f, 0.f)) : 
	_x(x), _y(y), _color(color), _uv(uv) {}
};

class Canvas
{
public:
	Canvas(int w, int h, RGBA* buff);

	void drawPoint(int x, int y, const RGBA &rgb);
	void drawLine(int x0, int y0, int x1, int y1, const RGBA &rgb);
	void drawLine(IVec2 pt1, IVec2 pt2, RGBA rgba);
	void clear();

private:
	int _w;
	int _h;
	RGBA* _buff;
};

} // ns_gl
