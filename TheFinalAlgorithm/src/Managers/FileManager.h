#pragma once
#include <fstream>
#include <string>
#include <vector>

class FileManager
{
private:
	static std::string GetDataPath(const std::string& path)
	{
		// Always prepend "Data/"
		return "Data/" + path;
	}

public:
	static std::vector<std::string> ReadFile(const std::string& path)
	{
		std::string fullPath = GetDataPath(path);
		std::ifstream file(fullPath);
		std::vector<std::string> lines;
		std::string line;

		if (!file.is_open())
			return lines;

		while (std::getline(file, line))
			lines.push_back(line);

		return lines;
	}

	static bool WriteFile(const std::string& path, const std::vector<std::string>& lines)
	{
		std::string fullPath = GetDataPath(path);

		std::ofstream file(fullPath, std::ios::trunc);
		if (!file.is_open())
			return false;

		for (const auto& l : lines)
			file << l << "\n";

		return true;
	}

	static bool AppendLine(const std::string& path, const std::string& line)
	{
		std::string fullPath = GetDataPath(path);

		std::ofstream file(fullPath, std::ios::app);
		if (!file.is_open())
			return false;

		file << line << "\n";
		return true;
	}

	static std::vector<std::string> SplitCSV(const std::string& line)
	{
		std::vector<std::string> fields;
		std::string cur;

		for (char c : line)
		{
			if (c == ',')
			{
				fields.push_back(cur);
				cur.clear();
			}
			else
			{
				cur += c;
			}
		}

		fields.push_back(cur);
		return fields;
	}

	static std::string JoinCSV(const std::vector<std::string>& fields)
	{
		std::string line;
		for (size_t i = 0; i < fields.size(); i++)
		{
			line += fields[i];
			if (i < fields.size() - 1)
				line += ",";
		}
		return line;
	}
};