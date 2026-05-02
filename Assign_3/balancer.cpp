#include <iostream>
#include <string>
#include <stack>
#include "balancer.h"


using namespace std;


Balancer::Balancer():check(1)
{
// tagStatus = 1;
}


void Balancer::tag(std::string atag){

	int type;
	std::string atag2;
	 int a =atag.find("</", 0);
	 int b =atag.find("/>", 0);

	if(a == 0)
	{
		type = 1;
		atag.erase(1,1);
	}
	else if(b != -1)
		return;
	else
	{
		type = 0;
		int space = atag.find(" ", 0);
		if(space != -1)
		{
				atag2 = atag.substr(0,space);
				atag2 += '>';
		}
		else
			atag2 = atag;

	}

	if(type == 0){

		htmlTag.push(atag2);
		check = 0;
	}
	else if (type == 1)
	{

		if(!htmlTag.empty() && atag == htmlTag.top())
		{
			htmlTag.pop();
			if(!htmlTag.empty())
				check = 0;
			else
				check = 1;
		}
		else if(!htmlTag.empty() && atag != htmlTag.top())
			check = -1;
		else
			check = -1;

	}



}


int Balancer::status() const{

	return check;
}

