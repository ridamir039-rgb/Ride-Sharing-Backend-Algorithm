#ifndef MINHEAP_H
#define MINHEAP_H

#include <vector>
#include <stdexcept>
using namespace std;

// MinHeap element - stores priority and data
template <typename T>
struct HeapNode {
    double priority;  // Priority value (lower = higher priority)
    T data;          // Actual data (e.g., node ID)
    
    HeapNode() : priority(0.0), data(T()) {}
    
    HeapNode(double priority, T data) : priority(priority), data(data) {}
};

// MinHeap class - Custom priority queue
template <typename T>
class MinHeap {
private:
    vector<HeapNode<T>> heap;  // Store heap elements
    int heapSize;              // Current number of elements
    
    // Get parent index
    int parent(int i) {
        return (i - 1) / 2;
    }
    
    // Get left child index
    int leftChild(int i) {
        return 2 * i + 1;
    }
    
    // Get right child index
    int rightChild(int i) {
        return 2 * i + 2;
    }
    
    // Swap two elements
    void swap(int i, int j) {
        HeapNode<T> temp = heap[i];
        heap[i] = heap[j];
        heap[j] = temp;
    }
    
    // Move element up to maintain heap property
    void heapifyUp(int index) {
        // While not root and parent has larger priority
        while (index > 0 && heap[parent(index)].priority > heap[index].priority) {
            // Swap with parent
            swap(index, parent(index));
            // Move to parent position
            index = parent(index);
        }
    }
    
    // Move element down to maintain heap property
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);
        
        // Check if left child has smaller priority
        if (left < heapSize && heap[left].priority < heap[smallest].priority) {
            smallest = left;
        }
        
        // Check if right child has smaller priority
        if (right < heapSize && heap[right].priority < heap[smallest].priority) {
            smallest = right;
        }
        
        // If smallest is not current index, swap and continue
        if (smallest != index) {
            swap(index, smallest);
            heapifyDown(smallest);  // Recursively heapify down
        }
    }
    
public:
    // Constructor
    MinHeap() : heapSize(0) {
        heap.reserve(100);  // Reserve space for efficiency
    }
    
    // Insert element with priority
    void insert(double priority, T data) {
        // Add new element at end
        heap.push_back(HeapNode<T>(priority, data));
        heapSize++;
        
        // Move up to correct position
        heapifyUp(heapSize - 1);
    }
    
    // Extract minimum element (smallest priority)
    HeapNode<T> extractMin() {
        if (heapSize == 0) {
            throw runtime_error("MinHeap is empty!");
        }
        
        // Store minimum element (root)
        HeapNode<T> minNode = heap[0];
        
        // Move last element to root
        heap[0] = heap[heapSize - 1];
        heapSize--;
        heap.pop_back();
        
        // Restore heap property if heap not empty
        if (heapSize > 0) {
            heapifyDown(0);
        }
        
        return minNode;
    }
    
    // Peek at minimum element without removing
    HeapNode<T> getMin() const {
        if (heapSize == 0) {
            throw runtime_error("MinHeap is empty!");
        }
        return heap[0];
    }
    
    // Check if heap is empty
    bool empty() const {
        return heapSize == 0;
    }
    
    // Get size of heap
    int size() const {
        return heapSize;
    }
    
    // Clear all elements
    void clear() {
        heap.clear();
        heapSize = 0;
    }
    
    // Decrease priority of an element (used in Dijkstra)
    void decreasePriority(T data, double newPriority) {
        // Find the element
        for (int i = 0; i < heapSize; i++) {
            if (heap[i].data == data) {
                // Update priority
                heap[i].priority = newPriority;
                // Move up if needed
                heapifyUp(i);
                return;
            }
        }
    }
    
    // Check if element exists in heap
    bool contains(T data) const {
        for (int i = 0; i < heapSize; i++) {
            if (heap[i].data == data) {
                return true;
            }
        }
        return false;
    }
};

#endif // MINHEAP_H
