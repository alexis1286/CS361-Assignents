#include <cassert>
#include "faculty.h"

using namespace std;


const unsigned Faculty::MAXSECTIONS = 150;
/**
   * Construct a Faculty object with empty name and no course sections.
   */
Faculty::Faculty()
: name(), numberOfSections(0), sections(new Section[MAXSECTIONS])
{
}

/**
   * Construct a faculty member with the given name and no course sections.
   * 
   * @param theName  name to give to this faculty member
   */
Faculty::Faculty(std::string theName)
: name(theName), numberOfSections(0), sections(new Section[MAXSECTIONS])
{
}

/**
   * Retrieve the sectionNum_th section associated with this faculty member
   * 
   * @param sectionNum identifies the section to be retrieved.
   * @return the desired section
   * @pre sectionNum < numSections()  
   */
const Section& Faculty::getSection(unsigned sectionNum) const
{
    assert (sectionNum < numberOfSections);
    return sections[sectionNum];
}


/**
   *  Add a section to the list for this faculty member. Sections are kept ordered
   *  by course number and CRN.
   * 
   * @param sect a course section
   */
void Faculty::add(const Section &sect)
{
    assert (numberOfSections < MAXSECTIONS);
    sections[numberOfSections] = sect;
    ++numberOfSections;
}



/**
 *  Print a faculty member name, followed, one per line, by the sections associated
 *  with this faculty member;
 */
std::ostream& operator<< (std::ostream& out, const Faculty& fac)
{
    out << fac.getName() << "\n";
    for (unsigned i = 0; i < fac.numSections(); ++i)
    {
        const Section& sect = fac.getSection(i);
        out << "    " << sect << endl;
    }
    return out;
}

