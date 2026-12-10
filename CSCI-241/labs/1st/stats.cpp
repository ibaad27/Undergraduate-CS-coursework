#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <numeric>
#include <bits/stdc++.h>


using std::cout;
using std::endl;
using std::fixed;
using std::setprecision;

int minimum(int array[], int n)
{
	return array[0];
	}
int maximum(int array[], int n)
{
return array[n -1];
}

int range(int array[], int n)
{
	return ( array [n-1] - array[0]);
}

double average(int array[], int n)
{
	int sum = 0;
	
	for (int i = 0; i < n; i++){
	
	sum += array[i];
}

 double avg = (double) sum / n;

    return avg;
}

double median(int array[], int n)
{
    if (n % 2 == 0)
    {
        
    int middle1 = array[n / 2 - 1];
    int middle2 = array[n / 2];
    return ((double) middle1 + middle2) / 2.0;
    }
	else
 {

   return array[n / 2];
    }
}


//double variance(int array[], int n)
//{
//    double avg = average(array, n);
//    double sum_squared_diff = 0;
//
//    for (int i = 0; i < n; i++) {
//        double diff = array[i] - avg;
//        sum_squared_diff += diff * diff;
//    }
//
//    return sum_squared_diff / n;
//}

double stddev(int array[], int n)


{
	double avg = average(array, n);
    double sum_squared_diff = 0;

    for (int i = 0; i < n; i++) {
        double diff = array[i] - avg;
        sum_squared_diff += diff * diff;
    }
//    double var = variance(array, n);
    return sqrt(sum_squared_diff / n);
}










int main()
{
    int a1[10] = {66, 68, 70, 72, 75, 84, 86, 86, 89, 92};
    int a2[9] = {59, 66, 68, 70, 72, 75, 86, 89, 92};
    int a3[20] = {47, 49, 51, 52, 60, 65, 67, 68, 71, 72, 77, 78, 79, 80, 83, 84, 85, 86, 89, 100};
    int n;
    
    cout << fixed << setprecision(2);
    
    n = 10;
    
    cout << "Count:              " << n << '\n';
    cout << "Minimum Value:      " << minimum(a1, n) << '\n';
    cout << "Maximum Value:      " << maximum(a1, n) << '\n';
    cout << "Range:              " << range(a1, n) << '\n';
    cout << "Average:            " << average(a1, n) << '\n';
    cout << "Median:             " << median(a1, n) << '\n';
    cout << "Standard Deviation: " << stddev(a1, n) << '\n';
    cout << endl;
    
    n = 9;

    cout << "Count:              " << n << '\n';
    cout << "Minimum Value:      " << minimum(a2, n) << '\n';
    cout << "Maximum Value:      " << maximum(a2, n) << '\n';
    cout << "Range:              " << range(a2, n) << '\n';
    cout << "Average:            " << average(a2, n) << '\n';
    cout << "Median:             " << median(a2, n) << '\n';
    cout << "Standard Deviation: " << stddev(a2, n) << '\n';
    cout << endl;

    n = 20;
    
    cout << "Count:              " << n << '\n';
    cout << "Minimum Value:      " << minimum(a3, n) << '\n';
    cout << "Maximum Value:      " << maximum(a3, n) << '\n';
    cout << "Range:              " << range(a3, n) << '\n';
    cout << "Average:            " << average(a3, n) << '\n';
    cout << "Median:             " << median(a3, n) << '\n';
    cout << "Standard Deviation: " << stddev(a3, n) << '\n';
    cout << endl;

    return 0;
}
