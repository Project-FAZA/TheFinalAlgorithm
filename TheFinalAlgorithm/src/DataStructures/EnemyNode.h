#pragma once
#include "../Entities/Enemy.h"

class EnemyNode
{
public:
	Enemy* data;
	EnemyNode* next;

	EnemyNode(Enemy* e) : data(e), next(nullptr) {}
};