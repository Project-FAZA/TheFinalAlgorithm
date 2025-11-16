#pragma once

#include "EnemyNode.h"

class EnemyQueue
{
private:
	EnemyNode* head;
	EnemyNode* tail;

	size_t size;

public:
	EnemyQueue(Enemy* enemy = nullptr) : head(nullptr), tail(nullptr)
	{
		size = 0;
		if (enemy)
		{
			head = new EnemyNode(enemy);
			tail = head;
			size++;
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
		size++;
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
		size--;
		return data;
	}

	bool Empty() const { return head == nullptr; }
	size_t GetSize() const { return size; }
};