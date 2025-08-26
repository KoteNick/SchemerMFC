#pragma once
#include "MFCAppDoc.h"
#include "MFCAppView.h"
#include "observer.h"
#include "Command.h"

class mount { //decorator for CPoint
public:
	static enum mount_type
	{
		top,
		bottom,
		left,
		right
	};
	CPoint point;
	mount_type type;
	mount() {};
	mount(CPoint point, mount_type type) {
		this->point = point;
		this->type = type;
	}
	void draw(CDC* pDc) {
		CRect rect(point, CSize(1, 1));
		rect.InflateRect(2, 2);
		pDc->Rectangle(rect);
	}
};

class box
{
	CSize size;
	CRect* rect;
	Observer* buffer;
	static const short precision = 15;
public:
	mount top, bottom, right, left;
	bool chosen;
	COLORREF color;
	CString text;
	CPoint origin;
	box();
	box(CPoint origin, COLORREF color, CString text);
	~box();
	bool within(CPoint point);
	void draw(CDC* pDoc);
	void choose(Observer* buf);
	void notify();
	void unchoose();
	void update_points();
	void move(CPoint new_origin);
};