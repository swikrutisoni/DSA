#include<iostream>
using namespace std;

class MinHeap{
    int heap[100];
    int size;
    public:
    MinHeap(){
        size = 0;
    }
    void insert(int val){
        if(size == 100){
            cout << "Heap is full!" << endl;
            return;
        }
        else{
            heap[size] = val;
            int i = size;
            size++;
            while(i != 0 && heap[(i-1)/2] > heap[i]){
                swap(heap[(i-1)/2], heap[i]);
                i = (i-1)/2;
            }
        }
}
    void deleteRoot(){
        if(size == 0){
            cout << "Heap is empty!" << endl;
            return;
        }
        heap[0] = heap[size-1];
        size--;
        int i = 0;
        while(i < size){
            int left = 2*i + 1;
            int right = 2*i + 2;
            int smallest = i;
            if(left < size && heap[left] < heap[smallest]){
                smallest = left;
            }
            if(right < size && heap[right] < heap[smallest]){
                smallest = right;
            }
            if(smallest != i){
                swap(heap[i], heap[smallest]);
                i = smallest;
            }
            else{
                break;
            }
        }
    }

void display(){
    if(size == 0){
        cout << "Heap is empty!" << endl;
        return;
    }
    else{
        for(int i=0; i<size; i++){
            cout << heap[i] << " ";
        }
        cout << endl;
    }
}
void findMax(){
    if (size == 0){
        cout << "Heap is empty!" << endl;
        return;
    }
    else{
        int max = heap[0];
        for (int i = size / 2; i < size; i++){
            if (heap[i] > max){
                max = heap[i];
            }
        }
        cout << "Maximum element in the heap is: " << max << endl;
    }
}
};
int main()
{
    MinHeap h;
    int choice, value;
    while(1){
        cout << "1. Insert 2. Delete Root 3. Display 4. Find Maximum 5. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;
        switch(choice){
            case 1:
                cout << "Enter the value to be inserted: ";
                cin >> value;
                h.insert(value);
                break;
            case 2:
                h.deleteRoot();
                break;
            case 3:
                h.display();
                break;
            case 4:
                h.findMax();
                break;
            case 5:
                exit(0);
            default:
                cout << "Invalid choice!" << endl;
        }
    }
    return 0;
}