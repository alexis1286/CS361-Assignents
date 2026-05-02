#include "extraction.h"
#include <algorithm>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

/**
 * Examine an xpath step of the form "/tagName[k]" and pull out the tagname
 * and index. The index part may be omitted, in which case it is assumed to
 * be 1.
 * 
 * @param xpathStep the string containing one step in an xpath.
 * @param tagName the tag name that must be matched in the step (output)
 * @param index the index of the desired child with that tagName (output)
 */
void interpretXPathStep(string xpathStep, string &tagName, unsigned &index)
{
    index = 1;
    tagName = xpathStep;
    if (tagName.size() > 0 && tagName[0] == '/')
        tagName = tagName.substr(1); // discard the '/'
    string::size_type indexStart = xpathStep.find('[');
    if (indexStart != string::npos)
    {
        string::size_type indexStop = xpathStep.find(']');
        index = stoi(xpathStep.substr(indexStart+1, indexStop - indexStart - 1));
        tagName = tagName.substr(0, indexStart);
    }
}

/**
 * Find a node in an XML tree usign a subset of XPATH:
 *   /tag1[k1]/tag2[k2]/.../tagn[kn]
 * Each tagi is an XML tag name. The [ki] give an integer index indicating
 * which child with the given tag name should be selected. The "[ki]"  portion
 * may be omitted when ki==1.
 * 
 * @param root the root of the tree from which the selection should be made
 * @param xpath the path to follow in selectign the desired node.
 * @return the desired node from within the tree, or nullptr if no node matching
 *         the given path can be found.
 */
Node *selectByPath(Node *root, std::string xpath)
{
	if (xpath[0] == '/')
	        xpath = xpath.substr(1);

	    int q = xpath.find('/');
	    if (q == -1)
	        return root;

	   xpath = xpath.substr(q+1);
	   q = xpath.find('/');

	   string tag;
	   unsigned indexXpath;
	   interpretXPathStep(xpath.substr(0, q), tag, indexXpath);

	   bool test = false;
	   unsigned counter = 0;
	   for (Node *child : root->children)
	   {
	    if (child->label == tag && ++counter==indexXpath)
	     {
	        root = child;
	        test = true;
	     }
	  }
  if (!test)
	  return nullptr;

  return selectByPath(root, xpath);

}



/**
 *  Given an XML (sub)tree, extract and concatenate the text leaves from
 *  that tree in the order they would be encountered in an XML listing,
 *  separating text from different leaf nodes by one or more blanks.
 * 
 * @param tree the root of the tree from which the text is to be extracted.
 */
std::string extractText(const Node *tree)
{

	string childrentest = "";

	if(tree != nullptr)
	{
		for(auto item : tree->children)
		if(item ->isAnElement)
		{

			childrentest = childrentest + " " + extractText(item);
			//contains the name of the element
		}
		else
		{
			childrentest = childrentest + " " + item->label;
			//add leaf text
		}
	}
	return childrentest;
	//return the text
	//	return "";
}


/*
this code also works

#include "extraction.h"
#include <algorithm>
#include <vector>
#include <string>
#include <iostream>

using namespace std;

*
 * Examine an xpath step of the form "/tagName[k]" and pull out the tagname
 * and index. The index part may be omitted, in which case it is assumed to
 * be 1.
 *
 * @param xpathStep the string containing one step in an xpath.
 * @param tagName the tag name that must be matched in the step (output)
 * @param index the index of the desired child with that tagName (output)

void interpretXPathStep(string xpathStep, string &tagName, unsigned &index)
{
    index = 1;
    tagName = xpathStep;
    if (tagName.size() > 0 && tagName[0] == '/')
        tagName = tagName.substr(1); // discard the '/'
    string::size_type indexStart = xpathStep.find('[');
    if (indexStart != string::npos)
    {
        string::size_type indexStop = xpathStep.find(']');
        index = stoi(xpathStep.substr(indexStart+1, indexStop - indexStart - 1));
        tagName = tagName.substr(0, indexStart -1 );
    }
}

*
 * Find a node in an XML tree usign a subset of XPATH:
 *   /tag1[k1]/tag2[k2]/.../tagn[kn]
 * Each tagi is an XML tag name. The [ki] give an integer index indicating
 * which child with the given tag name should be selected. The "[ki]"  portion
 * may be omitted when ki==1.
 *
 * @param root the root of the tree from which the selection should be made
 * @param xpath the path to follow in selectign the desired node.
 * @return the desired node from within the tree, or nullptr if no node matching
 *         the given path can be found.

Node *selectByPath(Node *root, std::string xpath)
{


	if(root ->isAnElement == false)
	{
		int more=xpath.find("/",1);
		if(more != -1)
			return nullptr;
		else
			return root;
	}
	else
	{
		string tagName;
		unsigned index;

		int more = xpath.find("/",1);
		if(more == -1)
		{
			interpretXPathStep(xpath,tagName, index);
			if(root->label ==tagName)
			{
				return root;
			}
			else
				return nullptr;
		}
		else
		{
			int more = xpath.find("/",1);
			xpath = xpath.substr(more);
			more = xpath.find("/",1);

			string xpathStep;
			if(more != -1)
				xpathStep = xpath.substr(0,more);
			else
				xpathStep = xpath;

			interpretXPathStep(xpathStep, tagName, index);
			bool flag = false;
			unsigned i =1;
			for (Node* child : root->children)
			{
				if(child->label ==tagName)
				{
					if(i == index)
					{
							flag =true;
							root = child;
							root = selectByPath(root, xpath);
							i=0;
				}
				else
					i++;
					//index
			}
		}
		if(flag == false)
		{
			return nullptr;
		}
		else
			return root;

		}

	}
}



*
 *  Given an XML (sub)tree, extract and concatenate the text leaves from
 *  that tree in the order they would be encountered in an XML listing,
 *  separating text from different leaf nodes by one or more blanks.
 *
 * @param tree the root of the tree from which the text is to be extracted.

std::string extractText(const Node *tree)
{
  //*** To be implemented

	string childerntest = "";

	if(tree != nullptr)
	{
		for(auto item : tree->children)
		if(item ->isAnElement)
		{

			childerntest = childerntest + " " + extractText(item);
			//contains the name of the element
		}
		else
		{
			childerntest = childerntest + " " + item->label;
			//add leaf text
		}
	}
	return childerntest;
	//return the text
	//	return "";
}*/
