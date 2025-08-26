#pragma once
#include <vector>
#include "box.h"
#include "observer.h"
#include "pch.h"
#include "Arrow.h"

class choose_buffer : public Observer {
public:
	std::vector<box*> chosen;
	void Update() override;
	void unchoose();
};

class container
{
private:
	
public:
	std::vector<box*> boxes;
	std::vector<Line*> lines;
	std::vector<Command*> cbuf;
	choose_buffer chb;
	static container& instance() {
		static container _instance;
		return _instance;
	}
	box* find_box(CPoint point) {
		for (box* b : boxes) {
			if (b->within(point)) return b;
		}
		return nullptr;
	}
	void exec(Command* com) {
		com->Execute();
		if (cbuf.size() >= 20) cbuf.erase(cbuf.begin());
		cbuf.push_back(com);
	}
	void delete_line(box* b) {
		int i = 0;
		for (Line* l : lines) {
			if (l->boxes[0] == b || l->boxes[1] == b) {
				lines.erase(lines.begin() + i);
				delete l;
			}
			i++;
		}
	}
	__declspec (property(get = instance)) container& inst;
};

static container& con = container::instance();