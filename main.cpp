#include <bits/stdc++.h>
#include "sorting.h"
using namespace std;

// DATA GENERATION
vector<int> generateRandomData(int n, int maxValue)
{
    static random_device rd;
    static mt19937 generator(rd());

    uniform_int_distribution<int> distribution(0, maxValue);

    vector<int> data(n);

    for (int i = 0; i < n; i++)
    {
        data[i] = distribution(generator);
    }

    return data;
}


// Nearly sorted:
vector<int> generateNearlySortedData(int n)
{
    vector<int> data(n);

    for (int i = 0; i < n; i++)
    {
        data[i] = i + 1;
    }

    swap(data[n - 1], data[n - 2]);

    return data;
}


// CHECK SORTED
bool isSorted(const vector<int>& arr)
{
    for (int i = 1; i < arr.size(); i++)
    {
        if (arr[i - 1] > arr[i])
            return false;
    }

    return true;
}


// BENCHMARK HELPER
double benchmarkSort(
    const vector<int>& original,
    void (*sortFunction)(vector<int>&),
    int repetitions)
{
    double totalTime = 0;

    for (int r = 0; r < repetitions; r++)
    {
        vector<int> data = original;

        auto start = chrono::high_resolution_clock::now();

        sortFunction(data);

        auto end = chrono::high_resolution_clock::now();

        if (!isSorted(data))
        {
            cout << "ERROR: Sorting failed!\n";
        }

        totalTime += chrono::duration<double, milli>(
            end - start
        ).count();
    }

    return totalTime / repetitions;
}


