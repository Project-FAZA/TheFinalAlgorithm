#pragma once

#include <vector>
#include <algorithm>
#include <cmath>
#include "SDL3/SDL.h"
#include "../Entities/Enemy.h"
#include "../Entities/Enemies/BasicEnemy.h"
#include "../Entities/Enemies/TankEnemy.h"
#include "../Entities/Enemies/FastEnemy.h"
#include "../Entities//Grid.h"
#include "EnemyQueue.h"

/*
LOGIC
=====
- Stores a PriorityQueue of Enemy*
- TOP element represents the strongest enemy
- Uses a vector and treats in like a heap
- This represents enemies of a wave/round, which this class will generate based on the Round level. After the wave it gets new enemies
*/

class EnemyWave
{
private:
	std::vector<Enemy*> enemies;  // Heap storage for active enemies
	EnemyQueue* enemiesToSpawn;    // Custom queue for enemies waiting to spawn
	SDL_Renderer* renderer;
	Grid* gridEntity;
	int round = 1;

	float upY, downY;

	// Heap operations
	void HeapifyUp(int index)
	{
		while (index > 0)
		{
			int parent = (index - 1) / 2;
			if (enemies[parent]->GetPriority() < enemies[index]->GetPriority())
			{  // Enemy with higher priority goes up
				std::swap(enemies[parent], enemies[index]);
				index = parent;
			}
			else
			{
				break;
			}
		}
	}

	void HeapifyDown(int index)
	{
		int size = static_cast<int>(enemies.size());
		while (true)
		{
			int leftChild = 2 * index + 1;
			int rightChild = 2 * index + 2;
			int strongest = index;

			if (leftChild < size && enemies[strongest]->GetPriority() < enemies[leftChild]->GetPriority())
			{
				strongest = leftChild;
			}

			if (rightChild < size && enemies[strongest]->GetPriority() < enemies[rightChild]->GetPriority())
			{
				strongest = rightChild;
			}

			if (strongest != index)
			{
				std::swap(enemies[index], enemies[strongest]);
				index = strongest;
			}
			else
			{
				break;
			}
		}
	}

public:
	// Constructor
	EnemyWave(SDL_Renderer* r, Grid* g) : renderer(r), gridEntity(g)
	{
		gridEntity->GetPathwayYRange(upY, downY);
		enemiesToSpawn = new EnemyQueue();
	}

	void UpdateAll()
	{
		for (int i = 0; i < enemies.size(); ++i)
		{
			if (!enemies[i]->IsActive())
			{
				SDL_Log("FOUND DEAD ENEMY");
				RemoveEnemy(i);
				continue;
			}
			if (enemies[i]) enemies[i]->Update();
		}
	}

	void RenderAll()
	{
		for (int i = 0; i < enemies.size(); ++i)
		{
			if (!enemies[i]->IsActive())
			{
				continue;
			}

			if (enemies[i]) enemies[i]->Render();
		}
	}

	// Priority Queue operations
	Enemy* GetStrongest()
	{
		if (enemies.empty())
		{
			return nullptr;
		}
		return enemies[0];  // Top of heap is strongest enemy
	}

	const std::vector<Enemy*>& GetAllEnemies() const
	{
		return enemies;
	}

	void Push(Enemy* enemy)
	{
		enemies.push_back(enemy);
		HeapifyUp(static_cast<int>(enemies.size()) - 1);
	}

	void Pop()
	{
		if (enemies.empty()) return;

		enemies[0] = enemies.back();
		enemies.pop_back();
		if (!enemies.empty())
		{
			HeapifyDown(0);
		}
	}

	void RemoveEnemy(Enemy* enemy)
	{
		// Find the enemy in the heap
		for (int i = 0; i < enemies.size(); ++i)
		{
			if (enemies[i] == enemy)
			{
				// Swap with last element and remove
				delete enemies[i];
				enemies[i] = enemies.back();
				enemies.pop_back();

				// Restore heap property
				if (i < enemies.size())
				{
					HeapifyUp(i);
					HeapifyDown(i);
				}
				break;
			}
		}
	}

