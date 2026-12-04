#include "Day04.h"
#include "Utils.h"

#include <ranges>

int main()
{
	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile( "Day04_input.txt" );

	auto input = utils::ReadInput( inputFile );

	auto checkSubstring = [&]( const std::string& input, std::size_t length ) -> bool
		{
			for( std::size_t offset = 0; offset < length; offset++ )
			{
				auto cSet = input | std::views::drop( offset ) | std::views::stride( length ) | std::ranges::to<std::set<char>>();
				cSet.erase( '?' );

				if( cSet.size() > 1 )
				{
					return false;
				}
			}

			return true;
		};

	std::size_t count = 0;
	for( const auto& code : input )
	{
		for( std::size_t i = 0; i < code.length(); i++ )
		{
			if( checkSubstring( code, i + 1 ) )
			{
				count += i + 1;
				break;
			}
		}
	}

	utils::PrintResult( count, startTime );

	auto input2 = input | std::views::join | std::ranges::to<std::string>();

	for( std::size_t i = 0; i < input2.length(); i++ )
	{
		if( checkSubstring( input2, i + 1 ) )
		{
			utils::PrintResult( i + 1, startTime );
			break;
		}
	}

	return 0;
}
