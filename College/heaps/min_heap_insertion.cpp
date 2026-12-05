/*Min Heap Insertion
1. What happens during insertion?
Whenever we insert a new element into a Min Heap, we must maintain two properties:
1. Complete Binary Tree property.
2. Min Heap property (parent ≤ children).
We follow two steps:
1. Insert the new element at the end of the array.
2. Compare it with its parent and move it upward if it is smaller.
This upward movement is called Heapify Up (also called Bubble Up).

Important insertion logic
1. Add the new element at the end.
2. Find its parent using (i-1)/2.
3. If the element is smaller than its parent, swap.
4. Repeat until the parent is smaller or we reach the root.

Complexity
- Insertion: O(log n) in a heap.
- Heapify Up: O(log n) worst case.
Why? The element can move upward at most the height of the heap.*/

#include <iostream>
#include <vector>
using namespace std;

void insertMinHeap(vector<int>& heap, int val) {

   
    heap.push_back(val);

    
    int i = heap.size() - 1;

  
    while (i > 0) {

        int parent = (i - 1) / 2;

        if (heap[i] < heap[parent]) {
            swap(heap[i], heap[parent]);
            i = parent;
        }
        else {
            break;
        }
    }
}

int main() {
    vector<int> minHeap;

    insertMinHeap(minHeap, 10);
    insertMinHeap(minHeap, 5);
    insertMinHeap(minHeap, 20);
    insertMinHeap(minHeap, 3);

    cout << "Min Heap elements: ";
    for (int val : minHeap) {
        cout << val << " ";
    }
    cout << endl;

    return 0;
}

/*Dry Run
Initial heap:

[5, 12, 10, 20]

Insert 8.
Step	                         Index	                                  Action
Insert 8	                       4	                                 Add at end
Calculate parent	               1	                                 Parent = 12
Compare	4 and 1	                   8 < 12,                                 swap
Update index	                   1	                              Now compare with 5
Compare	1 and 0	                  8 > 5,                                   stop*/

