#pragma once
#include "box.h"
#include "pch.h"

class Line
{
public:
	mount* start;
	mount* end;
	box* boxes[2];
	Line() {};
	Line(mount* start, mount* end) { this->start = start; this->end = end; };
	void drawline(CDC* p);
	virtual void draw(CDC* p);
};

class Arrow : public Line {
public:
	Arrow();
	Arrow(mount* start, mount* end) : Line(start, end) {};
	void draw_head(CDC* pDC, mount* m);
	void draw(CDC* p);
};

class DoubleArrow : public Arrow {
public:
	DoubleArrow();
	DoubleArrow(mount* start, mount* end) : Arrow(start, end) {};
	void draw(CDC* p);
};

class LineFactory {
public:
	static Line* produce(mount* start, mount* end, char type = 'l') {
		if (type == 'l') return new Line(start, end);
		else if (type == 'a') return new Arrow(start, end);
		else if (type == 'd') return new DoubleArrow(start, end);
	}
};