/***********************************************************
scc.cpp

		Assignment 9
		
created by Syed Mohammed Ibaad Ul Haq
************************************************************/

#include <iostream>
#include <iomanip>
#include <string>
#include <sstream>
#include <cstdlib>
#include <cctype>
#include "sml.h"
#include "scc.h"
#include "inpost.h"

using std::cin;
using std::cout;
using std::endl;
using std::getline;
using std::internal;
using std::istringstream;
using std::noshowpos;
using std::setfill;
using std::setw;
using std::showpos;
using std::string;



scc::scc()
{
    for (int i = 0; i < MEMORY_SIZE; i++)
    {
        memory[i] = DEFAULT;
        flags[i] = -1;
    }
}



/**
 * Performs first pass of compilation.
 */
void scc::first_pass()
{
    string buffer1, buffer2, command;  
    int line_num;

    while (getline(cin, buffer1))
    {
        buffer2 = buffer1;         
        istringstream ss(buffer1);

        
        ss >> line_num;

        
        symbol_table[next_symbol_table_idx].symbol = line_num;
        symbol_table[next_symbol_table_idx].type = 'L';
        symbol_table[next_symbol_table_idx].location = next_instruction_addr;
        next_symbol_table_idx++;

        
        ss >> command;

        
        if (command == "input")
        {
           
            handle_input(ss);
        }
        else if (command == "data")
        {
            
            handle_data(ss);
        }
        else if (command == "let")
        {
            
        	handle_let(ss, buffer2);
	}
        else if (command == "goto")
        {
            
        	handle_goto(ss);
        }
        else if (command == "if")
        {
            
            handle_if_goto(ss);
        }
        else if (command == "print")
        {
            
            handle_print(ss);
        }
        else if (command == "end")
        {
            
            handle_end();
        }
        else // for rem
        {
            
        }
    }
}



/**
 * Performs second pass of compilation.
 */
void scc::second_pass()
{
    int index;
    
   
    int stack_start = next_const_or_var_addr - 1;
    
    
    for (int i = 0; i < next_instruction_addr; i++)
    {
        
        if (flags[i] != -1)
        {
            if (flags[i] > 0)
            {
                
                index = search_symbol_table(flags[i], 'L');
                memory[i] += symbol_table[index].location;
            }
            else if (flags[i] == -2)
            {
                
                memory[i] += next_const_or_var_addr;
                
            }
            else if (flags[i] < -2)
            {
                
                stack_space_check(stack_start-(-3-flags[i]));
                memory[i] += stack_start-(-3-flags[i]);
            }
        }
    }

}



/**
 * Prints memory and data for the compiled SML program.
 */
void scc::print_program() const
{
    cout << setfill('0') << internal << showpos;

    
    for (int i = 0; i < MEMORY_SIZE; i++)
        cout << setw(5) << memory[i] << endl;

   
    cout << -99999 << endl;

	cout << noshowpos;

    
    for (int i = 0; i < ndata; i++)
        cout << data[i] << endl;
}


/*
checks if memory usage has exceeded.
the program then exits with an error code if memory usafe is exceeded.
 
@param none
@return none
*/
void scc::memory_check() const
{
    if (next_instruction_addr >= MEMORY_SIZE || 
        next_instruction_addr > next_const_or_var_addr)
    {
        cout << "*** ERROR: ran out of Simplesim memory ***\n";
        exit(1);
}
}



/*
checks if the number of data lines has
exceeded the predefined memory size. 
the program then exits with
an error code if there are too many data lines.
 
@param none
@return none
*/
void scc::data_check() const
{
    if (ndata >= MEMORY_SIZE)
    {
        cout << "*** ERROR: too many data lines ***\n";
        exit(1);
    }
}



/*
checks if there is sufficient stack space. 
the program then exits with an error code if there is insuffiecient stack space.
 
@param location: the location to check for stack space.
@return none
*/
void scc::stack_space_check(int location) const
{
    
    if (location >= next_instruction_addr)
    {
        cout << "*** ERROR: insufficient stack space ***\n";
        exit(1);
    }
}



/*
gets the location of a constant or variable, and add it
to the symbol table and memory if needed.
 
@param token: symbol to locate.
@return symbol's location.
*/
int scc::get_symbol_location(const std::string& token)
{
    int location, symbol;
    char type;

    

    if (islower(token[0]))
    {
        
        symbol = token[0];
        type = 'V';
    }
    else
    {
        
        symbol = stoi(token);
        type = 'C';
    }
    
     //search for this symbol in the symbol table
    int index = search_symbol_table(symbol, type);

    if (index == -1)
    {
        
        
        
        location = next_const_or_var_addr;

        //add symbol to symbol table
        symbol_table[next_symbol_table_idx].symbol = symbol;
        symbol_table[next_symbol_table_idx].type = type;
        symbol_table[next_symbol_table_idx].location = location;
        next_symbol_table_idx++;

        
        memory_check();
        if (type == 'V')
            memory[location] = 0;
        else
            memory[location] = symbol;

        next_const_or_var_addr--;
    }
    else
    {
        //get the location in memory
        location = symbol_table[index].location;
    }

    
    
    return location;
}




