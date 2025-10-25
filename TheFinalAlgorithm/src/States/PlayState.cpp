#include "PlayState.h"
#include "../Game/Game.h"
#include <SDL3/SDL.h>
#include <iostream>
#include "../Managers/UIManager.h"

PlayState::PlayState(Game* g) : State(g)
{
	gridEntity = new Grid(this->game->GetRenderer(), 100, 100, &selectedTab);
	gridEntity->Centralize();

	tst = new TowerSelectionTab(&selectedTab, this->game->GetRenderer());
}

PlayState::~PlayState()
{
	delete gridEntity;
	delete tst;
}

void PlayState::HandleInput(SDL_Event& e)
{
	gridEntity->HandleInput(e);
	tst->HandleInput(e);
}

void PlayState::Update()
{
	gridEntity->Update();
	tst->Update();
}

void PlayState::Render()
{
	gridEntity->Render();
	tst->Render();
}
