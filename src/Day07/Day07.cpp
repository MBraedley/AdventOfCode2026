#include "Day07.h"
#include "Utils.h"

#include <ranges>

int main()
{
	using namespace std::chrono_literals;

	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile("Day07_input.txt");

	auto input = utils::ReadInput(inputFile);
	
	std::deque<std::string> directions = input | std::ranges::to<std::deque<std::string>>();
	std::map<std::string, utils::Pos> waypoints;

	std::deque<std::string> derivedDirs;

	std::sort(directions.begin(), directions.end(), [&](const std::string& lhs, const std::string& rhs)
	{
		if (lhs.contains("at"))
		{
			if (rhs.contains("at"))
			{
				return lhs < rhs;
			}
			else
			{
				return true;
			}
		}
		else if (rhs.contains("at"))
		{
			return false;
		}
		
		if (lhs.contains("from"))
		{
			if(rhs.contains("from"))
			{
				return lhs < rhs;
			}
			else
			{
				return true;
			}
		}
		else if (rhs.contains("from"))
		{
			return false;
		}

		if (lhs.contains("between"))
		{
			if (rhs.contains("between"))
			{
				return lhs < rhs;
			}
			else
			{
				return true;
			}
		}
		else if (rhs.contains("between"))
		{
			return false;
		}

		return lhs < rhs;
	});

	auto directionsCopy = directions;

	do
	{
		derivedDirs.clear();
		auto pairs = directionsCopy | std::views::adjacent<2>;
		for (const auto& [lhs, rhs] : pairs)
		{
			auto lTokens = utils::Tokenize(lhs, ' ');
			auto rTokens = utils::Tokenize(rhs, ' ');

			if (lTokens[0] == rTokens[0])
			{
				if (lTokens[2] == rTokens[2] && lhs.contains("from") && rhs.contains("from") && lTokens[4] != rTokens[4])
				{
					std::stringstream sstrm1;
					sstrm1 << lTokens[4] << " is +0,+0 from " << rTokens[4];

					if (auto str = sstrm1.str(); !std::ranges::contains(derivedDirs, str) && !std::ranges::contains(directions, str))
					{
						derivedDirs.push_back(str);
					}

					std::stringstream sstrm2;
					sstrm2 << rTokens[4] << " is +0,+0 from " << lTokens[4];

					if (auto str = sstrm2.str(); !std::ranges::contains(derivedDirs, str) && !std::ranges::contains(directions, str))
					{
						derivedDirs.push_back(str);
					}
				}
				else if (lhs.contains("between") && rhs.contains("between"))
				{
					if (lTokens[3] == rTokens[3])
					{
						std::stringstream sstrm1;
						sstrm1 << lTokens[5] << " is +0,+0 from " << rTokens[5];

						if (auto str = sstrm1.str(); !std::ranges::contains(derivedDirs, str) && !std::ranges::contains(directions, str))
						{
							derivedDirs.push_back(str);
						}

						std::stringstream sstrm2;
						sstrm2 << rTokens[5] << " is +0,+0 from " << lTokens[5];

						if (auto str = sstrm2.str(); !std::ranges::contains(derivedDirs, str) && !std::ranges::contains(directions, str))
						{
							derivedDirs.push_back(str);
						}
					}
					else if (lTokens[5] == rTokens[5])
					{
						std::stringstream sstrm1;
						sstrm1 << lTokens[3] << " is +0,+0 from " << rTokens[3];

						if (auto str = sstrm1.str(); !std::ranges::contains(derivedDirs, str) && !std::ranges::contains(directions, str))
						{
							derivedDirs.push_back(str);
						}

						std::stringstream sstrm2;
						sstrm2 << rTokens[3] << " is +0,+0 from " << lTokens[3];

						if (auto str = sstrm2.str(); !std::ranges::contains(derivedDirs, str) && !std::ranges::contains(directions, str))
						{
							derivedDirs.push_back(str);
						}
					}
				}
			}
		}

		std::sort(derivedDirs.begin(), derivedDirs.end());
		directionsCopy = derivedDirs;
		directions.append_range(derivedDirs);
	} while ( !derivedDirs.empty());


	auto processDir = [&]()
		{
			std::string direction = directions.front();
			directions.pop_front();

			auto tokens = utils::Tokenize(direction, ' ');

			if (direction.contains("at"))
			{
				std::int32_t x, y;
				char comma;
				std::stringstream sstrm(tokens[3]);
				sstrm >> x >> comma >> y;
				waypoints.emplace(tokens[0], utils::Pos(x, y));
			}
			else if (direction.contains("from"))
			{
				std::int32_t x, y;
				char comma;
				std::stringstream sstrm(tokens[2]);
				sstrm >> x >> comma >> y;
				utils::Pos dist(x, y);

				if (waypoints.contains(tokens[4]))
				{
					waypoints.emplace(tokens[0], waypoints[tokens[4]] + dist);
				}
				else if (waypoints.contains(tokens[0]))
				{
					waypoints.emplace(tokens[4], waypoints[tokens[0]] - dist);
				}
				else
				{
					directions.push_back(direction);
				}
			}
			else if (direction.contains("between"))
			{
				const auto& pointA = tokens[0];
				const auto& pointB = tokens[3];
				const auto& pointC = tokens[5];

				if (waypoints.contains(pointB) && waypoints.contains(pointC))
				{
					utils::Pos posA = waypoints[pointB] + waypoints[pointC];
					posA.X /= 2;
					posA.Y /= 2;

					waypoints.emplace(pointA, posA);
				}
				else if (waypoints.contains(pointA) && waypoints.contains(pointB))
				{
					utils::Pos dist = waypoints[pointA] - waypoints[pointB];
					waypoints.emplace(pointC, waypoints[pointA] - dist);
				}
				else if (waypoints.contains(pointA) && waypoints.contains(pointC))
				{
					utils::Pos dist = waypoints[pointA] - waypoints[pointC];
					waypoints.emplace(pointB, waypoints[pointA] - dist);
				}
				else
				{
					directions.push_back(direction);
				}
			}
		};

	while (!waypoints.contains("SHOVEL"))
	{
		processDir();
	}

	utils::PrintResult(waypoints["SHOVEL"], startTime);

	while (!waypoints.contains("X"))
	{
		processDir();
	}

	utils::PrintResult(waypoints["X"], startTime);

	return 0;
}