/**
searches the symbol table for a specific
symbol with the given type.
if no match is found, the function returns -1.

@param symbol: symbol to search
@param type: type of the symbol
@return index of the symbol found, or -1 if not found.
*/
int scc::search_symbol_table(int symbol, char type) const
{
    for (int i = 0; i < next_symbol_table_idx; i++)
    {
        
        if (symbol == symbol_table[i].symbol && type ==
            symbol_table[i].type)
            return i;
    }

    
    return -1;
}



/*
handles the 'input' command  by processing
the input stream and generating the corresponding SML instruction for reading
a value into a variable. 

@param ss: input string stream containing the command and symbol.
@return none
*/
void scc::handle_input(istringstream& ss)
{
    string token;

    
    
    ss >> token;

    
    
    int location = get_symbol_location(token);

    
    memory_check();
    memory[next_instruction_addr] = READ * 100 + location;
    next_instruction_addr++;
}



/*
handles the 'print' command by processing
the input stream and generating the corresponding SML instruction for printing
the value of a variable. 

@param ss: input string stream containing the command and symbol.
@return none
*/
void scc::handle_print(istringstream& ss)
{
    string token;

    
    
    ss >> token;

   
    
    int location = get_symbol_location(token);

    
    memory_check();
    memory[next_instruction_addr] = WRITE * 100 + location;
    next_instruction_addr++;
}

/*
handles the 'data' command by processing
the input stream and adding the specified numeric value to the data array.
 
@param ss: input string stream containing the command and numeric value.
@return none
*/
void scc::handle_data(istringstream& ss)
{
    int num;

    
    ss >> num;

    
    data_check();
    data[ndata] = num;
    ndata++;
}



/*
handles the 'goto' command by processing
the input stream and generating the corresponding SML instruction for branching
to a specified line number. 
 
@param ss: input string stream containing the command and line number.
@return none
*/
void scc::handle_goto(istringstream& ss)
{
	string token;
	int linenum;
	int idx;

	ss >> token;
	linenum = stoi(token);

	idx = search_symbol_table(linenum, 'L');

	if ( idx != -1 )
		{    	
  		memory_check();
   		memory[next_instruction_addr] = BRANCH * 100 + symbol_table[idx].location;
	   	next_instruction_addr++;
		}

	else 
		{
  		memory_check();
   		memory[next_instruction_addr] = BRANCH * 100;
		flags[next_instruction_addr] = linenum;
	   	next_instruction_addr++;		
		}

}



/*
handles the 'if' command by processing
the input stream and generating the corresponding SML instructions 
for conditional branching. 

it compares two operands
and performs the conditional branching based on the result. 
 
@param ss: the input string stream containing the left operand, relational
            operator, right operand, command, and line number.
@return none
 */
void scc::handle_if_goto(istringstream& ss)
{
string lop;
string relop; 
string rop;
string command;
int linenum;
int loc_lop;
int loc_rop;
int idx;

ss >> lop;
ss >> relop;
ss >> rop;
ss >> command;
ss >> linenum;


	loc_lop = get_symbol_location(lop);
	loc_rop = get_symbol_location(rop);



	if ( relop == ">" )
	{
		memory_check();
 		memory[next_instruction_addr] = LOAD * 100 + loc_rop;
		next_instruction_addr++;

	  	memory_check();
 		memory[next_instruction_addr] = SUBTRACT * 100 + loc_lop;
		next_instruction_addr++;

		idx = search_symbol_table(linenum, 'L');

		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHNEG * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}

		else
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHNEG * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;
		}

	}

	else if ( relop == "<" )
	{
		memory_check();
 		memory[next_instruction_addr] = LOAD * 100 + loc_lop;
		next_instruction_addr++;

	  	memory_check();
 		memory[next_instruction_addr] = SUBTRACT * 100 + loc_rop;
		next_instruction_addr++;		

		idx = search_symbol_table(linenum, 'L');

		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHNEG * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}

		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHNEG * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}
	}
	else if ( relop == "==" )
	{
		memory_check();
 		memory[next_instruction_addr] = LOAD * 100 + loc_lop;
		next_instruction_addr++;

	  	memory_check();
 		memory[next_instruction_addr] = SUBTRACT * 100 + loc_rop;
		next_instruction_addr++;		

		idx = search_symbol_table(linenum, 'L');
	
		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHZERO * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}
	
		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHZERO * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}					
	}	
	
	else if ( relop == ">=" )
	{
		memory_check();
 		memory[next_instruction_addr] = LOAD * 100 + loc_rop;
		next_instruction_addr++;

	  	memory_check();
 		memory[next_instruction_addr] = SUBTRACT * 100 + loc_lop;
		next_instruction_addr++;		
		idx = search_symbol_table(linenum, 'L');
		
		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHNEG * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}
	
		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHNEG * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}					
	
		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHZERO * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}
	
		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHZERO * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}					

	}	

	else if ( relop == "<=" )
	{
		memory_check();
 		memory[next_instruction_addr] = LOAD * 100 + loc_lop;
		next_instruction_addr++;

	  	memory_check();
 		memory[next_instruction_addr] = SUBTRACT * 100 + loc_rop;
		next_instruction_addr++;		

		idx = search_symbol_table(linenum, 'L');

		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHNEG * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}

		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHNEG * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}					
	
		if ( idx != -1 )
		{    	
  			memory_check();
   			memory[next_instruction_addr] = BRANCHZERO * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}
	
		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHZERO * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}					
	}	
	
	else if ( relop == "!=" )
	{
		memory_check();
 		memory[next_instruction_addr] = LOAD * 100 + loc_lop;
		next_instruction_addr++;
			
	  	memory_check();
 		memory[next_instruction_addr] = SUBTRACT * 100 + loc_rop;
		next_instruction_addr++;		
			
		idx = search_symbol_table(linenum, 'L');
		
		if ( idx != -1 )
		{    	
  			memory_check();
	   		memory[next_instruction_addr] = BRANCHZERO * 100 + (next_instruction_addr + 2);
			next_instruction_addr++;
	  		memory_check();
   			memory[next_instruction_addr] = BRANCH * 100 + symbol_table[idx].location;
		   	next_instruction_addr++;
		}
	
		else 
		{
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCHZERO * 100 + (next_instruction_addr + 2);
			next_instruction_addr++;
	  		memory_check();
	   		memory[next_instruction_addr] = BRANCH * 100;
			flags[next_instruction_addr] = linenum;
		   	next_instruction_addr++;		
		}					
	
	}
	
}


