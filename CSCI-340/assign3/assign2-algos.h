/*******************************************************************************************
Syed Mohammed Ibaad Ul Haq

section 2

this file contains the implementations of functions.
it includes functions for tokenizing strings strictly and greedily, generating histograms,
printing ranges, and calculating statistics such as sum, average, max, min, and count.
********************************************************************************************/


#ifndef NIUCSCI340ASSIGN2_ALGOS_H
#define NIUCSCI340ASSIGN2_ALGOS_H


#include <iomanip>
#include "assign2-algos.decl.h"

// Implement your algorithms for assignment 2 here.

#include <iostream>
#include <string>
#include <algorithm>

/*
 strictly tokenizes a range of elements, returning the first token found.
 
  this function iterates over a range from `begin` to `end` and returns the first token delimited by `delim`
  it considers each occurrence of `delim` as marking the end of a token, even if consecutive delimiters are found
 
  @param 
   begin The starting iterator of the range.
   end The ending iterator of the range.
   delim The delimiter to tokenize the range.
  
  @return a token_info object which contains the start and end of token and the next position to resume scanning
 */


template <typename ITERATOR, typename T>
token_info<ITERATOR> get_next_token_strict(ITERATOR begin, ITERATOR end, T delim) {
  token_info<ITERATOR> token;
    token.t_begin = end;
    token.t_end = end;
    token.t_next = end;
    bool tokenStarted = false;

    for (auto it = begin; it != end; ++it) 
	{
        if (*it == delim) 
		{
            if (!tokenStarted) 
			{
                token.t_begin = it;
            }
            token.t_end = it;
            token.t_next = std::next(it);
            return token;
        }
        if (!tokenStarted) 
		{
            tokenStarted = true;
            token.t_begin = it;
        }
    }
    if (tokenStarted) 
	{
        token.t_end = end;
        token.t_next = end;
    }
    return token;
}

/*
 greedily tokenizes a range of elements, skipping consecutive delimiters.
 
  this function iterates over a range from `begin` to `end` and returns the first token found, ignoring consecutive delimiters
  it will start a new token only when a non-delimiter element is found after a delimiter
 
 @param
   begin The starting iterator of the range.
   end The ending iterator of the range.
   delim The delimiter to tokenize the range.
  
  @return a token_info object which contains the start and end of token and the next position to resume scanning
 */



template <typename ITERATOR, typename T>
token_info<ITERATOR> get_next_token_greedy(ITERATOR begin, ITERATOR end, T delim) {
  token_info<ITERATOR> token;
    token.t_begin = end;
    token.t_end = end;
    token.t_next = end;
    ITERATOR tokenStart = end;

    for (auto it = begin; it != end; ++it) 
	{
        if (*it == delim) {
            if (tokenStart != end) 
			{
                token.t_end = it;
                token.t_next = std::next(it);
                return token;
            }
        } else {
            if (tokenStart == end) 
			{
                token.t_begin = it;
                tokenStart = it;
            }
        }
    }
    if (tokenStart != end) {
        token.t_end = end;
        token.t_next = end;
    }
    return token;
}




/*
 generates a histogram from a range of numeric values.
 
  divides the range of numeric values into bins and counts the number of occurrences in each bin
 
  @param
   begin The starting iterator of the range.
   end The ending iterator of the range.
   bin_counts The array or vector to store the count of elements in each bin.
   N The number of bins.
  width The width of each bin.
 */
template<typename ITERATOR, typename RANDOM_ACCESS>
void histogram(ITERATOR begin, ITERATOR end, RANDOM_ACCESS & bin_counts, int N, double width) {
  std::fill(bin_counts.begin(), bin_counts.end(), 0);
    for (auto it = begin; it != end; ++it) 
	{
        int index = static_cast<int>((*it) / width);
        if (index >= 0 && index < N) 
		{
            bin_counts[index]++;
        }
    }
}

/*
  prints elements in a range with specified formatting.
 
  iterates over a range and prints each element with a preceding and following format specified by the user
 
  @param 
   ost The output stream to print the elements to.
   begin The starting iterator of the range.
   end The ending iterator of the range.
   pre The string to print before the range.
   sep The separator string between elements.
   post The string to print after the range.
   width The width used to align the printed elements.
 */




template <typename ITERATOR>
void print_range(std::ostream &ost, ITERATOR begin, ITERATOR end, const std::string &pre, const std::string &sep, const std::string &post, int width) {
    ost << pre;
    bool first = true;
    for (auto it = begin; it != end; ++it) {
        if (!first) {
            ost << sep;
        } else {
            first = false;
        }
        ost << std::setw(width) << *it;
    }
    ost << post;
}


/*
  calculates the sum of a range of numeric elements.
 
 iterates over a range of elements and accumulates their sum.
 *
  @param 
  begin The starting iterator of the range.
  end The ending iterator of the range.
  
 *@return The sum of all elements in the range.
 */
template <typename ITERATOR>
double range_sum(ITERATOR begin, ITERATOR end) {
  double sum = 0;
    for (auto it = begin; it != end; ++it) 
	{
        sum += *it;
    }
    return sum;
}


/*
 calculates the average of a range of numeric elements
 
  computes the average by dividing the sum of the range by the number of elements
 
 
  @param 
   begin The starting iterator of the range.
   end The ending iterator of the range.
  
  @return The average value of the elements in the range.
 */
template <typename ITERATOR>
double range_avg(ITERATOR begin, ITERATOR end) {
  
    double sum = 0;
    int count = 0;
    for (auto it = begin; it != end; ++it) 
	{
        sum += *it;
        ++count;
    }
    return (count == 0) ? 0 : sum / count;
}
/*
 finds the maximum value in a range.
 
 iterates over a range of elements and returns the maximum value found
 
  @param 
  begin The starting iterator of the range.
  end The ending iterator of the range.
  
  @return The maximum element in the range.
 */
template <typename ITERATOR>
auto range_maxval(ITERATOR begin, ITERATOR end) {
    return *std::max_element(begin, end);
}



/*
 finds the minimum value in a range
 
  iterates over a range of elements and returns the minimum value found
 
  @param 
   begin The starting iterator of the range.
   end The ending iterator of the range.
  
  @return The minimum element in the range
 */
template <typename ITERATOR>
auto range_minval(ITERATOR begin, ITERATOR end) {
    return *std::min_element(begin, end);
}



/*
 counts the number of elements in a range
 
  Simply calculates the distance between two iterators, effectively counting the number of elements in the range
 
  @param 
   begin The starting iterator of the range
   end The ending iterator of the range.
  
  @return The count of elements in the specified range
 */
template <typename ITERATOR>
int range_count(ITERATOR begin, ITERATOR end) {
    int count = 0;
    for (auto it = begin; it != end; ++it) {
        ++count;
    }
    return count;
}

#endif /*NIUCSCI340ASSIGN2_ALGOS_H*/
