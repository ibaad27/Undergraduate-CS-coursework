/************************************************
pitcher.cpp

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#include "pitcher.h"
#include <iostream>
#include <iomanip>

pitcher::pitcher(const std::string& name, int number, int earned_runs, int innings_pitched) 
    : player(name, number), earned_runs(earned_runs), innings_pitched(innings_pitched) {}

void pitcher::print_stats() const 
{
    double era = static_cast<double>(earned_runs) / innings_pitched * 9;
    std::cout << std::right << std::setw(2) << get_number() << "    "
              << std::left << std::setw(21) << get_name()
              << std::right << std::setw(6) << earned_runs
              << std::setw(7) << std::fixed << std::setprecision(0) << innings_pitched
              << std::fixed << std::setprecision(2) << std::setw(9) << era << std::endl;
}
