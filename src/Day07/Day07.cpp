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

	auto sortAlgo = [&](const std::string& lhs, const std::string& rhs)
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
				if (rhs.contains("from"))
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
		};

	std::sort(directions.begin(), directions.end(), sortAlgo);

	auto findAliases = [&]()
		{
			std::vector<std::pair<std::string, std::string>> aliases;

			do
			{
				aliases.clear();
				auto pairs = directions | std::views::adjacent<2>;
				for (const auto& [lhs, rhs] : pairs)
				{
					if (lhs != rhs)
					{
						auto lTokens = utils::Tokenize(lhs, ' ');
						auto rTokens = utils::Tokenize(rhs, ' ');

						if (lTokens[0] == rTokens[0])
						{
							if (lTokens[2] == rTokens[2] && lhs.contains("from") && rhs.contains("from") && lTokens[4] != rTokens[4])
							{
								aliases.push_back(std::make_pair(lTokens[4], rTokens[4]));
							}
							else if (lhs.contains("between") && rhs.contains("between"))
							{
								if (lTokens[3] == rTokens[3])
								{
									aliases.push_back(std::make_pair(lTokens[5], rTokens[5]));
								}
								else if (lTokens[5] == rTokens[5])
								{
									aliases.push_back(std::make_pair(lTokens[3], rTokens[3]));
								}
								else if (lTokens[3] == rTokens[5] && lTokens[5] != rTokens[3])
								{
									aliases.push_back(std::make_pair(lTokens[5], rTokens[3]));
								}
								else if (lTokens[5] == rTokens[3] && lTokens[3] != rTokens[5])
								{
									aliases.push_back(std::make_pair(lTokens[3], rTokens[5]));
								}
							}
						}
					}
				}

				for (std::string& dir : directions)
				{
					for (auto [lhs, rhs] : aliases)
					{
						if (lhs == "SHOVEL" || lhs == "X")
						{
							std::swap(lhs, rhs);
						}

						if (auto pos = dir.find(lhs); pos != std::string::npos)
						{
							dir.replace(pos, lhs.size(), rhs);
						}
					}
				}

				std::sort(directions.begin(), directions.end(), sortAlgo);
				auto [first, last] = std::ranges::unique(directions, [](const std::string& lhs, const std::string& rhs)
					{
						if (lhs == rhs)
						{
							return true;
						}

						if (lhs.contains("between") && rhs.contains("between"))
						{
							auto lTokens = utils::Tokenize(lhs, ' ');
							auto rTokens = utils::Tokenize(rhs, ' ');

							if (lTokens[0] == rTokens[0] && lTokens[3] == rTokens[5] && lTokens[5] == rTokens[3])
							{
								return true;
							}
						}

						return false;
					});

				directions.erase(first, last);

			} while (!aliases.empty());
		};

	findAliases();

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
		//See if we can figure out some more points
		std::sort(directions.begin(), directions.end(), sortAlgo);

		findAliases();

		auto betweens = directions | std::views::filter([](const auto& val) { return val.contains("between"); });
		std::deque<std::string> newDirections;
		for (const auto& dir : betweens)
		{
			auto tokens = utils::Tokenize(dir, ' ');
			const auto& pointA = tokens[0];
			const auto& pointB = tokens[3];
			const auto& pointC = tokens[5];

			if (waypoints.contains(pointA))
			{
				auto iter = std::ranges::find_if(directions, [&](const std::string& dir) -> bool
					{
						return dir.contains(pointB) && dir.contains(pointC) && dir.contains("from");
					});

				if (iter != directions.end())
				{
					auto tokens2 = utils::Tokenize(*iter, ' ');

					std::int32_t x, y;
					char comma;
					std::stringstream sstrm(tokens2[2]);
					sstrm >> x >> comma >> y;
					x /= 2;
					y /= 2;
				
					if (tokens2[0] == pointB)
					{
						std::stringstream sstrm1;
						sstrm1 << std::showpos << pointA << " is " << x << "," << y << " from " << pointB;
						newDirections.push_back(sstrm1.str());

						std::stringstream sstrm2;
						sstrm2 << std::showpos << pointC << " is " << x << "," << y << " from " << pointA;
						newDirections.push_back(sstrm1.str());
					}
					else
					{
						std::stringstream sstrm1;
						sstrm1 << std::showpos << pointA << " is " << x << "," << y << " from " << pointC;
						newDirections.push_back(sstrm1.str());

						std::stringstream sstrm2;
						sstrm2 << std::showpos << pointB << " is " << x << "," << y << " from " << pointA;
						newDirections.push_back(sstrm2.str());
					}
				}
			}
		
			if (waypoints.contains(pointB))
			{
				auto iter = std::ranges::find_if(directions, [&](const std::string& dir) -> bool
					{
						return dir.contains(pointA) && dir.contains(pointC) && dir.contains("from");
					});


				if (iter != directions.end())
				{
					auto tokens2 = utils::Tokenize(*iter, ' ');

					std::int32_t x, y;
					char comma;
					std::stringstream sstrm(tokens2[2]);
					sstrm >> x >> comma >> y;

					if (tokens2[0] == pointA)
					{
						std::stringstream sstrm1;
						sstrm1 << std::showpos << pointB << " is " << x << " , " << y << " from " << pointA;
						newDirections.push_back(sstrm1.str());

						std::stringstream sstrm2;
						sstrm2 << std::showpos << pointB << " is " << x*2 << " , " << y*2 << " from " << pointC;
						newDirections.push_back(sstrm2.str());
					}
					else
					{
						std::stringstream sstrm1;
						sstrm1 << std::showpos << pointA << " is " << x << " , " << y << " from " << pointB;
						newDirections.push_back(sstrm1.str());

						std::stringstream sstrm2;
						sstrm2 << std::showpos << pointC << " is " << x * 2 << " , " << y * 2 << " from " << pointB;
						newDirections.push_back(sstrm2.str());
					}
				}
			}

			if (waypoints.contains(pointC))
			{
				auto iter = std::ranges::find_if(directions, [&](const std::string& dir) -> bool
					{
						return dir.contains(pointA) && dir.contains(pointB) && dir.contains("from");
					});


				if (iter != directions.end())
				{
					auto tokens2 = utils::Tokenize(*iter, ' ');

					std::int32_t x, y;
					char comma;
					std::stringstream sstrm(tokens2[2]);
					sstrm >> x >> comma >> y;

					if (tokens2[0] == pointA)
					{
						std::stringstream sstrm1;
						sstrm1 << std::showpos << pointC << " is " << x << " , " << y << " from " << pointA;
						newDirections.push_back(sstrm1.str());

						std::stringstream sstrm2;
						sstrm2 << std::showpos << pointC << " is " << x * 2 << " , " << y * 2 << " from " << pointB;
						newDirections.push_back(sstrm2.str());
					}
					else
					{
						std::stringstream sstrm1;
						sstrm1 << std::showpos << pointA << " is " << x << " , " << y << " from " << pointC;
						newDirections.push_back(sstrm1.str());

						std::stringstream sstrm2;
						sstrm2 << std::showpos << pointB << " is " << x * 2 << " , " << y * 2 << " from " << pointC;
						newDirections.push_back(sstrm2.str());
					}
				}
			}
		}

		directions.insert_range(directions.begin(), newDirections);

		std::size_t s = directions.size();

		for (std::size_t i{ 0 }; i < s; i++)
		{
			processDir();
		}
	}

	utils::PrintResult(waypoints["X"], startTime);

	return 0;
}
