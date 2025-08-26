#pragma once
#include "box.h"
#include "pch.h"
#include "Command.h"
#include "container.h"
#include "Arrow.h"

class BoxChangeCommand : public Command {
public:
	box* b;
	COLORREF color;
	CString text;
	BoxChangeCommand(box* b, COLORREF color, CString text, bool undo_b = true) {
		this->b = b;
		this->color = color;
		this->text = text;
		if (undo_b)
			undo_com = new BoxChangeCommand(b, b->color, b->text, false);
	}
	void Execute() {
		b->text = this->text;
		b->color = this->color;
	}
};

class BoxRemoveCommand : public Command {
public:
	box* b;
	BoxRemoveCommand(box* b) {
		this->b = b;
	}
	void Execute() {
		for (int i = 0; i < con.boxes.size(); i++) {
			if (con.boxes[i] == b) {
				con.boxes.erase(con.boxes.begin() + i);
			}
		}
	}
};

class BoxCreateCommand : public Command {
public:
	CPoint point;
	COLORREF color;
	CString text;
	BoxCreateCommand(CPoint point, COLORREF color, CString text) {
		this->point = point;
		this->color = color;
		this->text = text;
	}
	void Execute() {
		con.boxes.push_back(new box(point, this->color, this->text));
		undo_com = new BoxRemoveCommand(con.boxes.back());
	}
};

class BoxMoveCommand : public Command {
public:
	CPoint point;
	box* b;
	BoxMoveCommand(CPoint new_origin, box* box, bool undo_b = true) : point(new_origin), b(box) {
		if (undo_b)
			undo_com = new BoxMoveCommand(b->origin, box, false);
	};
	void Execute() {
		b->move(point);
	}
};

class LineDeleteCommand : public Command {
public:
	Line* l;
	LineDeleteCommand(Line* l) : l(l) {};
	void Execute() {
		con.delete_line(l->boxes[0]);
		con.delete_line(l->boxes[1]);
	}
};

class LineCreateCommand : public Command {
public:
	box* a;
	box* b;
	char type;
	LineCreateCommand(box* a, box* b, char type = 'd') : a(a), b(b), type(type) {};
	void Execute() {
		Line* l = LineFactory::produce(&a->bottom, &b->top, type);
		l->boxes[0] = a; l->boxes[1] = b;
		undo_com = new LineDeleteCommand(l);
		con.lines.push_back(l);
	}
};

/*class BoxRelativeMoveCommand : public Command {
public:
	CPoint vector;
	box* b;
	BoxRelativeMoveCommand(CPoint change, box* box, bool undo_b = true) : vector(change), b(box) {
		if (undo_b) {
			CPoint anti(-vector.x, -vector.y);
			undo_com = new BoxMoveCommand(anti, box, false);
		}
			
	};
	void Execute() {
		b->origin = vector;
		b->update_points();
	}
};*/