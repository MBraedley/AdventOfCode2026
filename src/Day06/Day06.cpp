#include "Day06.h"
#include "Utils.h"

#include <ranges>
#include <algorithm>
#include <cassert>

int main()
{
	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile( "Day06_input.txt" );

	auto input = utils::ReadInput( inputFile );

	std::map<std::uint32_t, std::set<std::uint32_t>> connections;

	for( const auto& line : input )
	{
		auto tokens = utils::Tokenize( line, '-' );
		std::uint32_t lhs = std::stoul( tokens[0] );
		auto rhs = utils::Tokenize( tokens[1], ',' ) | std::views::transform( []( const std::string& num ) { return std::stoul( num ); } ) | std::ranges::to<std::set<std::uint32_t>>();

		connections[lhs].insert_range( rhs );
		for( const auto& r : rhs )
		{
			connections[r].insert( lhs );
		}
	}

	int sideLength = std::sqrt( connections.size() );

	assert( sideLength * sideLength == connections.size() );
	assert( sideLength % 2 == 1 );

	//Find a corner
	std::uint32_t cornerId = std::ranges::find_if( connections, []( const auto& conn ) { return conn.second.size() == 2; } )->first;

	std::vector<std::uint32_t> diagonals;
	diagonals.push_back( cornerId );
	std::set<std::uint32_t> usedAdjacents;

	auto getNextDiagonal = [&]( std::uint32_t currentId )
		{
			const auto& adjacents = connections[currentId];
			std::vector<std::uint32_t> nextAdjacents;

			std::set_difference( adjacents.begin(), adjacents.end(), usedAdjacents.begin(), usedAdjacents.end(), std::back_inserter( nextAdjacents ) );

			assert( nextAdjacents.size() == 2 );

			const auto& adjA = connections[nextAdjacents[0]];
			const auto& adjB = connections[nextAdjacents[1]];

			usedAdjacents.insert_range( nextAdjacents );

			std::vector<std::uint32_t> nextDiag;

			std::set_intersection( adjA.begin(), adjA.end(), adjB.begin(), adjB.end(), std::back_inserter( nextDiag ) );

			assert( nextDiag.size() == 2 );

			for( const auto& val : nextDiag )
			{
				if( val != currentId )
				{
					diagonals.push_back( val );
					return;
				}
			}
		};

	while( diagonals.size() <= sideLength / 2 )
	{
		getNextDiagonal( diagonals.back() );
	}

	utils::PrintResult( diagonals.back(), startTime );

	return 0;
}
