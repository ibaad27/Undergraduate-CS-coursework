/************************************************
player.h

		Assignment 12
		
created by Syed Mohammmed Ibaad Ul Haq
************************************************/

#ifndef PLAYER_H
#define PLAYER_H

#include <string>

class player {
public:
    player(const std::string& name, int number);
    virtual ~player();

    std::string get_name() const;
    int get_number() const;

    virtual void print_stats() const = 0;

private:
    std::string name;
    int number;
};

#endif
