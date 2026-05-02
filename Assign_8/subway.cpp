#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

using namespace std;


struct Subway {
  bool** connected; // 2D array, connected[i][j] is true iff stations i
	                // and j are connected by a direct line.
  int nStations;

  Subway (int N);

private:
  // No copying allowed
  Subway (const Subway&) {}
  void operator= (const Subway&) {}
};


Subway::Subway(int N)
{
  nStations = N;
  connected = new bool*[N];
  for (int i = 0; i < N; ++i)
	{
	  connected[i] = new bool[N];
	  fill_n (connected[i], N, false);
	}
}

unsigned long long int callCounter = 0;
void report (int dest, int k)
{
  ++callCounter;
  // Uncomment the following statement if you want to get a feel 
  // for how many times the same subproblems get revisited
  // during the recursive solution.
  cerr << callCounter << ": (" << dest << "," << k << ")" << endl;
}


/**
 * Count the number of ways we can go from station 0 to station destination
 * traversing exactly nSteps edges.
 */
unsigned long long int tripCounter (const Subway& subway, int destination, int nSteps)
{
  vector<vector<unsigned long long int>> v;
  vector<unsigned long long int> rows;

  rows.resize(subway.nStations);
  for(int z=0; z <=nSteps; z++)
  {
	  v.push_back(rows);
  }

  v[0][0]=1;  //base case

  for(int i=1; i < nSteps +1; i++) //tickets
  {
	  for (int j = 0; j < subway.nStations; j++) //station ur comapring to
	  {
			  for (int k=0; k < subway.nStations; k++) //other station
			  {
				  if (subway.connected[k][j])
				  {
					  v[i][k] += v[i - 1][j]; //update the matrix
				  }
			  }
		  }
	  }
  return v[nSteps][0];
  }



// Read the subway description and
// print the number of possible trips.
void solve (istream& input)
{
  int N, k;
  input >> N >> k;
  Subway subway(N);
  int station1, station2;
  while (input >> station1)
	{
	  input >> station2;
	  subway.connected[station1][station2] = true;
	  subway.connected[station2][station1] = true;
	}
  cout << tripCounter(subway, 0, k) << endl;
  // For illustrative/debugging purposes
  cerr << "Recursive calls: " << callCounter << endl;
}




int main (int argc, char** argv)
{
  if (argc > 1) 
	{
	  ifstream in (argv[1]);
	  solve (in);
	}
  else
	{
	  solve (cin);
	}
  return 0;
}

