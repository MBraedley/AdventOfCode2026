#include "Day07.h"
#include "Utils.h"

#include <ranges>

utils::Pos GetPosition(const std::string& id, const std::map<std::string, std::string>& directions )
{
	const auto& line = directions.at(id);
	auto tokens = utils::Tokenize(line, ' ');
	
	if (tokens[2] == "at")
	{
		std::int32_t x, y;
		char comma;
		std::stringstream sstrm(tokens[3]);
		sstrm >> x >> comma >> y;
		return { x, y };
	}
	else if (tokens[2] == "between")
	{
		const std::string& idA = tokens[3];
		const std::string& idB = tokens[5];

		auto pos = GetPosition( idA, directions ) + GetPosition( idB, directions );

		pos.X /= 2;
		pos.Y /= 2;

		return pos;
	}
	else if (tokens[1] == "from")
	{
		std::int32_t x, y;
		char comma;
		std::stringstream sstrm(tokens[2]);
		sstrm >> x >> comma >> y;

		auto pos = GetPosition(tokens[4], directions) - utils::Pos(x, y);

		return pos;
	}
	else
	{
		std::int32_t x, y;
		char comma;
		std::stringstream sstrm(tokens[2]);
		sstrm >> x >> comma >> y;
		
		auto pos = GetPosition(tokens[4], directions) + utils::Pos(x, y);

		return pos;
	}
}

int main()
{
	using namespace std::chrono_literals;

	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile("Day07_input.txt");

	auto input = utils::ReadInput(inputFile);

	std::map<std::string, std::string> directions;
	for (const auto& line : input)
	{
		auto id = line | std::views::take_while([](const char& c) { return c != ' '; }) | std::ranges::to<std::string>();
		directions.emplace(id, line);
	}

	utils::PrintResult(GetPosition("SHOVEL", directions), startTime);

	// Part 2

	auto fromDirs = input | std::views::filter([](const std::string& str) { return str.contains("from"); }) | std::ranges::to<std::vector<std::string>>();
	for (const auto& from : fromDirs)
	{
		auto fromDir = utils::Tokenize(from, ' ') | std::views::reverse | std::views::join_with(' ') | std::ranges::to<std::string>();

		auto id = fromDir | std::views::take_while([](const char& c) { return c != ' '; }) | std::ranges::to<std::string>();
		directions.emplace(id, fromDir);
	}

	utils::PrintResult(GetPosition("X", directions), startTime);

	return 0;
}
