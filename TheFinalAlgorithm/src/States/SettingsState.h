#pragma once

#include <vector>
#include <iostream>
#include "./State.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_events.h>
#include "../DataStructures/SettingsStack.h"

class SettingsState : public State
{
private:
	SettingsStack st;
	std::vector<std::string> rootOpts = { "Video", "Audio", "Back" };

	class VideoSettingsState : public State
	{
	public:
		VideoSettingsState(Game* g) : State(g) {};
	};

public:
	SettingsState(Game* g) : State(g) {};

	void HandleInput(SDL_Event& e) override;
	void Update() override;

	void Render() override;
};