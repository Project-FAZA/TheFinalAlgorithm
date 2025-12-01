#pragma once

#include "../Managers/FileManager.h"
#include <string>
#include <vector>

class Leaderboard
{
public:
	static const std::string filePath;

	static void AddScore(const std::string& name, int score);

	static std::vector<std::pair<std::string, int>> Load();

private:

	static int Partition(std::vector<std::pair<std::string, int>>& arr, int low, int high);

	static void QuickSort(std::vector<std::pair<std::string, int>>& arr, int low, int high);

	static void WriteAll(const std::vector<std::pair<std::string, int>>& entries);
};
