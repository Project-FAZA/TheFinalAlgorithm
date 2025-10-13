#pragma once

class Game;
class State
{
protected:
	Game* game;
public:
	State(Game* g) : game(g) {}
	virtual ~State() {}

	virtual void HandleInput(SDL_Event& e) = 0;
	virtual void Update() = 0;
	virtual void Render() = 0;
};