#pragma once

#include "State.h"
#include <SDL3/SDL_events.h>
#include <string>

class GameOverState : public State
{
private:
	int finalScore;
	std::string playerName;
	int nameIndex;
	bool enteringName;

public:
	GameOverState(Game* g, int score);
	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;
};