	void RemoveEnemy(int index)
	{
		if (index < 0 || index >= enemies.size())
		{
			return; // Invalid index
		}

		// Delete the enemy at the specified index
		delete enemies[index];

		// If it's not the last element, swap with last and heapify
		if (index != enemies.size() - 1)
		{
			enemies[index] = enemies.back();
			enemies.pop_back();

			// Restore heap property
			HeapifyUp(index);
			HeapifyDown(index);
		}
		else
		{
			// If it's the last element, just remove it
			enemies.pop_back();
		}
	}

	// Spawn management
	void SpawnEnemy()
	{
		Enemy* enemy = enemiesToSpawn->Dequeue();
		if (enemy)
		{
			enemy->SetAttackingPoint(gridEntity->GetCellSize(), gridEntity->GetX());
			Push(enemy);
		}
	}

	bool HasEnemiesToSpawn() const
	{
		return !enemiesToSpawn->Empty();
	}

	void AddEnemyToSpawn(Enemy* enemy)
	{
		enemiesToSpawn->Enqueue(enemy);
	}

	// Round management
	void GenerateEnemies()
	{
		Clear();

		// Total enemies per round - using linear growth
		int baseCount = 5;
		int growthRate = 2;
		int totalEnemies = baseCount + growthRate * round;

		// Calculate weights for enemy types
		double w_easy = std::max(0.5 - 0.03 * (round - 1), 0.1);
		double w_medium = std::min(0.3 + 0.02 * (round - 1), 0.5);
		double w_hard = 1.0 - (w_easy + w_medium);

		// Calculate enemy counts
		int easyCount = static_cast<int>(std::round(totalEnemies * w_easy));
		int mediumCount = static_cast<int>(std::round(totalEnemies * w_medium));
		int hardCount = totalEnemies - (easyCount + mediumCount);

		// Generate enemies and add to spawn queue
		for (int i = 0; i < easyCount; ++i)
		{
			float spawnY = upY + rand() % (int)(downY - upY + 1);
			AddEnemyToSpawn(new BasicEnemy(renderer, gridEntity->GetX() - 50, spawnY, 50, 50));  // Assuming Enemy subclasses
		}
		for (int i = 0; i < mediumCount; ++i)
		{
			float spawnY = upY + rand() % (int)(downY - upY + 1);
			AddEnemyToSpawn(new FastEnemy(renderer, gridEntity->GetX() - 50, spawnY, 50, 50));
		}
		for (int i = 0; i < hardCount; ++i)
		{
			float spawnY = upY + rand() % (int)(downY - upY + 1);
			AddEnemyToSpawn(new TankEnemy(renderer, gridEntity->GetX() - 50, spawnY, 50, 50));
		}
	}

	void NextRound()
	{
		round++;
		GenerateEnemies();
	}

	// Getters
	int GetRound() const { return round; }

	size_t GetActiveEnemyCount() const { return enemies.size(); }

	size_t GetTotalEnemyCount() const
	{
		return enemies.size() + enemiesToSpawn->GetSize();
	}

	// Utility methods
	bool Empty() const
	{
		return enemies.empty() && !HasEnemiesToSpawn();
	}

	bool HasActiveEnemies() const
	{
		return !enemies.empty();
	}

	void Clear()
	{
		int n = 0;
		for (Enemy* enemy : enemies)
		{
			delete enemy;
			n++;
		}
		enemies.clear();

		while (!enemiesToSpawn->Empty())
		{
			Enemy* enemy = enemiesToSpawn->Dequeue();
			delete enemy;
			n++;
		}

		SDL_Log("[CLEANUP] Deleted %d enemies", n);
	}

	// Destructor
	~EnemyWave()
	{
		Clear();
		if (enemiesToSpawn) delete enemiesToSpawn;
	}
};