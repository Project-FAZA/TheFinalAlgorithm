#pragma once
#include <vector>
#include "../States/State.h"

class SettingsStack
{
private:
	std::vector<State*> data;

public:
	SettingsStack() {}

	void Push(State* st)
	{
		if (!st) return;

		data.push_back(st);
	}

	void Pop()
	{
		if (data.empty()) return;

		delete data.back();

		data.pop_back();
	}

	State* Peek() const
	{
		if (data.empty())
			return nullptr;

		return data.back();
	}

	bool Empty() { return data.empty(); }
};