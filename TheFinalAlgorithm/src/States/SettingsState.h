#pragma once

#include <vector>
#include <iostream>
#include <string>
#include "./State.h"
#include "../Globals.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include "../DataStructures/SettingsStack.h"

class SettingsState : public State
{
private:
	SettingsStack st;
	std::vector<std::string> rootOpts = { "Preferences", "Video", "Audio", "Back" };

	// Selection variables - shared with all sub-states
	int selected = 0;
	float selectorY = 0;
	float spacing = 100;
	float totalHeight = (float)rootOpts.size() * spacing;
	float startY = (GlobalSettings::GetScreenHeight() / 2.0f) - (totalHeight / 2) + 100;

	// X-position variables to replace magic numbers
	float selectorX = GlobalSettings::GetScreenWidth() / 2.0f - 600.0f;  // Selector ">" position
	float optionsX = GlobalSettings::GetScreenWidth() / 2.0f - 525.0f;   // Options text position

public:
	SettingsState(Game* g) : State(g) {};

	// Getters for selection variables
	int GetSelected() const { return selected; }
	float GetSelectorY() const { return selectorY; }
	float GetSpacing() const { return spacing; }
	float GetStartY() const { return startY; }
	float GetSelectorX() const { return selectorX; }
	float GetOptionsX() const { return optionsX; }
	const std::vector<std::string>& GetRootOptions() const { return rootOpts; }

	// Setters for selection variables
	void SetSelected(int s) { selected = s; }
	void SetSelectorY(float y) { selectorY = y; }

	void RefreshLayout()
	{
		startY = (GlobalSettings::GetScreenHeight() / 2.0f) - (totalHeight / 2) + 100;
		selectorX = GlobalSettings::GetScreenWidth() / 2.0f - 600.0f;
		optionsX = GlobalSettings::GetScreenWidth() / 2.0f - 525.0f;
	}

	void Push(State* state) { st.Push(state); }
	void Pop()
	{
		if (!st.Empty())
		{
			st.Pop();
			selected = 0;
		}
	}
	bool IsStackEmpty() { return st.Empty(); }
	State* GetTopState() { return st.Peek(); }

	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;
};