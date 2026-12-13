/**
 *  Author : Sivakumar Jegatheesan
 *  Merge sort takes O(n log n) time and O(n) temporary space.
 *  Each of the O(log n) levels merges n elements in total.
 * */

/**
 *  Tested on g++ on ubuntu distro
 *  to build g++ mergesort.cpp -o mergesort
 * */

#include <iostream>
#include <vector>

using namespace std;

/* A small array display utility */
void printarray(int *arr, int arrlength)
{
    cout << "{";
    for (int i = 0; i < arrlength; i++)
    {
        cout << arr[i];
        if (i != arrlength - 1)
            cout << ", ";
    }
    cout << "}" << endl;
}

/* Implements two sorted arrays to a new sorted array */
void merge(int *arr, int left, int mid, int right)
{
    /* Create a new left array and copy from original array */
    int newleft = mid - left + 1;
    vector<int> leftarr(newleft);
    for (int i = 0; i < newleft; i++)
        leftarr[i] = arr[left + i];

    /* Create a new right array and copy from original array */
    int newright = right - mid;
    vector<int> rightarr(newright);
    for (int j = 0; j < newright; j++)
        rightarr[j] = arr[mid + 1 + j];

    /* Counter for left, right and original arrays */
    int leftcounter = 0, rightcounter = 0, arraycounter = left;

    //sort and copy temp arrays to original when the counter is true for both
    while (leftcounter < newleft && rightcounter < newright)
    {
        if (leftarr[leftcounter] <= rightarr[rightcounter])
        {
            arr[arraycounter] = leftarr[leftcounter];
            leftcounter++; //left array elm used. Increment left counter
        }
        else
        {
            arr[arraycounter] = rightarr[rightcounter];
            rightcounter++; //right array elm copied. Increment rightcounter
        }
        arraycounter++;
    }

    //copy all extra elm in left array to original array if any
    while (leftcounter < newleft)
    {
        arr[arraycounter] = leftarr[leftcounter];
        leftcounter++;
        arraycounter++;
    }

    //copy all extra elm in right array to original array if any
    while (rightcounter < newright)
    {
        arr[arraycounter] = rightarr[rightcounter];
        rightcounter++;
        arraycounter++;
    }
}

/* Recursively split into smallest unit */
void mergeSort(int *arr, int left, int right)
{
    if (left < right)
    {
        //find mid
        int mid = left + (right - left) / 2;
        //recursively find mid for the entire array till each one becomes one element
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        //sort and merge them back recursively
        merge(arr, left, mid, right);
    }
}

int main()
{
    int arr[] = {99, 1, 23, 41, 25, 66, 2, 10, 41, 28, 73};
    int arrlength = sizeof(arr) / sizeof(int);
    cout << "Original > ";
    printarray(arr, arrlength);
    mergeSort(arr, 0, arrlength - 1);
    cout << "Sorted   > ";
    printarray(arr, arrlength);
}
