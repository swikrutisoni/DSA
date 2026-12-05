/* the array representation of a binary heap, pointers are not needed because the tree's structure is implicitly encoded 
using simple index math.
Because a binary heap is a complete binary tree (meaning every level is completely filled except possibly the last, 
and nodes are filled from left to right), parent-child relationships can be calculated directly from any node's index 

 Important formulas
For any node at index i (using 0-based indexing):
Relationship	Formula
Parent	(i - 1) / 2
Left child	2*i + 1
Right child	2*i + 2

How to check whether a child exists?
Suppose the heap has n elements.
- Left child exists if 2*i + 1 < n.
- Right child exists if 2*i + 2 < n.
This prevents us from accessing an invalid array index.

 Why use an array?
- No extra memory needed for left and right pointers.
- Parent and child positions can be calculated directly.
- Insertion and deletion become easier to implement.
- No empty gaps in a complete binary tree's array representation.*/

