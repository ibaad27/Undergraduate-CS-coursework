/************************************************************

Syed Mohammed Ibaad Ul haq

Section 2

implementation of XML parsing functions
*************************************************************/

#include <iostream>
#include <string>
#include <algorithm>
#include <fstream>
#include <map>

#include "nodes.h" // supplied node declarations
#include "bintree.h"
#include "xml.h"


//convert an xml_element to a string representation
std::string to_string(const xml_element& element, bool opening) {


	if (element.attrs.empty())
	{
		
		if (element.type == plain) 
		{ 
		return element.fulltext; 
		}


		if (element.type == tag && opening == true) 
		{ 
		return "<" + element.name + ">" ;
		}

		if (element.type == tag && opening == false) 
		{ 
		return "</" + element.name + ">"; 
		}

	
		return "test";

	}

	string total;
	for (auto it = element.attrs.begin(); it != element.attrs.end(); ++it) {
		total += it->first + "=" + '"' + it->second + '"' + " ";
	}
	return "<tag2 " + total + ">";
}

std::vector <XMLNODE*> xml_find_by_name(XMLNODE* root, const std::string& name) {
	
	return {};
}

std::vector <XMLNODE*> xml_find_with_attr(XMLNODE* root, const std::string& attrname) {
	
	return {};
}

int xml_add_node(const xml_element& element, xml_tree_state& state, bool verbose) {

	return 1000;
}

int xml_close_tag(const std::string name, xml_tree_state& state, bool verbose) {
	
	return 1000;
}

int xml_handle_plaintext(std::string& plaintext, xml_tree_state& state, bool verbose) {
	
	
	
	return 1000;
}

int xml_handle_attributes(const std::string& input, std::map<std::string, std::string>& attrs, bool verbose) {
	
	return 0;
}

int xml_handle_tag(std::string& tagstring, xml_tree_state& state, bool verbose) {
	
	return 1000;
}

void xml_print_subtree(XMLNODE* root, std::ostream& ost) {
	
}
