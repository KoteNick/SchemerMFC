#pragma once

class Command
{
protected:
	Command* undo_com;
	Command() { undo_com = nullptr; };
public:
	~Command() {
		delete undo_com;
	};
	virtual void Execute() = 0;
	virtual void undo() { undo_com->Execute(); };
};

