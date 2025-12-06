#pragma once
#include "State.h"
#include "SDL3/SDL_events.h"
#include <vector>
#include <string>
#include <utility>

class LeaderboardState : public State
{
private:
	std::vector<std::pair<std::string, int>> records;
	int scrollIndex = 0;
	int visibleCount = 7;

	void GetRecords();

public:
	LeaderboardState(Game* g);

	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;
};