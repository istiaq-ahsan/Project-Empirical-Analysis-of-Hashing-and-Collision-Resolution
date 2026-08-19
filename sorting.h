#ifndef SORTING_H
#define SORTING_H
#include <vector>
using namespace std;

void insertionSort(vector<int>& arr);

void selectionSort(vector<int>& arr);

void heapSort(vector<int>& arr);

void buildHeap(vector<int>& arr);
int extractMax(vector<int>& heap, int& heapSize);

void radixSort(vector<int>& arr);

#endif