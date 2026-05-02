#include "cellMap.h"
#include <math.h>

using namespace std;

void recordPosition(const Character& character, CellMap& characterPositions, int cellSize)
{
	characterPositions.insert(make_pair(CellIndex(character.x,character.y, cellSize),character));
}

bool canSeeAnotherCharacter (const Character& character, const CellMap& characterPositions, int cellSize){

	CellIndex base(character.x, character.y, cellSize);
	CellIndex check(character.x, character.y, cellSize);

	for(int i=0; i< 9; i++)
	{
		check.i = base.i-1+i%3;
		check.j = base.j-1+i/3;

		auto iterate = characterPositions.equal_range(check);

		long tempCellSize = long(cellSize) * long(cellSize);

		while(iterate.first != iterate.second)
		{
			if(!(iterate.first->second == character))
			{
			if(character.distanceSq(iterate.first->second) <= tempCellSize)
				return true;
			}
			iterate.first++;
		}


	}
	return false;

}
