#pragma once

#include "EnemyNode.h"

class EnemyQueue
{

private:
	EnemyNode* head;
	EnemyNode* tail;

public:
	EnemyQueue(Enemy* enemy = nullptr) : head(nullptr), tail(nullptr)
	{
		if (enemy)
		{
			head = new EnemyNode(enemy);
			tail = head;
		}
	}

	void Enqueue(Enemy* data)
	{
		EnemyNode* n = new EnemyNode(data);

		if (!head)
		{
			head = n;
			tail = n;
		}
		else
		{
			tail->next = n;
			tail = n;
		}
	}

	Enemy* Dequeue()
	{
		if (!head) return nullptr;

		EnemyNode* temp = head;
		Enemy* data = temp->data;
		head = head->next;

		if (!head)
		{
			tail = nullptr;
		}

		delete temp;
		return data;
	}
};