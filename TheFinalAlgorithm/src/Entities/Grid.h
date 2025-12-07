#pragma once
#include "../Globals.h"
#include <SDL3/SDL_events.h>
#include "../Managers/UIManager.h"
#include "../Managers/AssetsManager.h"
#include "Entity.h"
#include "Bullet.h"
#include "Tower.h"
#include "Towers/BasicTower.h"
#include "Towers/AdvancedTower.h"
#include "Towers/SniperTower.h"
#include "Towers/BombTower.h"

class Grid : public Entity
{
private:
	Tower* grid[GRID_ROWS][GRID_COLS];
	float cellSize = 50.0f;

	int ghostCx = -1;
	int ghostCy = -1;

	int* selectedTab;

	int baseHealth = 100;
	float* playerBits;


public:
	Grid(SDL_Renderer* renderer, float x, float y, int* sT, float* pB)
		: Entity(renderer, GlobalSettings::usesMainBg ? "bg1.png" : "bg2.png", x, y), selectedTab(sT), playerBits(pB)
	{
		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				grid[i][j] = nullptr;
			}
		}

		SetSize(cellSize * GRID_COLS, cellSize * GRID_ROWS);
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

	static float CalcPrice(int selected)
	{
		float towerCost = 0;
		switch (selected)
		{
		case 0: towerCost = 8; break;
		case 1: towerCost = 16; break;
		case 2: towerCost = 32; break;
		case 3: towerCost = 64; break;
		}

		return towerCost;
	}

	float GetCellSize() const { return cellSize; }

	// Converts pixel position to grid cell coordinates
	void PixelsToCoord(float px, float py, int* cx, int* cy) const
	{
		if (!cx || !cy || px < x || py < y) return;

		// Adjust for grid offset (x, y)
		*cx = (int)((px - x) / cellSize);
		*cy = (int)((py - y) / cellSize);
	}

	Tower* GetElement(int cx, int cy) const
	{
		if (cx < 0 || cx >= GRID_COLS || cy < 0 || cy >= GRID_ROWS)
			return nullptr;

		return grid[cy][cx];
	}

	void Centralize()
	{
		float width = cellSize * GRID_COLS;
		float height = cellSize * GRID_ROWS;

		x = (GlobalSettings::GetScreenWidth() - width) / 2;
		y = (GlobalSettings::GetScreenHeight() - height) / 2;
	}

	bool IsBase(int i, int j) const
	{
		int right = GRID_COLS - 1;
		int thick = 2;
		int arm = 2;

		if (j >= right - thick + 1)
			return true;

		if (i < arm && j >= right - thick - 1)
			return true;

		if (i >= GRID_ROWS - arm && j >= right - thick - 1)
			return true;

		return false;
	}

	void ReduceHealth(int d) { baseHealth -= d; }
	bool Dead() const { return baseHealth <= 0; }
	int GetHealth() const { return baseHealth; }

	void HandleInput(SDL_Event& e) override
	{
		if (e.type == SDL_EVENT_MOUSE_BUTTON_DOWN)
		{
			int cx = -1;
			int cy = -1;
			PixelsToCoord(e.button.x, e.button.y, &cx, &cy);

			// Check bounds
			if (cx < 0 || cy < 0 || cx >= GRID_COLS || cy >= GRID_ROWS)
				return;

			// Right-click: delete tower
			if (e.button.button == SDL_BUTTON_RIGHT)
			{
				if (grid[cy][cx] != nullptr)
				{
					delete grid[cy][cx];
					grid[cy][cx] = nullptr;
					SDL_Log("Deleted tower at cell (%d, %d)", cx, cy);
				}
				else
				{
					SDL_Log("Cell (%d, %d) already empty", cx, cy);
				}
				return;
			}

			// Left-click: place tower
			if (e.button.button == SDL_BUTTON_LEFT)
			{
				// Check if cell is occupied
				if (grid[cy][cx] != nullptr)
				{
					SDL_Log("Cell (%d, %d) already occupied", cx, cy);
					return;
				}

				// Check if base
				if (IsBase(cy, cx))
				{
					SDL_Log("[DEBUG] BASE DETECTED");
					return;
				}

				// Bomb tower can only go on pathway
				if (*selectedTab == 3 && !IsPathway(cy, cx))
				{
					SDL_Log("Bomb Tower can only be placed on pathways");
					return;
				}
				else if (*selectedTab != 3 && IsPathway(cy, cx))
				{
					SDL_Log("Cannot place on pathway");
					return;
				}

				// Determine tower cost
				float towerCost = CalcPrice(*selectedTab);

				// Check if player has enough bits
				if (*playerBits < towerCost)
				{
					SDL_Log("Not enough bits to place this tower!");
					return;
				}

				// Deduct bits
				*playerBits -= towerCost;

				// Place the tower
				switch (*selectedTab)
				{
				case 0:
					grid[cy][cx] = new BasicTower(renderer, x + cx * cellSize, y + cy * cellSize, cellSize, cellSize);
					SDL_Log("Placed BASIC tower at cell (%d, %d)", cx, cy);
					break;
				case 1:
					grid[cy][cx] = new AdvancedTower(renderer, x + cx * cellSize, y + cy * cellSize, cellSize, cellSize);
					SDL_Log("Placed ADVANCED tower at cell (%d, %d)", cx, cy);
					break;
				case 2:
					grid[cy][cx] = new SniperTower(renderer, x + cx * cellSize, y + cy * cellSize, cellSize, cellSize);
					SDL_Log("Placed SNIPER tower at cell (%d, %d)", cx, cy);
					break;
				case 3:
					grid[cy][cx] = new BombTower(renderer, x + cx * cellSize, y + cy * cellSize, cellSize, cellSize);
					SDL_Log("Placed BOMB tower at cell (%d, %d)", cx, cy);
					break;
				}

				return;
			}
		}
		else if (e.type == SDL_EVENT_MOUSE_MOTION)
		{
			PixelsToCoord(e.button.x, e.button.y, &ghostCx, &ghostCy);
		}

		// Pass input to towers
		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (grid[i][j])
					grid[i][j]->HandleInput(e);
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
				{
					if (!grid[i][j]->IsActive())
					{
						delete grid[i][j];
						grid[i][j] = nullptr;
					}
					else
						grid[i][j]->Update();
				}
			}
		}
	}

	void Render() override
	{
		Entity::Render();

		if (ghostCx >= 0 && ghostCy >= 0 && ghostCx < GRID_COLS && ghostCy < GRID_ROWS)
		{
			static SDL_Color grey = { 200, 200, 200, 255 };

			UIManager::DrawSquare(renderer,
				x + ghostCx * cellSize,
				y + ghostCy * cellSize,
				x + ghostCx * cellSize + cellSize,
				y + ghostCy * cellSize + cellSize, grey);
		}


		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (grid[i][j])
					grid[i][j]->Render();
			}
		}

		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
		DrawBase();
		DrawPathway();
		SDL_SetRenderDrawColor(renderer, 200, 200, 200, 20);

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
		SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
	}

	void DrawBase()
	{
		SDL_Color baseColor = { 0, 200, 0, 75 };

		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (IsBase(i, j))
				{
					float x1 = x + j * cellSize;
					float y1 = y + i * cellSize;
					float x2 = x1 + cellSize;
					float y2 = y1 + cellSize;
					UIManager::DrawSquare(renderer, x1, y1, x2, y2, baseColor);
				}
			}
		}
	}

	bool IsPathway(int i, int j) const
	{
		int upperArmEnd = 1;
		int pathThickness = 6;

		// Pathway starts right below the upper arm
		if (i >= upperArmEnd + 1 && i <= upperArmEnd + pathThickness)
		{
			return !IsBase(i, j);
		}

		return false;
	}

	void DrawPathway()
	{
		SDL_Color pathColor = { 255, 0, 0, 75 };  // Red with transparency

		for (int i = 0; i < GRID_ROWS; i++)
		{
			for (int j = 0; j < GRID_COLS; j++)
			{
				if (IsPathway(i, j))
				{
					float x1 = x + j * cellSize;
					float y1 = y + i * cellSize;
					float x2 = x1 + cellSize;
					float y2 = y1 + cellSize;
					UIManager::DrawSquare(renderer, x1, y1, x2, y2, pathColor);
				}
			}
		}
	}

	void GetPathwayYRange(float& minY, float& maxY) const
	{
		int upperArmEnd = 1;
		int pathThickness = 6;

		float pathwayStartRow = upperArmEnd + 1;
		float pathwayEndRow = upperArmEnd + pathThickness;

		minY = y + pathwayStartRow * cellSize;
		maxY = y + pathwayEndRow * cellSize;
	}
};