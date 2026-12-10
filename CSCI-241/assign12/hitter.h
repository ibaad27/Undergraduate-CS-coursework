/************************************************
hitter.h

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#ifndef HITTER_H
#define HITTER_H

#include "player.h"

class hitter : public player {
public:
    hitter(const std::string& name, int number, int hits, int at_bats);

    void print_stats() const override;

private:
    int hits;
    int at_bats;
};

#endif
