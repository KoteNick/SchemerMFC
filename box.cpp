#include "pch.h"
#include "box.h"

box::box() {

}

box::box(CPoint origin, COLORREF color, CString text) {
	this->origin = origin;
	this->color = color;
	this->text = text;
	rect = new CRect();
	buffer = nullptr;
	top.type = mount::top;
	bottom.type = mount::bottom;
	left.type = mount::left;
	right.type = mount::right;
	this->move(origin);
}

box::~box() {
}

bool box::within(CPoint point) {
	//CString str;
	//str.Format(L"%i %i\n %i - %i, %i - %i \n\n", point.x, point.y, rect->BottomRight().x, rect->BottomRight().y, rect->TopLeft().x, rect->TopLeft().y);
	//OutputDebugString(str);
	return rect->PtInRect(point);
}

void box::draw(CDC* pDoc) {
	size = CMFCAppView::GetMultilineTextExtent(pDoc, text);
	rect->BottomRight() = CPoint(origin.x + size.cx, origin.y + size.cy);
	rect->TopLeft() = CPoint(origin.x, origin.y);
	rect->InflateRect(10, 10);
	CRect rect2 = rect;
	rect2.InflateRect(1, 1);
	CBrush brush;
	brush.CreateSolidBrush(color);
	if (!chosen) {
		pDoc->Rectangle(rect2);
	}
	else {
		rect2.InflateRect(2, 2);
		CBrush brush2;
		brush2.CreateSolidBrush(RGB(255, 0, 0));
		pDoc->FillRect(rect2, &brush2);
	}
	pDoc->FillRect(rect, &brush);
	pDoc->SetBkColor(color);
	pDoc->DrawText(text, rect, (DT_CENTER|DT_WORDBREAK|DT_VCENTER));
	update_points();
}

void box::choose(Observer* buf)
{
	if (!chosen) {
		chosen = true;
		buffer = buf;
		buffer->Update();
	}
}

void box::unchoose()
{
	buffer = nullptr;
	chosen = false;
}

void box::update_points()
{
	top.point = CPoint(rect->CenterPoint().x, rect->top);
	bottom.point = CPoint(rect->CenterPoint().x, rect->bottom);
	left.point = CPoint(rect->left, rect->CenterPoint().y);
	right.point = CPoint(rect->right, rect->CenterPoint().y);
}

void box::move(CPoint new_origin)
{
	origin.x = new_origin.x-(new_origin.x% precision);
	origin.y = new_origin.y-(new_origin.y% precision);
	update_points();
}

void box::notify() {
	buffer->Update();
}