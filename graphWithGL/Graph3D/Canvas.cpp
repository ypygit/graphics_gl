#include "Canvas.h"
#include <string>
#include <cstdlib>

using namespace ns_gl;

Canvas::Canvas(int w, int h, RGBA* buff)
{
	if (w <= 0 || h <= 0) {
		_w = _h = -1;
		_buff = nullptr;
	} else {
		_w = w;
		_h = h;
		_buff = buff;
	}
}

void Canvas::drawPoint(int x, int y, const RGBA& rgb)
{
	if ((x < 0 || x >= _w) ||
		(y < 0 || y >= _h)) {
		return;
	}

	_buff[y * _w + x] = rgb;
}

void Canvas::drawLine(int x0, int y0, int x1, int y1, const RGBA& rgb)
{
	// DDA 算法：算出总步数，然后每走一步 x、y 各累加一小段
	int dx = x1 - x0;
	int dy = y1 - y0;
	int steps = abs(dx) > abs(dy) ? abs(dx) : abs(dy);  // 步数取较大的那个跨度

	if (steps == 0) {           // 起点终点相同，退化成一个点
		drawPoint(x0, y0, rgb);
		return;
	}

	float xStep = (float)dx / steps;  // 每一步 x 走多少
	float yStep = (float)dy / steps;  // 每一步 y 走多少

	float x = (float)x0;
	float y = (float)y0;
	for (int i = 0; i <= steps; ++i) {
		drawPoint((int)(x + 0.5f), (int)(y + 0.5f), rgb);  // +0.5 四舍五入
		x += xStep;
		y += yStep;
	}
}

void Canvas::clear()
{
	memset(_buff, 0, _w * _h * sizeof(RGBA));
}

void Canvas::drawLine(iVec2 pt1, iVec2 pt2, RGBA rgba)
{
	// [0]
	int deltaX = std::abs(pt2._x - pt1._x);
	int deltaY = std::abs(pt2._y - pt1._y);

	// [1]
	int curX = pt1._x, curY = pt1._y;

	// [2]
	int stepX = 0, stepY = 0;
	stepX = pt1._x < pt2._x ? 1 : -1;
	stepY = pt1._y < pt2._y ? 1 : -1;

	// [3]
	int allStep = deltaX;
	bool isXdict = true;
	if (deltaX < deltaY) {
		allStep = deltaY;
		isXdict = false;
		
		int tmp = 0;
		tmp = deltaX;
		deltaX = deltaY;
		deltaY = tmp;
	}

	int P = deltaY * 2 - deltaX;
	for (int i = 0; i < allStep; ++i) {

		if (P >= 0) {
			if (isXdict) {
				curY += stepY;
			} else {
				curX += stepX;
			}

			P -= 2 * deltaX;
		}

		drawPoint(curX, curY, RGBA(0, 255, 0));

		if (isXdict) {
			curX += stepX;
		}
		else {
			curY += stepY;
		}
		P += 2 * deltaY;
	}
}