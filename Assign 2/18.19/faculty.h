

#ifndef FACULTY_H
#define FACULTY_H

#include <iostream>
#include <list>
#include <string>
#include "section.h"
#include <initializer_list>


class Faculty {
private:

  //** You must not change the private data members of this class, nor
  //** may you add additional data members.
  //**
  //** You may add private functions if you wish.


  std::string name;      //!< The name of the faculty member
  unsigned numberOfSections;  //!< Number of course sections being taught by this faculty member
  std::list<Section> sections;     //!< List of sections being taught by this faculty member

public:
  //** You may alter the public interface but it must continue to
  //** compile with the existing, unaltered application code and
  //** test code.
typedef std::list<Section>::const_iterator const_iterator;
typedef const_iterator iterator;
  /**
   * Construct a Faculty object with empty name and no course sections.
   */
  Faculty();

  Faculty(std::string theName,std::initializer_list<Section>);


  template<typename Iterator>
  Faculty (std::string theName, Iterator start, Iterator stop);


  /**
   * Construct a faculty member with the given name and no course sections.
   * 
   * @param theName  name to give to this faculty member
   */
  Faculty(std::string theName);

  /**
   * Get the name of the faculty member.
   * 
   * @return the name
   */
  std::string getName() const {return name;}

  /**
   * Set the name of the faculty member.
   * 
   * @param theName the name to give to this faculty member.
   */
  void setName (std::string theName) {name = theName;}

  /**
   * How many sections are associated with this faculty member?
   * 
   * @return number of sections
   */
  unsigned numSections() const { return numberOfSections; }
  
  /**
   *  Add a section to the list for this faculty member. Sections are kept ordered
   *  by course number and CRN.
   * 
   * @param sect a course section
   * @pre numSections() < MAXSECTIONS
   */
  void add (const Section& sect);
unsigned size() const;
  void sorting();
  const Section& getSection (unsigned sectionNum) const;
  /**
   * Retrieve the sectionNum_th section associated with this faculty member
   * 
   * @param sectionNum identifies the section to be retrieved.
   * @return the desired section
   * @pre sectionNum < numSections()  
   */
  //const Section& getSection (unsigned sectionNum) const;

  	iterator begin(){return sections.begin();}
  	const_iterator begin() const {return const_iterator(sections.begin());}
  	iterator end(){return sections.end();}
  	const_iterator end() const {return const_iterator(sections.end());}

  /**
   * Used by the instructor for testing purposes.
   */
bool sanityCheck() const;
// const Faculty& operator = (const Faculty &fac);
    bool operator < (const Faculty& fac) const;
    bool operator == (const Faculty& fac) const;
  //  ~Faculty();

//
//    Faculty::iterator Faculty::begin()
//    {
//    	return sections.begin();
//    }
//
//    Faculty::iterator Faculty::end()
//    {
//    	return sections.end();
//    }
//
//    Faculty::const_iterator Faculty::begin() const
//    {
//    	return sections.begin();
//    }
//    Faculty::const_iterator Faculty::end() const
//    {
//    	return sections.end();
//    }

};

/**
 *  Print a faculty member name, followed, one per line, by the sections associated
 *  with this faculty member;
 */

std::ostream& operator<< (std::ostream& out, const Faculty& a);

template <typename Iterator>
Faculty::Faculty (std::string theName, Iterator start, Iterator stop)
:name(theName)
 {
	for(auto i = start; i != stop; ++i)
	{
		this->sections.push_back(*i);
	}
		this->numberOfSections = this->sections.size();

//	for(auto it = start;it != stop; it++)
//	{
//		++numberOfSections;
//	}
 }

#endif


