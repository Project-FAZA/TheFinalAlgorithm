#include "Leaderboard.h"

const std::string Leaderboard::filePath = "leaderboard.csv";

void Leaderboard::AddScore(const std::string& name, int score)
{
	auto entries = Load();

	entries.emplace_back(name, score);

	QuickSort(entries, 0, entries.size() - 1);

	WriteAll(entries);
}

std::vector<std::pair<std::string, int>> Leaderboard::Load()
{
	auto lines = FileManager::ReadFile(filePath);
	std::vector<std::pair<std::string, int>> entries;

	for (size_t i = 1; i < lines.size(); i++)
	{
		auto fields = FileManager::SplitCSV(lines[i]);
		if (fields.size() == 2)
			entries.emplace_back(fields[0], std::stoi(fields[1]));
	}

	return entries;
}

int Leaderboard::Partition(std::vector<std::pair<std::string, int>>& arr, int low, int high)
{
	int pivot = arr[high].second;
	int i = low - 1;

	for (int j = low; j < high; j++)
	{
		if (arr[j].second > pivot)
		{
			i++;
			auto tmp = arr[i];
			arr[i] = arr[j];
			arr[j] = tmp;
		}
	}

	auto tmp = arr[i + 1];
	arr[i + 1] = arr[high];
	arr[high] = tmp;

	return i + 1;
}

void Leaderboard::QuickSort(std::vector<std::pair<std::string, int>>& arr, int low, int high)
{
	if (low < high)
	{
		int pi = Partition(arr, low, high);
		QuickSort(arr, low, pi - 1);
		QuickSort(arr, pi + 1, high);
	}
}

void Leaderboard::WriteAll(const std::vector<std::pair<std::string, int>>& entries)
{
	std::vector<std::string> lines;
	lines.push_back("Name,Score");

	for (const auto& e : entries)
		lines.push_back(e.first + "," + std::to_string(e.second));

	FileManager::WriteFile(filePath, lines);
}
