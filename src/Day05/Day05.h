#pragma once

#include <sstream>
#include <ranges>
#include <algorithm>

struct Append
{
	Append( std::uint64_t opVal ) :
		m_OpVal( opVal )
	{}

	std::uint64_t operator()( std::uint64_t input ) const
	{
		return input * 10 + m_OpVal;
	}

	std::uint64_t m_OpVal;
};

struct Multiply
{
	Multiply( std::uint64_t opVal ) :
		m_OpVal( opVal )
	{}

	std::uint64_t operator()( std::uint64_t input ) const
	{
		return input * m_OpVal;
	}

	std::uint64_t m_OpVal;
};

struct Divide
{
	Divide( std::uint64_t opVal ) :
		m_OpVal( opVal )
	{}

	std::uint64_t operator()( std::uint64_t input ) const
	{
		return input / m_OpVal;
	}

	std::uint64_t m_OpVal;
};

struct Replace
{
	Replace( char from, char to ):
		m_From( from ),
		m_To( to )
	{}

	std::uint64_t operator()( std::uint64_t input ) const
	{
		std::string in = std::to_string( input );
		std::ranges::replace( in, m_From, m_To );

		std::stringstream sstrm( in );
		sstrm >> input;

		return input;
	}

	char m_From;
	char m_To;
};

struct Octal
{
	Octal() = default;

	std::uint64_t operator()( std::uint64_t input ) const
	{
		std::stringstream sstrm;

		sstrm << std::oct << input;
		sstrm >> std::dec >> input;

		return input;
	}	
};

struct Backspace
{
	Backspace() = default;

	std::uint64_t operator()( std::uint64_t input ) const
	{
		return input / 10;
	}
};