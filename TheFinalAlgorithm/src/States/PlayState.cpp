#include "PlayState.h"
#include "../Game/Game.h"
#include <SDL3/SDL.h>

void PlayState::HandleInput(SDL_Event& e)
{
}

void PlayState::Update()
{
}

void PlayState::Render()
{
	SDL_Renderer* renderer = this->game->GetRenderer();

	// --- Draw vertical lines ---
	for (int x = 0; x <= gridCols; x++)
	{
		int screenX = x * cellSize;

		// rightmost 5 vertical lines
		if (x >= gridCols - 5)
			SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // green
		else
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // red

		SDL_RenderLine(renderer, screenX, offset, screenX, offset + gridRows * cellSize);
	}

	// --- Draw horizontal lines ---
	for (int y = 0; y <= gridRows; y++)
	{
		int screenY = offset + y * cellSize;

		// top 5 or bottom 5 horizontal lines
		if (y <= 5 || y >= gridRows - 5)
			SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // blue
		else
			SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // red

		SDL_RenderLine(renderer, 0, screenY, SCREEN_WIDTH, screenY);
	}
}
