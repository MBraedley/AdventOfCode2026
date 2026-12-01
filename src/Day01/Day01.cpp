#include "Day01.h"
#include "Utils.h"

#include <ranges>
#include <algorithm>

int main()
{
	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile( "Day01_input.txt" );

	std::ifstream istrm( inputFile );
	std::uint64_t val;

	std::map<std::uint64_t, std::uint64_t> ids;

	while( istrm >> val )
	{
		ids[val]++;
	}

	struct
	{
		bool operator()( const std::pair<std::uint64_t, std::uint64_t>& lhs, const std::pair<std::uint64_t, std::uint64_t>& rhs )
		{
			return lhs.second > rhs.second;
		}
	} comparitor;

	auto idsVec = std::views::all( ids ) | std::ranges::to<std::vector<std::pair<std::uint64_t, std::uint64_t>>>();

	std::sort( idsVec.begin(), idsVec.end(), comparitor );

	utils::PrintResult( idsVec[0].first* idsVec[1].first* idsVec[2].first, startTime );

	idsVec = std::views::reverse( idsVec ) | std::ranges::to<std::vector<std::pair<std::uint64_t, std::uint64_t>>>();

	utils::PrintResult( idsVec[0].first* idsVec[1].first* idsVec[2].first, startTime );

	return 0;
}
