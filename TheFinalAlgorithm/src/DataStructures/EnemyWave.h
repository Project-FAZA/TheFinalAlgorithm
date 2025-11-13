#pragma once

#include <vector>
#include "../Entities/Enemy.h"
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
	std::vector<Enemy*> enemies;
	EnemyQueue enemiesToSpawn;
	int round = 1;

	// SpawnEnemy() { pop from enemiesToSpawn; push to enemies }
	// GenerateEnemies();
	// ----------------------------------------------
	// Enemy generation formulas
	// ----------------------------------------------

	// Total enemies per round:
	// Linear growth:
	//     T = B + G * R
	// Exponential growth:
	//     T = B * pow(M, (R - 1))
	// where:
	//     T = total enemies
	//     B = base count (e.g. 5)
	//     G = growth rate per round (e.g. 2)
	//     M = multiplier (e.g. 1.2)
	//     R = round number

	// Proportions of enemy types:
	//     w_easy   = max(0.5 - 0.03 * (R - 1), 0.1)
	//     w_medium = min(0.3 + 0.02 * (R - 1), 0.5)
	//     w_hard   = 1 - (w_easy + w_medium)

	// Final enemy counts:
	//     E_easy   = round(T * w_easy)
	//     E_medium = round(T * w_medium)
	//     E_hard   = T - (E_easy + E_medium)

	// These formulas make total enemies increase each round,
	// while shifting the ratio from easy -> medium -> hard over time.

	// Enemy* GetStrongest();
	// void Clear();

	/*bool Empty()
	{
		return (enemies.size() + enemiesToSpawn.GetSize()) == 0;
	}*/
};