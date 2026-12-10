/************************************************
hitter.cpp

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#include "hitter.h"
#include <iostream>
#include <iomanip>

hitter::hitter(const std::string& name, int number, int hits, int at_bats) 
    : player(name, number), hits(hits), at_bats(at_bats) {}

void hitter::print_stats() const 
{
    std::cout << std::right << std::setw(2) << get_number() << "    "
              << std::left << std::setw(21) << get_name()
              << std::right << std::setw(6) << hits
              << std::setw(7) << at_bats
              << std::fixed << std::setprecision(3) << std::setw(9) << static_cast<double>(hits) / at_bats << std::endl;
}
