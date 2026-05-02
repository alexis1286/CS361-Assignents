#include <cassert>
#include "faculty.h"
#include <string>
#include <utility>
#include <algorithm>
#include <vector>

using namespace std;


//const unsigned Faculty::MAXSECTIONS = 150;
/**
   * Construct a Faculty object with empty name and no course sections.
   */
Faculty::Faculty()
: name(), numberOfSections(0)
{
}

/**
   * Construct a faculty member with the given name and no course sections.
   * 
   * @param theName  name to give to this faculty memberWest Haven
   */
Faculty::Faculty(std::string theName)
: name(theName), numberOfSections(0)
{
}

Faculty::Faculty (std::string theName, std::initializer_list<Section> seq)
:name(theName)
{
    for(auto it = seq.begin(); it!=seq.end(); ++it){

        sections.push_back(*it);
    }
    numberOfSections = sections.size();
    sections.sort();
}
/**
   * Retrieve the sectionNum_th section associated with this faculty member
   * 
   * @param sectionNum identifies the section to be retrieved.
   * @return the desired section
   * @pre sectionNum < numSections()  
   */

/**
   *  Add a section to the list for this faculty member. Sections are kept ordered
   *  by course number and CRN.
   * 
   * @param sect a course section
   */
void Faculty::add(const Section &sect)
{

	for(Section& sec: sections)
	{
		if(sec == sect)
		return;
	}
	sections.push_back(sect);
	++numberOfSections;
	sorting();

	}

unsigned Faculty::size() const
{
	return numberOfSections;
}

void Faculty::sorting()
{
		vector<Section> sec (sections.begin(),sections.end());
		sort(sec.begin(),sec.end());
		auto i =sections.begin();
		for(const Section& sections: sec)
		{
			*i =sections;
			++i;
		}

}




/**
 *  Print a faculty member name, followed, one per line, by the sections associated
 *  with this faculty member;
 */

const Section& Faculty::getSection(unsigned sectNum) const
{
	assert(sectNum < numberOfSections);
	auto pos = std::next(sections.begin(), sectNum);
	return *pos;

}

std::ostream& operator << (std::ostream& out, const Faculty& pos)
{

	 out << pos.getName() << "n";
	 for(unsigned i = 0; i < pos.numSections(); i++)
	 {
		 const Section& sect = pos.getSection(i);
		 out << "    " << sect << endl;
	 }
	 return out;

 }


bool Faculty::operator < (const Faculty& fac) const
	{

	using namespace std::rel_ops;
	if (name != fac.name)
	        return name < fac.name;
	    if (sections.size() != fac.sections.size())
	        return sections.size() < fac.sections.size();
	    std::list<Section>::const_iterator il = sections.begin();
	    std::list<Section>::const_iterator ir = fac.sections.begin();
	    while(il != sections.end())
	    {
	    	if(*il != *ir)
	    		return *il <*ir;
	    	++il;
	    	++ir;
	    }
	   return false;


	}



bool Faculty::operator == (const Faculty & fac)const
		{
	using namespace std::rel_ops;
	 if (name != fac.name)
	        return false;
	    if (sections.size() != fac.sections.size())
	        return false;
	std::list<Section>::const_iterator il = sections.begin();
	 std::list<Section>::const_iterator ir = fac.sections.begin();
	    while(il != sections.end())
	    {
	    	if(*il != *ir)
	   return false;
	    	++il;
	    	++ir;
	    }
	 return true;

}










