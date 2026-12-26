#include "Day06.h"
#include "Utils.h"

#include <Eigen/Eigen>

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

	// Part 2

	std::map<std::uint32_t, utils::Pos> mGrid;
	std::vector<std::vector<std::uint32_t>> vGrid =
		std::views::repeat(std::views::repeat(std::uint32_t(0), sideLength), sideLength) |
		std::ranges::to<std::vector<std::vector<std::uint32_t>>>();

	// Fill out the 2 sides that meet at the "first" corner
	vGrid[0][0] = cornerId;
	mGrid.emplace(cornerId, utils::Pos(0, 0));

	auto placeEdgeLight = [&]( const utils::Pos& lightPos, std::uint32_t lightId ) -> std::optional<std::uint32_t>
		{
			vGrid[lightPos.Y][lightPos.X] = lightId;
			mGrid.emplace( lightId, lightPos );

			const auto& adjacentLights = connections[lightId];

			if( adjacentLights.size() == 2 )
			{
				return std::nullopt;
			}

			for( const auto& id : adjacentLights )
			{
				if( !mGrid.contains( id ) && connections[id].size() < 4 )
				{
					return id;
				}
			}

			std::unreachable();
			return std::nullopt;
		};

	auto top = *connections[cornerId].begin();

	utils::Pos dir( 1, 0 );
	utils::Pos pos = dir;

	auto nextLight = placeEdgeLight( pos, top );
	while( nextLight.has_value() )
	{
		pos = pos + dir;
		nextLight = placeEdgeLight( pos, nextLight.value() );
	}

	auto left = *std::next( connections[cornerId].begin() );
	dir.X = 0;
	dir.Y = 1;
	pos = dir;

	nextLight = placeEdgeLight( pos, left );
	while( nextLight.has_value() )
	{
		pos = pos + dir;
		nextLight = placeEdgeLight( pos, nextLight.value() );
	}

	// Fill in the rest of the grid

	auto placeAdjacentLight = [&](std::uint32_t left, std::uint32_t top, const utils::Pos& lightPos)
		{
			const auto& lAd = connections[left];
			const auto& tAd = connections[top];

			std::vector<std::uint32_t> nextAd;

			std::set_intersection(lAd.begin(), lAd.end(), tAd.begin(), tAd.end(), std::back_inserter(nextAd));

			assert(nextAd.size() == 1 || nextAd.size() == 2);

			for (auto id : nextAd)
			{
				if (!mGrid.contains(id))
				{
					vGrid[lightPos.Y][lightPos.X] = id;
					mGrid.emplace(id, lightPos);
					return;
				}
			}
		};

	for (std::uint32_t y = 1; y < sideLength; y++)
	{
		for (std::uint32_t x = 1; x < sideLength; x++)
		{
			auto left = vGrid[y][x - 1];
			auto top = vGrid[y - 1][x];
			placeAdjacentLight(left, top, { x, y });
		}
	}

	// Calculate the transform matrix

	Eigen::Matrix<double, 6, 6> coeff;
	coeff <<
		mGrid[1].X, mGrid[1].Y, 1, 0, 0, 0,
		mGrid[2].X, mGrid[2].Y, 1, 0, 0, 0,
		mGrid[3].X, mGrid[3].Y, 1, 0, 0, 0,
		0, 0, 0, mGrid[1].X, mGrid[1].Y, 1,
		0, 0, 0, mGrid[2].X, mGrid[2].Y, 1,
		0, 0, 0, mGrid[3].X, mGrid[3].Y, 1;

	assert(coeff.determinant() != 0);

	auto invCoeff = coeff.inverse();

	Eigen::Vector<double, 6> finalLoc;
	finalLoc <<
		47,
		29,
		56,
		30,
		59,
		35;

	Eigen::Vector<double, 6> transformVals = invCoeff * finalLoc;

	Eigen::Matrix<double,2,3> transform;
	transform << transformVals(0), transformVals(1), transformVals(2), transformVals(3), transformVals(4), transformVals(5);

	Eigen::Vector3d targetStart;
	targetStart << mGrid[2026].X, mGrid[2026].Y, 1;

	auto targetEnd = transform * targetStart;

	utils::PrintResult(targetEnd, startTime);

	return 0;
}
