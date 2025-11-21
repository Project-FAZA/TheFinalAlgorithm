#pragma once

#include "SDL3/SDL.h"
#include "../Tower.h"

class AdvancedTower : public Tower
{
public:
	AdvancedTower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0);

	void HandleInput(SDL_Event& e) override;

	void Update() override;

	void Render() override;

	TowerType GetType() const override;

	bool TryFindTarget() override;
	void Attack() override;
};