/************************************************************************************* 
NIU CSCI 340 Section 2
** Assignment #1
Syed Mohammed Ibaad Ul Haq
** I certify that everything I am submitting is either provided by the professor for use in 
** the assignment, or work done by me personally. I understand that if I am caught submitting 
** the work of others (including StackOverflow or ChatGPT) as my own is an act of Academic 
** Misconduct and will be punished as such.
** 
** Description:
** generating random integers, storing them in an STL vector, performing a reverse copy, 
** and printing the vector contents.
************************************************************************************/

#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

void gen_rnd_nums(vector<int>& v, int seed, int range_limit, int vec_size) {
    //clear the vector
    v.clear();

    //seed the random number generator
    srand(seed);

    //generate random integers and add them to vector
    for (int i = 0; i < vec_size; ++i) 
	{
        int random_num = rand() % range_limit + 1;
        v.push_back(random_num);
  }
}

int reverse_copy(vector<int>& v1, vector<int>& v2) {
    //check if sizes are same
    if (v1.size() != v2.size()) 
	{
        return -1;
    }

    //clear v2 before copying
    v2.clear();
    //perform reverse copy
    for (auto it = v1.rbegin(); it != v1.rend(); ++it) 
	{
        v2.push_back(*it);
    }
    return 0;
}

void print_vec(const vector<int>& v, int items_per_row, int item_width) {
    int count = 0;
cout << endl;
    //iterate through vector and print elements
    for (int num : v)
	{
        cout << setw(item_width) << num;

        
         if (++count == items_per_row)
		{
            cout << endl;
            count = 0;
        }
    }
if (count != 0) {
        cout << endl;
     }
}

