#pragma once

#include <vector>

#include "./State.h"
#include <SDL3/SDL_events.h>
#include "../Globals.h"
#include "../Entities/Tower.h"
#include "../Entities/Grid.h"
#include "../Entities/TowerSelectionTab.h"

class Bullet;
class PlayState : public State
{
private:
	float offset = 150;
	float cellSize = 50;
	int gridCols = 15;
	int gridRows = 10;

	Grid* gridEntity;

	TowerSelectionTab* tst;
	int selectedTab;

	std::vector<Bullet*> bullets;
public:
	PlayState(Game* g);
	~PlayState();

	void HandleInput(SDL_Event& e) override;
	void Update() override;
	void Render() override;

	void AddBullet(Bullet* b);

	void UpdateAllBullets();
	void RenderAllBullets();
	void DeleteAllBullets();

	void CheckBulletCollisions();

	static PlayState* instance;
};