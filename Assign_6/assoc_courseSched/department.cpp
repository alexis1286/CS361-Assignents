#include <cassert>
#include <string>
#include "section.h"
#include "department.h"
#include <set>
#include <map>

using namespace std;

Department::Department()
{

}

void Department::teaches (string facultyName, const  Section& section)
{

	if (name.find(facultyName) != name.end()){
		mapper[facultyName].insert(section);
	}

}


int Department::numFaculty() const
{
	 int size = name.size();
		    return size;
}



void Department::addFaculty (const string& facName)
{

	name.insert(facName);

}

std::set<Section> Department::taughtBy (std::string facultyName)
{


	return mapper[facultyName];


}


