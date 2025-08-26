#include "pch.h"
#include "container.h"

void choose_buffer::Update() {
	chosen.clear();
	for (box* b : con.boxes) {
		if (b->chosen) chosen.push_back(b);
	}
}
void choose_buffer::unchoose() {
	for (box* b : con.boxes) {
		b->unchoose();
	}
	chosen.clear();
}