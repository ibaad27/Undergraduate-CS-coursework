/************************************************
print.cpp

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#include "player.h"
#include "hitter.h"
#include "pitcher.h"
#include <vector>
#include <iostream>

void print_hitters(const std::vector<player*>& roster) 
{
    for (const auto& p : roster) 
	{
        const hitter* ht = dynamic_cast<const hitter*>(p);
        if (ht) {
            ht->print_stats();
        }
    }
}

void print_pitchers(const std::vector<player*>& roster) 
{
    for (const auto& p : roster) 
	{
        const pitcher* pt = dynamic_cast<const pitcher*>(p);
        if (pt) {
            pt->print_stats();
        }
    }
}
