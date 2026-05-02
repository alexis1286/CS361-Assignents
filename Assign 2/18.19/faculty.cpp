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
:name(theName),numberOfSections(),sections(seq.begin(), seq.end())
 {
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
	//this->sections.push_back(sect);
	//this->numberOfSections += 1;
	sorting();


	/*this->sections.push_back(sect);
	this->numberOfSections += 1;
	std::list<Section> temp (sections.begin(), sections.end());

	sort(temp.begin(), temp.end());
	auto pos =sections.begin();
	for(const Section& sections: temp)
	{
		*pos = sections;
		++pos;
	}*/


	/*unsigned N = sections.size();
	assert (numberOfSections < N);
	   sections[numberOfSections] = sect;
	    int k = numberOfSections;
	    while (k > 0 && sections.begin() < sections.end())
	    {
	        Section temp = sections.begin();
	        sections.begin() = sections.end();
	        sections.end() = temp;
	        --k;
	    }
	    ++numberOfSections;*/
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

//unsigned int N = sections.size();
//	assert (numberOfSections < N);
//	    //sections[numberOfSections] = sect;
//	    sections.push_back(sect);
//	    ++numberOfSections;
//	int i =0;
//			assert (numberOfSections < N);
//			 sections.push_back(sect);
//		    ++numberOfSections;
//
//		    i = numberOfSections -1;
//		    const_iterator it;
//		    it = sections.begin();
//		    while(i > 0 && it < sections.end())
//		    {
//
//		    	//swap(sections[i], sections[i-1]);
//		    	sections.push_back(sect);
//		    	--i;
//
//		    }




/**
 *  Print a faculty member name, followed, one per line, by the sections associated
 *  with this faculty member;
 */

const Section& Faculty::getSection(unsigned sectionNum) const
{
	assert(sectionNum < numberOfSections);
	auto pos = std::next(sections.begin(), sectionNum);
	return *pos;

}
std::ostream& operator << (std::ostream& out, const Faculty& fac)
{

	 out << fac.getName() << "n";
	 for(unsigned i = 0; i < fac.numSections(); i++)
	 {
		 const Section& sect = fac.getSection(i);
		 out << "    " << sect << endl;
	 }
	 return out;


	// bool first =true;

	 //for(const Section& sect: fac)
	 //{
	//	if(!first)
	//	{
	//		 out << "    " << sect << endl;
	//	}
	 //}
	 //return out;


	 }


bool Faculty::operator < (const Faculty& fac) const
	{


/*
	if(name < fac.name)
	{
		return true;
	}
	else if (name == fac.name)
	{
		return (this->numberOfSections < fac.numberOfSections);
	}
	return false;
	*/

	using namespace std::rel_ops;
	if (name != fac.name)
	        return name < fac.name;
	    if (sections.size() != fac.sections.size())
	        return sections.size() < fac.sections.size();
	    std::list<Section>::const_iterator ileft = sections.begin();
	    std::list<Section>::const_iterator iright = fac.sections.begin();
	    while(ileft != sections.end())
	    {
	    	if(*ileft != *iright)
	    		return *ileft <*iright;
	    	++ileft;
	    	++iright;
	    }
	    return false;


//	    for (unsigned i = 0; i < numberOfSections; ++i)
//	        if (!(sections[i] == fac.sections[i]))
//	            return sections[i] < fac.sections[i];
//	    return false;
	}



bool Faculty::operator == (const Faculty & fac)const{
//might be right

/*
	using namespace std::rel_ops;
	if(this->numSections() != fac.numSections() || name != fac.name)
	{
		return false;
	}
	auto pos = fac.sections.begin();
	for(auto i = this ->sections.begin(); i != this->sections.end(); i++)
	{
		if(*i != *pos)
		{
			return false;
		}
		++pos;
	}
	return true;
	*/


	using namespace std::rel_ops;
	 if (name != fac.name)
	        return false;
	    if (sections.size() != fac.sections.size())
	        return false;
	    std::list<Section>::const_iterator ileft = sections.begin();
	    std::list<Section>::const_iterator iright = fac.sections.begin();
	    while(ileft != sections.end())
	    {
	    	if(*ileft != *iright)
	    		return false;
	    	++ileft;
	    	++iright;
	    }
	    return true;

}
