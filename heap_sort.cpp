#include "sorting.h"
#include <algorithm>

void heapify(vector<int>& arr, int n, int i)
{
    int largest = i;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest])
        largest = left;

    if (right < n && arr[right] > arr[largest])
        largest = right;

    if (largest != i)
    {
        swap(arr[i], arr[largest]);

        heapify(arr, n, largest);
    }
}

void buildHeap(vector<int>& arr)
{
    int n = arr.size();

    for (int i = n / 2 - 1; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
}

int extractMax(vector<int>& heap, int& heapSize)
{
    int maximum = heap[0];

    heap[0] = heap[heapSize - 1];

    heapSize--;

    if (heapSize > 0)
    {
        heapify(heap, heapSize, 0);
    }

    return maximum;
}

void heapSort(vector<int>& arr)
{
    int n = arr.size();

    buildHeap(arr);

    for (int i = n - 1; i > 0; i--)
    {
        swap(arr[0], arr[i]);

        heapify(arr, i, 0);
    }
}