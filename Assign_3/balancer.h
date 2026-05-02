#ifndef BALANCER_H
#define BALANCER_H

#include <string>
#include <stack>
#include <algorithm>

class Balancer {
private:
	std::stack<std::string> htmlTag;
	int check;
public:

Balancer();


void tag(std::string atag);

int status() const;


};
#endif












//one of the tests checks for default constructor might not need


//push opening tags onto the stack, when u get closing tags pop them off it has to be in order tho
//put the tag on the string into the tag, try to caompe and then pop off IF they equal each other
//endpose
//take the arrows off with substring
//atag.find()
//singleton tags doesnt have them on the stack atm, only using the stack for opening and closing
