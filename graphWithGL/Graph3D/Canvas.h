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

class Canvas
{
public:
	Canvas(int w, int h, RGBA* buff);

	void drawPoint(int x, int y, const RGBA &rgb);
	void drawLine(int x0, int y0, int x1, int y1, const RGBA &rgb);
	void drawLine(iVec2 pt1, iVec2 pt2, RGBA rgba);
	void clear();

private:
	int _w;
	int _h;
	RGBA* _buff;
};

} // ns_gl
