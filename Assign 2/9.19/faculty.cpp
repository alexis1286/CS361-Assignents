#include <cassert>
#include "faculty.h"
#include <string>
#include <utility>

using namespace std;


//const unsigned Faculty::MAXSECTIONS = 150;
/**
   * Construct a Faculty object with empty name and no course sections.
   */
Faculty::Faculty()
: name(), numberOfSections(0),sections()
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
		sections.push_back(sect);
	}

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
std::ostream& operator << (std::ostream& out, const Faculty& fac)
{

	 out << fac.getName() << "n";
	 bool first =true;
	 for(const Section& sect: fac)
	 {
		if(!first)
		{
			 out << "    " << sect << endl;
		}
		first = false;
		out << sect;
	 }
	 return out;


	 }




//	 out << fac.getName() << "n";
//	    for (unsigned i = 0; i < fac.numSections(); ++i)
//	    {
//	        const Section& sect = fac.getSection(i);
//	        out << "    " << sect << endl;
//	    }
//	    return out;




bool Faculty::operator < (const Faculty& fac) const
	{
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
	    return true;



//	    for (unsigned i = 0; i < numberOfSections; ++i)
//	        if (!(sections[i] == fac.sections[i]))
//	            return sections[i] < fac.sections[i];
//	    return false;
	}



bool Faculty::operator == (const Faculty & fac)const{
//might be right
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

	    //for (unsigned i = 0; i < numberOfSections; ++i)
//	        if (!(sections[i] == fac.sections[i]))
//	            return false;
//	    return true;
}

