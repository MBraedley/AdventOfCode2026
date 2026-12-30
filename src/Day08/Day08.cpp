#include "Day08.h"
#include "Utils.h"

#include <ranges>

int main()
{
	using namespace std::views;

	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile("Day08_input.txt");

	auto input = utils::ReadInput(inputFile);

	std::string seed = utils::Tokenize(input[0], ' ')[1];
	std::uint64_t passStart = std::stoul(utils::Tokenize(input[1], ' ')[2]);
	std::uint64_t passSize = std::stoul(utils::Tokenize(input[2], ' ')[2]);

	std::uint64_t index = 0;

	while (seed.size() < passStart + passSize)
	{
		auto nextChars = seed | drop(index) | take(index + 1) | reverse;
		seed += std::ranges::to<std::string>(nextChars);
		index++;
	}

	auto password = seed | drop(passStart - 1) | take(passSize) | std::ranges::to<std::string>();

	utils::PrintResult(password, startTime);

	passStart += 100000000000000;

	while (seed.size() < passStart + passSize)
	{
		auto nextChars = seed | drop(index) | take(index + 1) | reverse;
		seed += std::ranges::to<std::string>(nextChars);
		index++;
	}

	utils::PrintResult(password, startTime);

	return 0;
}