// MAIN
int main()
{
    cout << "============================================\n";
    cout << " HIGH-VOLUME LOGISTICS ENGINE\n";
    cout << " SORTING BENCHMARKS\n";
    cout << "============================================\n\n";


    ofstream csv("results.csv");

    if (!csv)
    {
        cout << "ERROR: Could not create results.csv\n";
        return 1;
    }

    csv << "Phase,Dataset,Algorithm,N,K,TimeMs\n";


    // PHASE 1

    cout << "PHASE 1: MICRO-SCALE\n";
    cout << "--------------------\n";

    const int N1 = 50;

    // Repeat many times because N = 50 is tiny
    const int REPEAT1 = 10000;

    vector<int> randomData =
        generateRandomData(N1, 1000);

    vector<int> nearlySorted =
        generateNearlySortedData(N1);


    // Random + Insertion
    double t1 = benchmarkSort(
        randomData,
        insertionSort,
        REPEAT1
    );

    cout << "Random + Insertion Sort: "
         << t1 << " ms\n";

    csv << "Phase1,Random,Insertion Sort,"
        << N1 << ",0," << t1 << "\n";


    // Random + Selection
    double t2 = benchmarkSort(
        randomData,
        selectionSort,
        REPEAT1
    );

    cout << "Random + Selection Sort: "
         << t2 << " ms\n";

    csv << "Phase1,Random,Selection Sort,"
        << N1 << ",0," << t2 << "\n";


    // Nearly Sorted + Insertion
    double t3 = benchmarkSort(
        nearlySorted,
        insertionSort,
        REPEAT1
    );

    cout << "Nearly Sorted + Insertion Sort: "
         << t3 << " ms\n";

    csv << "Phase1,Nearly Sorted,Insertion Sort,"
        << N1 << ",0," << t3 << "\n";


    // Nearly Sorted + Selection
    double t4 = benchmarkSort(
        nearlySorted,
        selectionSort,
        REPEAT1
    );

    cout << "Nearly Sorted + Selection Sort: "
         << t4 << " ms\n";

    csv << "Phase1,Nearly Sorted,Selection Sort,"
        << N1 << ",0," << t4 << "\n";


    // PHASE 2

    cout << "\nPHASE 2: VIP EXTRACTION\n";
    cout << "----------------------\n";

    const int N2 = 100000;
    const int K = 500;

    vector<int> orders =
        generateRandomData(N2, 1000000);


    // METHOD A: FULL HEAP SORT

    {
        vector<int> data = orders;

        auto start =
            chrono::high_resolution_clock::now();

        heapSort(data);

        // Top 500 are largest
        volatile int check = data[N2 - K];

        auto end =
            chrono::high_resolution_clock::now();

        double time =
            chrono::duration<double, milli>(
                end - start
            ).count();

        cout << "Full Heap Sort: "
             << time << " ms\n";

        csv << "Phase2,Top 500,Full Heap Sort,"
            << N2 << "," << K << "," << time << "\n";
    }


    // METHOD B: BUILD HEAP + EXTRACT 500

    {
        vector<int> heap = orders;

        auto start =
            chrono::high_resolution_clock::now();

        buildHeap(heap);

        int heapSize = heap.size();

        volatile int lastExtracted = 0;

        for (int i = 0; i < K; i++)
        {
            lastExtracted =
                extractMax(heap, heapSize);
        }

        auto end =
            chrono::high_resolution_clock::now();

        double time =
            chrono::duration<double, milli>(
                end - start
            ).count();

        cout << "Build Heap + Extract 500: "
             << time << " ms\n";

        csv << "Phase2,Top 500,Build Heap + Extract,"
            << N2 << "," << K << "," << time << "\n";
    }


    // PHASE 3

    cout << "\nPHASE 3: MACRO-SCALE\n";
    cout << "-------------------\n";

    const int N3 = 1000000;

    vector<int> postalCodes =
        generateRandomData(N3, 99999);


    // HEAP SORT

    {
        vector<int> data = postalCodes;

        auto start =
            chrono::high_resolution_clock::now();

        heapSort(data);

        auto end =
            chrono::high_resolution_clock::now();

        double time =
            chrono::duration<double, milli>(
                end - start
            ).count();

        cout << "1,000,000 - Heap Sort: "
             << time << " ms\n";

        csv << "Phase3,Postal Codes,Heap Sort,"
            << N3 << ",0," << time << "\n";
    }


    // RADIX SORT

    {
        vector<int> data = postalCodes;

        auto start =
            chrono::high_resolution_clock::now();

        radixSort(data);

        auto end =
            chrono::high_resolution_clock::now();

        double time =
            chrono::duration<double, milli>(
                end - start
            ).count();

        cout << "1,000,000 - Radix Sort: "
             << time << " ms\n";

        csv << "Phase3,Postal Codes,Radix Sort,"
            << N3 << ",0," << time << "\n";
    }


    // CROSSOVER TEST

    cout << "\nCROSSOVER TEST\n";
    cout << "--------------\n";

    vector<int> sizes =
    {
        10000,
        50000,
        100000,
        250000,
        500000,
        1000000
    };


    for (int n : sizes)
    {
        cout << "\nN = " << n << "\n";

        vector<int> data =
            generateRandomData(n, 99999);


        // Heap
        vector<int> heapData = data;

        auto start1 =
            chrono::high_resolution_clock::now();

        heapSort(heapData);

        auto end1 =
            chrono::high_resolution_clock::now();

        double heapTime =
            chrono::duration<double, milli>(
                end1 - start1
            ).count();


        // Radix
        vector<int> radixData = data;

        auto start2 =
            chrono::high_resolution_clock::now();

        radixSort(radixData);

        auto end2 =
            chrono::high_resolution_clock::now();

        double radixTime =
            chrono::duration<double, milli>(
                end2 - start2
            ).count();


        cout << "Heap Sort:  "
             << heapTime << " ms\n";

        cout << "Radix Sort: "
             << radixTime << " ms\n";


        csv << "Crossover,Postal Codes,Heap Sort,"
            << n << ",0," << heapTime << "\n";

        csv << "Crossover,Postal Codes,Radix Sort,"
            << n << ",0," << radixTime << "\n";
    }


    csv.close();


    cout << "\n============================================\n";
    cout << "BENCHMARK COMPLETE!\n";
    cout << "============================================\n";

    cout << "results.csv has been created.\n";

    return 0;
}