#include "pch.h"
#include "Arrow.h"

void Line::drawline(CDC* p) {
	mount* se[] = { start, end };
	CPoint ps[] = { start->point, CPoint(start->point), CPoint(), CPoint(), CPoint(end->point), end->point };
	int i = 1;
	for (mount* m : se) {
		if (m->type == mount::top) ps[i].Offset(0, -15);
		else if (m->type == mount::bottom) ps[i].Offset(0, 15);
		else if (m->type == mount::left) ps[i].Offset(15, 0);
		else if (m->type == mount::right) ps[i].Offset(-15, 0);
		i = 4;
	}
	long mid_x = (ps[4].x - ps[1].x)/2;
	ps[2] = CPoint(ps[1].x+mid_x, ps[1].y);
	ps[3] = CPoint(ps[2].x, ps[4].y);
	p->Polyline(ps, 6);
}
void Line::draw(CDC* p) {
	drawline(p);
}

void Arrow::draw_head(CDC* pDC, mount* m)
{
	CPoint center = m->point;
	int size = 10;
	if (m->type == m->bottom) {
		CPoint points[] = {
			CPoint(center.x, center.y),          
			CPoint(center.x - size / 2, center.y + size), 
			CPoint(center.x + size / 2, center.y + size)
		};
		pDC->Polygon(points, 3);
	}
	else {
		CPoint points[] = {
			CPoint(center.x, center.y),
			CPoint(center.x - size / 2, center.y - size),
			CPoint(center.x + size / 2, center.y - size)
		};
		pDC->Polygon(points, 3);
	}
}

void Arrow::draw(CDC* p) {
	drawline(p);
	draw_head(p, end);
}

void DoubleArrow::draw(CDC* p)
{
	drawline(p);
	draw_head(p, start);
	draw_head(p, end);
}
