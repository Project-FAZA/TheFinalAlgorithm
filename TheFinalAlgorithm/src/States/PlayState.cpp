#include "PlayState.h"
#include "../Game/Game.h"
#include <SDL3/SDL.h>
#include <iostream>

PlayState::PlayState(Game* g) : State(g)
{
	t = new Tower(g->GetRenderer(), 2, 3);
}

void PlayState::HandleInput(SDL_Event& e)
{
}

void PlayState::Update()
{
	t->Update();
}

void DrawSquare(SDL_Renderer* r, int x1, int y1, int x2, int y2, SDL_Color c);
void PlayState::Render()
{
	SDL_Renderer* renderer = this->game->GetRenderer();

	for (int y = 0; y < gridRows; y++)
	{
		for (int x = 0; x < gridCols; x++)
		{
			// Calculate square boundaries
			int x1 = x * cellSize;
			int y1 = offset + y * cellSize;
			int x2 = x1 + cellSize;
			int y2 = y1 + cellSize;

			SDL_Color color;

			// --- Rightmost 4 columns = green ---
			if (x >= gridCols - 4)
				color = { 0, 255, 0, 255 };

			// --- Top 4 or bottom 4 rows = blue ---
			else if (y < 4 || y >= gridRows - 4)
				color = { 0, 0, 255, 255 };

			// --- Everything else = red ---
			else
				color = { 255, 0, 0, 255 };

			DrawSquare(renderer, x1, y1, x2, y2, color);
		}
	}

	// --- Optionally draw grid lines over colored squares ---
	SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
	for (int x = 0; x <= gridCols; x++)
	{
		int screenX = x * cellSize;
		SDL_RenderLine(renderer, screenX, offset, screenX, offset + gridRows * cellSize);
	}

	for (int y = 0; y <= gridRows; y++)
	{
		int screenY = offset + y * cellSize;
		SDL_RenderLine(renderer, 0, screenY, SCREEN_WIDTH, screenY);
	}
	t->Render();
}

void DrawSquare(SDL_Renderer* r, int x1, int y1, int x2, int y2, SDL_Color c)
{
	// Ensure x1 < x2 and y1 < y2 for safety
	if (x2 < x1) std::swap(x1, x2);
	if (y2 < y1) std::swap(y1, y2);

	SDL_FRect rect;
	rect.x = x1;
	rect.y = y1;
	rect.w = x2 - x1;
	rect.h = y2 - y1;

	SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);
	SDL_RenderFillRect(r, &rect);
}
