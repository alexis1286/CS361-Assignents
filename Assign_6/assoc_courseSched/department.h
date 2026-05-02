#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <cassert>
#include <string>

#include "section.h"
#include <set>
#include <map>

using namespace std;


class Department {
  // Declare the appropriate data members you need here.
  // You may NOT use arrays, vectors, lists, deques, or other
  // sequential structures. Focus on the associative containers.


public: 
  //** You may alter the public interface but it must continue to
  //** compile with the existing, unaltered application code and
  //** test code.

  // Rewrite the typedef below using an appropriate iterator type.
		set<string> name;
		map<string, set<Section>> mapper;

		int numfac;
		Section* classInfo;


	typedef set<string>::const_iterator const_iterator;
	typedef set<string>::const_iterator it;




   Department();

    /**
     * Add a new faculty member with the indicated
     * name. Duplicates are ignored.
     * 
     * @param facName name of the faculty member to find or add
     */
   void addFaculty (const string& facName);

   /**
    * number of faculty in the dept. 
    */
   int numFaculty() const;

   // Provide access to faculty names
   const_iterator begin() const {return name.begin();}
   const_iterator end() const {return name.end();}

  /**
   * Record the information that this faculty member is teaching a course section.
   * In general, faculty may teach many different sections. If the faculty member is
   * unknown, ignore this call.
   */
   void teaches (std::string facultyName, const  Section& section);

  /**
   * Return the set of courses taught by the indicated faculty member.
   * 
   * @param facultyName name of the faculty member.
   * @returns the set of sections taught by that faculty member. Return an empty
   *          set if the faculty name is unknown.
   */
   std::set<Section> taughtBy (std::string facultyName);


};

#endif
