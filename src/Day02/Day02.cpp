#include "Day02.h"
#include "Utils.h"

#include <ranges>

int main()
{
	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile( "Day02_input.txt" );
	std::string input = utils::ReadInput( inputFile ).front();

	auto waypoints = std::views::repeat( std::string("roygbv") ) | std::views::join;

	auto iter = waypoints.begin();

	for( auto c : input )
	{
		for( ; *(++iter) != c; )
		{

		}
	}

	std::size_t dist = static_cast<std::size_t>(std::ranges::distance( waypoints.begin(), iter ));
	utils::PrintResult( dist, startTime );

	iter = waypoints.begin();

	std::string input2 = ( std::views::filter( input, []( const char& c ) { return c == 'r'; } ) | std::ranges::to<std::string>() ) +
		( std::views::filter( input, []( const char& c ) { return c == 'v'; } ) | std::ranges::to<std::string>() ) +
		( std::views::filter( input, []( const char& c ) { return c == 'b'; } ) | std::ranges::to<std::string>() ) +
		( std::views::filter( input, []( const char& c ) { return c == 'g'; } ) | std::ranges::to<std::string>() ) +
		( std::views::filter( input, []( const char& c ) { return c == 'y'; } ) | std::ranges::to<std::string>() ) +
		( std::views::filter( input, []( const char& c ) { return c == 'o'; } ) | std::ranges::to<std::string>() );

	for( auto c : input2 )
	{
		for( ; *(++iter) != c; )
		{

		}
	}

	dist = static_cast<std::size_t>(std::ranges::distance( waypoints.begin(), iter ));
	utils::PrintResult( dist, startTime );

	return 0;
}
