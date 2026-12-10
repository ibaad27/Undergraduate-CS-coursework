/************************************************
player.cpp

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#include "player.h"

player::player(const std::string& name, int number) : name(name), number(number) {}

player::~player() {}

std::string player::get_name() const 
{
    return name;
}

int player::get_number() const
{
    return number;
}