/*
handles the 'let' command by processing
the input string stream and generating the corresponding SML instructions
for assignment and arithmetic operations. 
 
@param ss: input string stream from which to read
@param s
          
@return none
*/
void scc::handle_let(istringstream& ss, const string& s)
{
string l_operand;

ss >> l_operand;

size_t sub = s.find_first_of("=");
string infix = s.substr(sub + 2, string::npos);
string postfix = convert(infix);

istringstream ss_postfix(postfix);

string operation;

int next_stack_ndx = 0;

while (ss_postfix >> operation)
	{
		if (islower(operation[0]) || isdigit(operation[0]))
		{
			int operation_location = get_symbol_location(operation);

			memory_check();
			memory[next_instruction_addr] = LOAD * 100  + operation_location;
			next_instruction_addr++;

			memory_check();
			memory[next_instruction_addr] = STORE * 100;
 			flags[next_instruction_addr] = -3 - next_stack_ndx;
			next_instruction_addr++;
			next_stack_ndx++;
		}

		else if (operation[0] == '+' || operation[0] == '*')
		{
			memory_check();
                        memory[next_instruction_addr] = LOAD * 100;
			next_stack_ndx--;
			flags[next_instruction_addr] = -3 - next_stack_ndx;
                        next_instruction_addr++;

			memory_check();
			if (operation[0] == '+')
				memory[next_instruction_addr] = ADD * 100;
			else if (operation[0] == '*')
				memory[next_instruction_addr] = MULTIPLY * 100;
			next_stack_ndx--;
			flags[next_instruction_addr] = -3 - next_stack_ndx;
			next_instruction_addr++;

			memory_check();
			memory[next_instruction_addr] = STORE * 100;
			flags[next_instruction_addr] = -3 - next_stack_ndx;
			next_stack_ndx++;
			next_instruction_addr++;
		}

		else if (operation[0] == '-' || operation[0] == '/')
		{
			memory_check();
			memory[next_instruction_addr] = LOAD * 100;
			next_stack_ndx--;
			flags[next_instruction_addr] = -3 - next_stack_ndx;
			next_instruction_addr++;

			memory_check();
                        memory[next_instruction_addr] = STORE * 100;
                        flags[next_instruction_addr] = -2;
                        next_instruction_addr++;

			memory_check();
                        memory[next_instruction_addr] = LOAD * 100;
                        next_stack_ndx--;
                        flags[next_instruction_addr] = -3 - next_stack_ndx;
                        next_instruction_addr++;

			memory_check();
			if(operation[0] == '-')
				memory[next_instruction_addr] = SUBTRACT * 100;
			else if (operation[0] == '/')
				memory[next_instruction_addr] = DIVIDE * 100;
			flags[next_instruction_addr] = -2;
			next_instruction_addr++;

			memory_check();
			memory[next_instruction_addr] = STORE * 100;
			flags[next_instruction_addr] = -3 - next_stack_ndx;
			next_stack_ndx++;
			next_instruction_addr++;
		}
	}

}


//handles 'end' command
//@param none.
void scc::handle_end()
{
   
    
    memory_check();
    memory[next_instruction_addr] = HALT * 100;
    next_instruction_addr++;
}



