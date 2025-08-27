#pragma once
#include <vector>
#include <list>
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
	container() {
		cbuf.insert(cbuf.begin(), nullptr);
	}
	Command* last_redone = nullptr;
public:
	std::vector<box*> boxes;
	std::vector<Line*> lines;
	std::list<Command*> cbuf;
	std::list<Command*>::iterator current_command;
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
		if (cbuf.size() >= 20) cbuf.erase(cbuf.begin()++);
		if (cbuf.size() > 1) {
			if (current_command != --cbuf.end()) {
				while (current_command != --cbuf.end()) {
					delete cbuf.back();
					cbuf.pop_back();
				}
			}
		}	
		cbuf.push_back(com);
		current_command = --cbuf.end();
	}
	void undo() {
		if (cbuf.size() > 1 && current_command != cbuf.begin()) {
			(*current_command)->undo();
			last_redone = nullptr;
			--current_command;
		}
	}
	void redo() {
		if (cbuf.size() > 1) {
			if (current_command != --cbuf.end()) ++current_command;
			if (last_redone != *current_command)
				(*current_command)->Execute();
			last_redone = *current_command;
		}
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