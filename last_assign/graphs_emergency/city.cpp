#include "city.h"
#include <algorithm>
#include <iostream>
#include <queue>

using namespace std;


City::City() 
{

}


void City::addRoad(Intersection intersection1, Intersection intersection2, unsigned time, bool pothole) 
{
    unsigned nV = num_vertices(roadMap);
    while (intersection1 >= nV)
        nV = add_vertex(roadMap)+1;
    while (intersection2 >= nV)
        nV = add_vertex(roadMap)+1;
    Road e = add_edge(intersection1, intersection2, roadMap).first;
	/*** Store the time & pothole information for this road. */
}



int City::findFastestRoute(Intersection from, Intersection to, unsigned potholeLimit) const
{
  /*** Your algorithm here */
}


