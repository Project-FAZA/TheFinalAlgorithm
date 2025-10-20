#include "PlayState.h"
#include "../Game/Game.h"
#include <SDL3/SDL.h>
#include <iostream>
#include "../Managers/UIManager.h"

PlayState::PlayState(Game* g) : State(g)
{
	gridEntity = new Grid(this->game->GetRenderer(), 100, 100);
	gridEntity->Centralize();
}

PlayState::~PlayState()
{
	delete gridEntity;
}

void PlayState::HandleInput(SDL_Event& e)
{
	gridEntity->HandleInput(e);
}

void PlayState::Update()
{
	gridEntity->Update();
}

void PlayState::Render()
{
	gridEntity->Render();
}
