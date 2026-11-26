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