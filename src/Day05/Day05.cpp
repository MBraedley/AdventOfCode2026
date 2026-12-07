#include "Day05.h"
#include "Utils.h"

#include <functional>

int main()
{
	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile( "Day05_input.txt" );

	std::ifstream istrm( inputFile );

	std::string input;// = "[9] [*9] [/2] [1->9] [oct] [bksp]";
	std::getline( istrm, input );

	auto ops = utils::Tokenize( input, ' ' );

	std::vector<std::function<std::uint64_t( std::uint64_t )>> opFuncs;

	//Add the no-op function
	opFuncs.push_back( []( std::uint64_t input )
		{
			return input;
		} );

	for( const auto& op : ops )
	{
		if( op == "[oct]" )
		{
			Octal func;

			opFuncs.push_back( [=]( std::uint64_t input )
				{
					return func( input );
				} );
		}
		else if( op == "[bksp]" )
		{
			Backspace func;

			opFuncs.push_back( [=]( std::uint64_t input )
				{
					return func( input );
				} );
		}
		else if( op.contains('*') )
		{
			std::uint64_t opVal = op[2] - '0';
			Multiply func( opVal );

			opFuncs.push_back( [=]( std::uint64_t input )
				{
					return func( input );
				} );
		}
		else if( op.contains( '/' ) )
		{
			std::uint64_t opVal = op[2] - '0';
			Divide func( opVal );

			opFuncs.push_back( [=]( std::uint64_t input )
				{
					return func( input );
				} );
		}
		else if( op.contains( '>' ) )
		{
			char from = op[1];
			char to = op[4];
			Replace func( from, to );

			opFuncs.push_back( [=]( std::uint64_t input )
				{
					return func( input );
				} );
		}
		else
		{
			std::uint64_t opVal = op[1] - '0';
			Append func( opVal );

			opFuncs.push_back( [=]( std::uint64_t input )
				{
					return func( input );
				} );
		}
	}

	std::set<std::uint64_t> times;

	for( auto btn1 : opFuncs )
	{
		for( auto btn2 : opFuncs )
		{
			for( auto btn3 : opFuncs )
			{
				times.insert( btn3( btn2( btn1( 0 ) ) ) );
			}
		}
	}

	utils::PrintResult( std::ranges::fold_left( std::views::all( times ), 0, std::plus<std::uint64_t>() ), startTime );

	std::set<std::uint64_t> newNums;
	do
	{
		newNums.clear();

		for( auto start : times )
		{
			for( auto btnN : opFuncs )
			{
				auto output = btnN( start );
				if( !times.contains( output ) && output <= 9999 )
				{
					newNums.insert( output );
				}
			}
		}

		times.insert_range( newNums );
	} while( !newNums.empty() );

	utils::PrintResult( std::ranges::fold_left( std::views::all( times ), 0, std::plus<std::uint64_t>() ), startTime );

	return 0;
}
