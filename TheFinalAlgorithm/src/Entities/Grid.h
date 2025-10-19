#pragma once
#include "../Globals.h"
#include <SDL3/SDL_events.h>
#include "Entity.h"
#include "Tower.h"

class Grid : public Entity
{
private:
	Tower* grid[GRID_ROWS][GRID_COLS];
	float cellSize = 50.0f;

public:
	Grid(SDL_Renderer* renderer, float x, float y)
		: Entity(renderer, "", x, y)
	{
		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				grid[i][j] = nullptr;
			}
		}
	}

	~Grid()
	{
		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (grid[i][j]) delete grid[i][j];
			}
		}
	}

	// Converts pixel position to grid cell coordinates
	void PixelsToCoord(float px, float py, int* cx, int* cy) const
	{
		if (!cx || !cy) return;

		// Adjust for grid offset (x, y)
		*cx = static_cast<int>((px - x) / cellSize);
		*cy = static_cast<int>((py - y) / cellSize);
	}

	Tower* GetElement(int cx, int cy) const
	{
		if (cx < 0 || cx >= GRID_COLS || cy < 0 || cy >= GRID_ROWS)
			return nullptr;

		return grid[cy][cx];
	}

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN && e.button.button == SDL_BUTTON_LEFT)
		{
			int cx = 0;
			int cy = 0;

			PixelsToCoord(e.button.x, e.button.y, &cx, &cy);

			// Check bounds
			if (cx < 0 || cy < 0 || cx >= GRID_COLS || cy >= GRID_ROWS)
				return;

			// Place tower if cell is empty
			if (grid[cy][cx] == nullptr)
			{
				grid[cy][cx] = new Tower(renderer,
					x + cx * cellSize,
					y + cy * cellSize,
					cellSize,
					cellSize);

				SDL_Log("Placed tower at cell (%d, %d)", cx, cy);
			}
			else
			{
				SDL_Log("Cell (%d, %d) already occupied", cx, cy);
			}
		}
	}

	void Update() override
	{
		// Example: update all towers
		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (grid[i][j])
					grid[i][j]->Update();
			}
		}
	}

	void Render() override
	{
		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (grid[i][j])
					grid[i][j]->Render();
			}
		}

		SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);

		// Draw vertical lines
		for (int col = 0; col <= GRID_COLS; col++)
		{
			float screenX = x + col * cellSize;

			// (x1, y) to (x1, y + d)
			SDL_RenderLine(renderer,
				screenX, y,
				screenX, y + GRID_ROWS * cellSize);
		}

		// Draw horizontal lines
		for (int row = 0; row <= GRID_ROWS; row++)
		{
			float screenY = y + row * cellSize;

			// (x, y1) to (x + d, y1)
			SDL_RenderLine(renderer,
				x, screenY,
				x + GRID_COLS * cellSize, screenY);
		}
	}
};