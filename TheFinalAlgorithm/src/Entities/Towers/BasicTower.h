#pragma once

#include "SDL3/SDL.h"
#include "../Tower.h"

class BasicTower : public Tower
{
public:
	BasicTower(SDL_Renderer* renderer, float x, float y, float w = 0, float h = 0);

	void HandleInput(SDL_Event& e) override;

	void Update() override;

	void Render() override;

	void Shoot(float tx, float ty);

	TowerType GetType() const override;

	void FindTarget(float* tx, float* ty);
};