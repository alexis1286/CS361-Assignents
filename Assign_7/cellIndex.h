#ifndef CELLINDEX_H_
#define CELLINDEX_H_

#include <cstddef>
#include <iostream>
#include <functional>

// Indices of a cell in the world

struct CellIndex
{
	int i, j;

	CellIndex(int x, int y, int size) : i(x/size), j(y/size) {};

	bool operator == (const CellIndex& right) const {return i == right.i && j == right.j;}

	std::size_t hash() const;

};

namespace std {

template <>
struct hash<CellIndex>
{
	size_t operator() (const CellIndex& cellIndex) const
	{
		return (std::size_t)cellIndex.hash();

	}

};

}


#endif
