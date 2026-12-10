/***********************************************************
scc.h

		Assignment 9
		
created by Syed Mohammed Ibaad Ul Haq
************************************************************/

#ifndef SCC_H
#define SCC_H
#include <sstream>
#include <iostream>
using std::istringstream;

/**
 * Symbol table entry.
 */
struct table_entry
{
    int symbol; 
    char type;                   
    int location;    
};

/**
 * Simple compiler.
 */
class scc
{
	

	private:
		
		
	static const int MEMORY_SIZE = 100;
    static const int SYMBOL_TABLE_SIZE = 1000;
    
    // Data members.
    int memory[MEMORY_SIZE];
    int data[MEMORY_SIZE];
    int ndata = 0;
    
    table_entry symbol_table[SYMBOL_TABLE_SIZE];
    int flags[MEMORY_SIZE];
    
    int next_instruction_addr = 0;
    int next_const_or_var_addr = MEMORY_SIZE - 1;
    int next_symbol_table_idx = 0;
    
    // Add additonal private member functions as desired.
    void memory_check() const;
    void data_check() const;
    void stack_space_check(int location) const;
    int get_symbol_location(const std::string &token);
    int search_symbol_table(int symbol, char type) const;
     void handle_print(istringstream& ss);
    void handle_input(istringstream&);
    void handle_data(istringstream&);
    void handle_goto(istringstream&);
    void handle_if_goto(istringstream&);
    void handle_let(istringstream&, const std::string&);
    void handle_end();
    
    
    public:
    
    // Data members.
    
    
    // Member functions.
    scc();
    void first_pass();
    void second_pass();
    void print_program() const;
    
};
#endif
