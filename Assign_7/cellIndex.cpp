#include "cellIndex.h"

using namespace std;

std::size_t CellIndex::hash() const
{
	std::hash<int> int_hash;
	return int_hash(i) + int_hash(j);
}
