/************************************************
pitcher.h

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#ifndef PITCHER_H
#define PITCHER_H

#include "player.h"

class pitcher : public player {
public:
    pitcher(const std::string& name, int number, int earned_runs, int innings_pitched);

    void print_stats() const override;

private:
    int earned_runs;
    double innings_pitched;
};

#endif
