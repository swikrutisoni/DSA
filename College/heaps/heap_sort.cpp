
#include <iostream>
#include <vector>
using namespace std;

int comparisons = 0, swaps = 0;

// Function to maintain Max Heap
void heapify(vector<int>& a, int n, int i)
{
    int largest = i;
    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n)
    {
        comparisons++;
        if (a[left] > a[largest])
            largest = left;
    }

    if (right < n)
    {
        comparisons++;
        if (a[right] > a[largest])
            largest = right;
    }

    if (largest != i)
    {
        swap(a[i], a[largest]);
        swaps++;

        heapify(a, n, largest);
    }
}

// Function to build Max Heap
void buildHeap(vector<int>& a, int n)
{
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify(a, n, i);
}

// Function to perform Heap Sort
void heapSort(vector<int>& a, int n)
{
    buildHeap(a, n);

    cout << "\nMax Heap: ";
    for (int x : a)
        cout << x << " ";

    for (int i = n - 1; i > 0; i--)
    {
        swap(a[0], a[i]);
        swaps++;

        heapify(a, i, 0);

        cout << "\nAfter pass: ";
        for (int x : a)
            cout << x << " ";
    }
}

int main()
{
    int n;

    cout << "Enter number of elements: ";
    cin >> n;

    vector<int> a(n);

    cout << "Enter elements: ";
    for (int i = 0; i < n; i++)
        cin >> a[i];

    heapSort(a, n);

    cout << "\n\nSorted Array: ";
    for (int x : a)
        cout << x << " ";

    cout << "\nComparisons: " << comparisons;
    cout << "\nSwaps: " << swaps;

    return 0;
}
