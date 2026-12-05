/*
biggest advantage is that time complexity is nlogn in all cases
works on the principle of divide and conquer
firdt aarray ko 2 parts me divide karte hai
next we sort the 2 parts recursively
*/

#include<iostream>
#include<climits>
#include<vector>
using namespace std;

class solution{
    public:
    void merge(int arr[], int p, int r ){
       if(p<r){
        int q=(p+r)/2;
        int n1=q-p+1;
        int n2=r-q;
        vector<int> L(n1+1), R(n2+1);
        for(int i=0;i<n1;i++){
            L[i]=arr[p+i];
        }
        for(int j=0;j<n2;j++){
            R[j]=arr[q+j+1];
        }
        L[n1]=INT_MAX;
        R[n2]=INT_MAX;
        int i=0,j=0;
        for(int k=p;k<=r;k++){
            if(L[i]<=R[j]){
                arr[k]=L[i];
                i++;
            }
            else{
                arr[k]=R[j];
                j++;
            }
        }
       }
    }
};

int main(){
    int n, i;
    cout<<"Enter the number of elements: ";
    cin>>n;
    vector<int> arr(n);
    cout<<"Enter the elements: ";
    for(i=0;i<n;i++){ 
        cin>>arr[i];
    }

    solution obj;
    obj.merge(arr.data(),0,n-1);

    cout<<"The sorted array is: ";
    for(i=0;i<n;i++){
        cout<<arr[i]<<" ";
    }

    return 0;

}

/*O(n log n) Time Complexity of Merge Sort

Merge Sort follows the Divide and Conquer technique. It repeatedly
divides the array into two equal halves until each subarray contains
only one element. After that, it merges the subarrays in sorted order.

The recurrence relation of Merge Sort is:

T(n) = 2T(n/2) + O(n)

Explanation: 1. 2T(n/2): The array is divided into two halves. Merge
Sort recursively sorts both halves, so there are two problems of size
n/2. 
2. O(n): After sorting the two halves, the algorithm merges them.
During merging, it processes each of the n elements once, so merging
takes linear time.

Why is the complexity O(n log n)?

At each level of recursion, the total work done during merging is O(n),
because all n elements are processed.

The array is divided into halves repeatedly: n -> n/2 -> n/4 -> n/8 -> …
-> 1

The number of times the array can be divided by 2 until one element
remains is log2(n). Therefore, there are O(log n) levels.

Total time = Work at each level x Number of levels = O(n) x O(log n) =
O(n log n)

Therefore, the best-case, average-case and worst-case time complexity of
Merge Sort is O(n log n).

In simple words: Merge Sort takes O(n) time to merge all elements at
each level, and there are O(log n) levels. Hence, its total time
complexity is O(n log n).*/