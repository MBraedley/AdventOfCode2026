#include "Day03.h"
#include "Utils.h"

int main()
{
	auto startTime = std::chrono::system_clock::now();

	std::filesystem::path inputFile( "Day03_input.txt" );

	auto input = utils::ReadInput( inputFile );

	auto findSquares = [&]( std::size_t startX, std::size_t startY ) -> std::size_t
		{
			if( input[startY][startX] != '#' )
			{
				return 0;
			}

			std::size_t count = 0;

			for( std::size_t side = 1; startY + side < input.size() && startX + side < input[startY].size(); side++ )
			{
				if( input[startY + side][startX + side] == '#' &&
					input[startY + side][startX] == '#' &&
					input[startY][startX + side] == '#' )
				{
					count++;
				}
			}

			return count;
		};

	std::size_t count = 0;

	for( std::size_t y = 0; y < input.size(); y++ )
	{
		for( std::size_t x = 0; x < input[y].size(); x++ )
		{
			count += findSquares( x, y );
		}
	}

	utils::PrintResult( count, startTime );

	auto testPoint = [&]( std::size_t x, std::size_t y ) -> bool
		{
			return x >= 0 && y >= 0 && y < input.size() && x < input[y].size() && input[y][x] == '#';
		};

	auto findRotatedSquares = [&]( std::size_t startX, std::size_t startY ) -> std::size_t
		{
			if( input[startY][startX] != '#' )
			{
				return 0;
			}

			std::size_t count = 0;

			for( std::size_t b = 0; startY + b < input.size(); b++ )
			{
				for( std::size_t a = 1; startX + a < input[startY + b].size(); a++ )
				{
					if( testPoint( startX + a, startY + b ) &&
						testPoint( startX - b, startY + a ) &&
						testPoint( startX + a - b, startY + a + b ) )
					{
						count++;
					}
				}
			}

			return count;
		};
	count = 0;

	for( std::size_t y = 0; y < input.size(); y++ )
	{
		for( std::size_t x = 0; x < input[y].size(); x++ )
		{
			count += findRotatedSquares( x, y );
		}
	}

	utils::PrintResult( count, startTime );

	return 0;
}
