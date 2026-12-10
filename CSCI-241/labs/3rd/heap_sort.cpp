#include <iostream>
#include <iomanip>

using namespace std; 
using std::cin;
using std::cout;
using std::endl;
using std::setw;

static int build_array(int[]);
static void print_array(int[], int);
void heap_sort(int array[], int n)
 // end : array subscript
 // Build the heap in array so that largest value is at the
 {// root.
 int end;
{
 
 
void heapify(int array[], int n);
int end = n - 1;
 
 
 while (end > 0)
 {// array[0] is the root and largest value. The swap
 // moves it in front of the sorted elements.
 int swap = 0;
 
 swap = array[end];
 array[end] = array[0];
 array[0] = swap;
 
// swap; 
// array[end] && array[0];

 // The heap size is reduced by 1.
 end = end - 1;
 // The swap ruined the heap property, so restore it.
 void sift_down(int array[], int st, int end);

}
}
}

void heapify(int array[], int n){

 //int st;
 // start : array subscript
 {
 int st = 0; 
  n = n-2;
 st = n / 2;
  // Find parent of last element of array
 while (st >= 0)
 // Sift down the value at subscript 'start' to the proper place
 {// such that all values below the start subscript are in max
 // heap order
 void sift_down(int array[], int st, int end){
 	 // Go to next parent
 st -= 1;
 }
 // All elements are now in max heap order
}
}

}


 void sift_down(int array[], int st, int end){
 
  // root : array subscript
 int largest; // largest : array subscript
 int child; // child : array subscript
 // Repair the heap whose root element is at subscript 'start',
 // assuming the heaps rooted at its children are valid
int root = st;
 {
 
 // While the root has at least one child
 while (2 * root + 1 <= end)
 {
 
 child = 2 * root + 1; // Left child of root
 
 
 largest = root; // Assume root is largest

 // If left child is larger than root, left child is largest
 if (array[largest] < array[child]){
 
 
 	
 largest = child;
}
 // If there is a right child and it is greater than largest,
 // right child is largest
 if (child + 1 <= end && array[largest] < array[child+1]){
 
 
 
 largest = child + 1;
}
 // If root is largest, no need to continue
 if (largest == root){
 
 return;
} else {
 
 swap; array[root] and array[largest];
 root = largest;
}
}
}

int main()
{
    int array[1000];
    int n;
 
    n = build_array(array);

    cout << n << " elements unsorted\n\n";

    print_array(array, n);
    
    cout << endl << n << " elements in ascending order\n\n";
    
    heap_sort(array, n);
    print_array(array, n);

    return 0;
}

int build_array(int array[])
{
    int n = 0;

    while (cin >> array[n])
        n++;

    return n;
}

void print_array(int array[], int n)
{
    int i;
    
    for (i = 0; i < n; i++)
    {
        cout << setw(8) << array[i];
        if ((i+1) % 8 == 0)
            cout << endl;
    }

    if (i % 8 != 0)
        cout << endl;
}
