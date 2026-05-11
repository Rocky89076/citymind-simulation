#ifndef DATASTRUCTURES_H
#define DATASTRUCTURES_H

#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>
#include "Utils.h"

using namespace std;

// ============================================================================
// CORE DATA STRUCTURES (Manual Implementation)
// ============================================================================

// ----------------------------------------------------------------------------
// 1. SINGLY LINKED LIST
// ----------------------------------------------------------------------------

/**
 * [DS JUSTIFICATION]
 * Why this DS? : Used Singly Linked List for collision resolution in Hash Tables
 * because it allows dynamic growth without pre-allocation, and for Bus Route
 * management because routes can vary in length and we need sequential traversal.
 * Linked List provides O(1) insertion at head and O(n) traversal, which is
 * optimal for these use cases.
 * 
 * [COMPLEXITY]
 * Time Complexity (insertNode): O(1) - Constant time insertion at head
 * Time Complexity (insertAtEnd): O(n) - Linear time to find tail
 * Time Complexity (search): O(n) - Linear search through list
 * Time Complexity (deleteNode): O(n) - Linear search to find node
 * Space Complexity: O(n) - One node per element stored
 */

class StringNode {
public:
    string data;
    StringNode* next;
    
    StringNode(const string& val) : data(val), next(nullptr) {}
};

class StringLinkedList {
private:
    StringNode* head;
    
public:
    StringLinkedList() : head(nullptr) {}
    
    /**
     * [FUNCTION PURPOSE]
     * Inserts a new node at the beginning of the linked list.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Constant time insertion at head
     * Space Complexity: O(1) - Only creates one new node
     * 
     * [PARAMETERS]
     * data: String value to store in the new node
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new StringNode on heap. Node is deallocated in destructor
     * or when removed via deleteNode().
     */
    void insertNode(const string& data) {
        StringNode* newNode = new StringNode(data);
        newNode->next = head;
        head = newNode;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Inserts a new node at the end of the linked list.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must traverse entire list to find tail node
     * Space Complexity: O(1) - Only creates one new node
     * 
     * [PARAMETERS]
     * data: String value to store in the new node
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new StringNode on heap. Traverses list to find tail before
     * linking new node, ensuring proper list structure.
     */
    void insertAtEnd(const string& data) {
        StringNode* newNode = new StringNode(data);
        if (!head) {
            head = newNode;
            return;
        }
        StringNode* currentNode = head;
        while (currentNode->next) {
            currentNode = currentNode->next;
        }
        currentNode->next = newNode;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Searches for a key in the linked list using linear search.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Linear search through list
     * Space Complexity: O(1) - No additional space used
     * 
     * [PARAMETERS]
     * key: String value to search for
     * 
     * [RETURNS]
     * true if key is found, false otherwise
     */
    bool search(const string& key) const {
        StringNode* currentNode = head;
        while (currentNode) {
            if (currentNode->data == key) return true;
            currentNode = currentNode->next;
        }
        return false;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Deletes a node with the given key from the linked list.
     * Handles both head deletion and middle/tail deletion cases.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Linear search to find node
     * Space Complexity: O(1) - Only deletes one node
     * 
     * [PARAMETERS]
     * key: String value identifying the node to delete
     * 
     * [RETURNS]
     * true if node was found and deleted, false otherwise
     * 
     * [MEMORY MANAGEMENT]
     * Manually deletes the found node using delete operator.
     * Updates list pointers to maintain structure after deletion.
     */
    bool deleteNode(const string& key) {
        if (!head) return false;
        if (head->data == key) {
            StringNode* nodeToDelete = head;
            head = head->next;
            delete nodeToDelete;
            return true;
        }
        StringNode* currentNode = head;
        while (currentNode->next && currentNode->next->data != key) {
            currentNode = currentNode->next;
        }
        if (currentNode->next) {
            StringNode* nodeToDelete = currentNode->next;
            currentNode->next = currentNode->next->next;
            delete nodeToDelete;
            return true;
        }
        return false;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Displays all elements in the linked list.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must traverse entire list
     * Space Complexity: O(1) - No additional space used
     */
    void display() const {
        StringNode* currentNode = head;
        while (currentNode) {
            cout << currentNode->data;
            if (currentNode->next) cout << " -> ";
            currentNode = currentNode->next;
        }
        cout << endl;
    }
    
    StringNode* getHead() const { return head; }
    
    bool isEmpty() const { return head == nullptr; }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all nodes in the linked list.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must traverse entire list
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Iteratively deletes each node starting from head to prevent memory leaks.
     * Uses temporary pointer to maintain list structure during deletion.
     */
    ~StringLinkedList() {
        while (head) {
            StringNode* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// Generic Node for other data types
class IntNode {
public:
    int data;
    IntNode* next;
    
    IntNode(int val) : data(val), next(nullptr) {}
};

// ----------------------------------------------------------------------------
// 2. STACK (Array-based)
// ----------------------------------------------------------------------------

/**
 * [DS JUSTIFICATION]
 * Why this DS? : Used Array-based Stack for path reconstruction in Dijkstra's
 * algorithm because we need LIFO (Last-In-First-Out) behavior to reverse the
 * path from destination back to source. Array-based implementation provides
 * O(1) push/pop operations and fixed memory overhead, ideal for path storage.
 * 
 * [COMPLEXITY]
 * Time Complexity (push/pop/peek): O(1) - Direct array access
 * Space Complexity: O(n) - Fixed array size
 */

class StringStack {
private:
    string* arr;
    int top;
    int capacity;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs an array-based stack with specified capacity.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array allocation
     * Space Complexity: O(n) - Allocates array of size capacity
     * 
     * [PARAMETERS]
     * size: Initial capacity of the stack (default 1000)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates string array on heap using new[]. Array is deallocated
     * in destructor using delete[]. Using array-based implementation instead
     * of linked nodes to avoid overhead of node allocation during path reconstruction.
     */
    StringStack(int size = 1000) : capacity(size), top(-1) {
        if (size <= 0) {
            cerr << "Error: Invalid stack size. Using default size 1000." << endl;
            capacity = 1000;
        }
        arr = new string[capacity];
        if (!arr) {
            cerr << "Error: Memory allocation failed for stack!" << endl;
            capacity = 0;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Pushes an element onto the stack.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - No additional space
     */
    void push(const string& data) {
        if (top >= capacity - 1) {
            cout << "Stack Overflow!" << endl;
            return;
        }
        arr[++top] = data;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Pops and returns the top element from the stack.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - No additional space
     */
    string pop() {
        if (isEmpty()) {
            return "";
        }
        return arr[top--];
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Returns the top element without removing it.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - No additional space
     */
    string peek() const {
        if (isEmpty()) {
            return "";
        }
        return arr[top];
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Checks if the stack is empty.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Simple comparison
     * Space Complexity: O(1) - No additional space
     */
    bool isEmpty() const {
        return top == -1;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates the stack array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array deallocation
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Uses delete[] to deallocate array allocated in constructor.
     * Prevents memory leaks when stack goes out of scope.
     */
    ~StringStack() {
        delete[] arr;
    }
};

// ----------------------------------------------------------------------------
// 3. CIRCULAR QUEUE
// Used for: Passenger simulation
// ----------------------------------------------------------------------------

class StringCircularQueue {
private:
    string* arr;
    int front;
    int rear;
    int capacity;
    int size;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs a circular queue with specified capacity for passenger simulation.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array allocation
     * Space Complexity: O(n) - Allocates array of size capacity
     * 
     * [PARAMETERS]
     * cap: Initial capacity of the queue (default 1000)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates string array on heap. Array is deallocated in destructor.
     * Circular queue implementation avoids shifting elements during enqueue/dequeue.
     */
    StringCircularQueue(int cap = 1000) : capacity(cap), front(0), rear(-1), size(0) {
        if (cap <= 0) {
            cerr << "Error: Invalid queue capacity. Using default capacity 1000." << endl;
            capacity = 1000;
        }
        arr = new string[capacity];
        if (!arr) {
            cerr << "Error: Memory allocation failed for queue!" << endl;
            capacity = 0;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands queue capacity by doubling when full to support dynamic growth.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing elements maintaining order,
     * then deletes old array. Prevents queue overflow during passenger simulation.
     */
    void expandCapacity() {
        int newCapacity = capacity * 2;
        string* newArr = new string[newCapacity];
        if (!newArr) {
            cerr << "Error: Memory allocation failed for queue expansion!" << endl;
            return;
        }
        
        // Copy elements maintaining order
        int current = front;
        for (int i = 0; i < size; i++) {
            newArr[i] = arr[current];
            current = (current + 1) % capacity;
        }
        
        delete[] arr;
        arr = newArr;
        front = 0;
        rear = size - 1;
        capacity = newCapacity;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Adds an element to the rear of the circular queue.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) amortized - O(n) when expansion occurs, O(1) otherwise
     * Space Complexity: O(1) - Only stores one element
     * 
     * [PARAMETERS]
     * data: String value to enqueue
     */
    void enqueue(string data) {
        if (isFull()) {
            expandCapacity();
        }
        rear = (rear + 1) % capacity;
        arr[rear] = data;
        size++;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Removes and returns the element at the front of the queue.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access with modulo arithmetic
     * Space Complexity: O(1) - Returns string by value
     * 
     * [RETURNS]
     * Front element if queue not empty, empty string otherwise
     */
    string dequeue() {
        if (isEmpty()) {
            return "";
        }
        string data = arr[front];
        front = (front + 1) % capacity;
        size--;
        return data;
    }
    
    bool isEmpty() {
        return size == 0;
    }
    
    bool isFull() {
        return size == capacity;
    }
    
    int getSize() {
        return size;
    }
    
    string peekFront() {
        if (isEmpty()) {
            return "";
        }
        return arr[front];
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Displays all elements in the queue in order (for passenger simulation).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is queue size
     * Space Complexity: O(1) - Only uses local variables
     */
    void displayQueue() {
        if (isEmpty()) {
            cout << "Queue is empty." << endl;
            return;
        }
        cout << "Waiting Passengers (in order):" << endl;
        int current = front;
        int count = 0;
        while (count < size) {
            cout << "  " << (count + 1) << ". " << arr[current] << endl;
            current = (current + 1) % capacity;
            count++;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates the queue array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array deallocation
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Uses delete[] to deallocate array allocated in constructor.
     */
    ~StringCircularQueue() {
        delete[] arr;
    }
};

// ----------------------------------------------------------------------------
// 4. BINARY MIN-HEAP (Array-based)
// Used for: Priority Queue (School ranking)
// ----------------------------------------------------------------------------

class SchoolHeapNode {
public:
    string schoolID;
    string name;
    string sector;
    double rating;
    string subjects;
    
    SchoolHeapNode() : rating(0.0) {}
    SchoolHeapNode(string id, string n, string s, double r, string sub) 
        : schoolID(id), name(n), sector(s), rating(r), subjects(sub) {}
};

class SchoolMinHeap {
private:
    SchoolHeapNode* heap;
    int capacity;
    int heapSize;
    
    /**
     * [FUNCTION PURPOSE]
     * Restores min-heap property by moving node up the tree.
     * Used after insertion to maintain heap order.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) - Height of tree
     * Space Complexity: O(1) - Only uses temporary variable for swap
     * 
     * [PARAMETERS]
     * index: Index of node to heapify up
     * 
     * [ALGORITHM LOGIC]
     * Compares node with parent and swaps if parent has larger rating.
     * Continues until heap property is satisfied or root is reached.
     */
    void heapifyUp(int index) {
        while (index > 0 && heap[parent(index)].rating > heap[index].rating) {
            SchoolHeapNode temp = heap[parent(index)];
            heap[parent(index)] = heap[index];
            heap[index] = temp;
            index = parent(index);
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Restores min-heap property by moving node down the tree.
     * Used after extraction to maintain heap order.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) - Height of tree
     * Space Complexity: O(1) - Only uses temporary variable for swap
     * 
     * [PARAMETERS]
     * index: Index of node to heapify down
     * 
     * [ALGORITHM LOGIC]
     * Compares node with children and swaps with smallest child if needed.
     * Recursively continues until heap property is satisfied or leaf is reached.
     */
    void heapifyDown(int index) {
        int smallest = index;
        int left = leftChild(index);
        int right = rightChild(index);
        
        if (left < heapSize && heap[left].rating < heap[smallest].rating) {
            smallest = left;
        }
        if (right < heapSize && heap[right].rating < heap[smallest].rating) {
            smallest = right;
        }
        
            if (smallest != index) {
            SchoolHeapNode temp = heap[index];
            heap[index] = heap[smallest];
            heap[smallest] = temp;
            heapifyDown(smallest);
        }
    }
    
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs a min-heap for school ranking based on ratings.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array allocation
     * Space Complexity: O(n) - Allocates array of size capacity
     * 
     * [PARAMETERS]
     * cap: Initial capacity of the heap (default 1000)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates SchoolHeapNode array on heap. Array is deallocated in destructor.
     * Min-heap ensures O(log n) insertion and O(log n) extraction of minimum.
     */
    SchoolMinHeap(int cap = 1000) : capacity(cap), heapSize(0) {
        if (cap <= 0) {
            cerr << "Error: Invalid heap capacity. Using default capacity 1000." << endl;
            capacity = 1000;
        }
        heap = new SchoolHeapNode[capacity];
        if (!heap) {
            cerr << "Error: Memory allocation failed for heap!" << endl;
            capacity = 0;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands heap capacity by doubling when full to support dynamic growth.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing elements, then deletes old array.
     * Prevents heap overflow during school data loading.
     */
    void expandCapacity() {
        int newCapacity = capacity * 2;
        SchoolHeapNode* newHeap = new SchoolHeapNode[newCapacity];
        if (!newHeap) {
            cerr << "Error: Memory allocation failed for heap expansion!" << endl;
            return;
        }
        for (int i = 0; i < heapSize; i++) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Inserts a new school into the min-heap and maintains heap property.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) amortized - O(n) when expansion occurs, O(log n) for heapify
     * Space Complexity: O(1) - Only stores one node
     * 
     * [PARAMETERS]
     * id: School identifier
     * name: School name
     * sector: Sector location
     * rating: School rating (lower is better for min-heap)
     * subjects: Comma-separated list of subjects
     */
    void insert(string id, string name, string sector, double rating, string subjects) {
        if (heapSize >= capacity) {
            expandCapacity();
        }
        heap[heapSize] = SchoolHeapNode(id, name, sector, rating, subjects);
        heapifyUp(heapSize);
        heapSize++;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Extracts and returns the school with minimum rating from the heap.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) - Heapify down operation
     * Space Complexity: O(1) - Returns node by value
     * 
     * [RETURNS]
     * SchoolHeapNode with minimum rating, or empty node if heap is empty
     */
    SchoolHeapNode extractMin() {
        if (heapSize == 0) {
            return SchoolHeapNode();
        }
        SchoolHeapNode root = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        heapifyDown(0);
        return root;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Returns the school with minimum rating without removing it.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - Returns node by value
     * 
     * [RETURNS]
     * SchoolHeapNode at root (minimum rating), or empty node if heap is empty
     */
    SchoolHeapNode peekMin() {
        if (heapSize == 0) {
            return SchoolHeapNode();
        }
        return heap[0];
    }
    
    bool isEmpty() { return heapSize == 0; }
    int getSize() { return heapSize; }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates the heap array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array deallocation
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Uses delete[] to deallocate array allocated in constructor.
     */
    ~SchoolMinHeap() {
        delete[] heap;
    }
};

// Max-Heap for Hospitals (Emergency Beds)
class HospitalHeapNode {
public:
    string hospitalID;
    string name;
    string sector;
    int emergencyBeds;
    string specialization;
    
    HospitalHeapNode() : emergencyBeds(0) {}
    HospitalHeapNode(string id, string n, string s, int beds, string spec) 
        : hospitalID(id), name(n), sector(s), emergencyBeds(beds), specialization(spec) {}
};

class HospitalMaxHeap {
private:
    HospitalHeapNode* heap;
    int capacity;
    int heapSize;
    
    /**
     * [FUNCTION PURPOSE]
     * Restores max-heap property by moving node up the tree.
     * Used after insertion to maintain heap order (max-heap for emergency beds).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) - Height of tree
     * Space Complexity: O(1) - Only uses temporary variable for swap
     * 
     * [PARAMETERS]
     * index: Index of node to heapify up
     */
    void heapifyUp(int index) {
        while (index > 0 && heap[parent(index)].emergencyBeds < heap[index].emergencyBeds) {
            HospitalHeapNode temp = heap[parent(index)];
            heap[parent(index)] = heap[index];
            heap[index] = temp;
            index = parent(index);
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Restores max-heap property by moving node down the tree.
     * Used after extraction to maintain heap order.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) - Height of tree
     * Space Complexity: O(1) - Only uses temporary variable for swap
     * 
     * [PARAMETERS]
     * index: Index of node to heapify down
     */
    void heapifyDown(int index) {
        int largest = index;
        int left = leftChild(index);
        int right = rightChild(index);
        
        if (left < heapSize && heap[left].emergencyBeds > heap[largest].emergencyBeds) {
            largest = left;
        }
        if (right < heapSize && heap[right].emergencyBeds > heap[largest].emergencyBeds) {
            largest = right;
        }
        
        if (largest != index) {
            HospitalHeapNode temp = heap[index];
            heap[index] = heap[largest];
            heap[largest] = temp;
            heapifyDown(largest);
        }
    }
    
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs a max-heap for hospital emergency bed prioritization.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array allocation
     * Space Complexity: O(n) - Allocates array of size capacity
     * 
     * [PARAMETERS]
     * cap: Initial capacity of the heap (default 1000)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates HospitalHeapNode array on heap. Max-heap ensures hospitals
     * with most emergency beds are prioritized for emergency routing.
     */
    HospitalMaxHeap(int cap = 1000) : capacity(cap), heapSize(0) {
        if (cap <= 0) {
            cerr << "Error: Invalid heap capacity. Using default capacity 1000." << endl;
            capacity = 1000;
        }
        heap = new HospitalHeapNode[capacity];
        if (!heap) {
            cerr << "Error: Memory allocation failed for heap!" << endl;
            capacity = 0;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands heap capacity by doubling when full to support dynamic growth.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must copy all existing elements
     * Space Complexity: O(n) - Allocates new array of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new array, copies existing elements, then deletes old array.
     */
    void expandCapacity() {
        int newCapacity = capacity * 2;
        HospitalHeapNode* newHeap = new HospitalHeapNode[newCapacity];
        if (!newHeap) {
            cerr << "Error: Memory allocation failed for heap expansion!" << endl;
            return;
        }
        for (int i = 0; i < heapSize; i++) {
            newHeap[i] = heap[i];
        }
        delete[] heap;
        heap = newHeap;
        capacity = newCapacity;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Inserts a new hospital into the max-heap and maintains heap property.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) amortized - O(n) when expansion occurs, O(log n) for heapify
     * Space Complexity: O(1) - Only stores one node
     * 
     * [PARAMETERS]
     * id: Hospital identifier
     * name: Hospital name
     * sector: Sector location
     * beds: Number of emergency beds (higher is better for max-heap)
     * spec: Specialization
     */
    void insert(string id, string name, string sector, int beds, string spec) {
        if (heapSize >= capacity) {
            expandCapacity();
        }
        heap[heapSize] = HospitalHeapNode(id, name, sector, beds, spec);
        heapifyUp(heapSize);
        heapSize++;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Extracts and returns the hospital with maximum emergency beds from the heap.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(log n) - Heapify down operation
     * Space Complexity: O(1) - Returns node by value
     * 
     * [RETURNS]
     * HospitalHeapNode with maximum beds, or empty node if heap is empty
     */
    HospitalHeapNode extractMax() {
        if (heapSize == 0) {
            return HospitalHeapNode();
        }
        HospitalHeapNode root = heap[0];
        heap[0] = heap[heapSize - 1];
        heapSize--;
        heapifyDown(0);
        return root;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Returns the hospital with maximum emergency beds without removing it.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - Returns node by value
     * 
     * [RETURNS]
     * HospitalHeapNode at root (maximum beds), or empty node if heap is empty
     */
    HospitalHeapNode peekMax() {
        if (heapSize == 0) {
            return HospitalHeapNode();
        }
        return heap[0];
    }
    
    bool isEmpty() { return heapSize == 0; }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates the heap array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array deallocation
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Uses delete[] to deallocate array allocated in constructor.
     */
    ~HospitalMaxHeap() {
        delete[] heap;
    }
};

// ----------------------------------------------------------------------------
// 5. HASH TABLE (Separate Chaining)
// ----------------------------------------------------------------------------

/**
 * [DS JUSTIFICATION]
 * Why this DS? : Used Hash Table with Separate Chaining for fast lookups
 * (Bus numbers, CNIC, Medicine names, Product names) because hash tables
 * provide O(1) average time complexity for search, insert, and delete
 * operations. Separate chaining handles collisions by storing multiple
 * elements at the same index in a linked list, ensuring graceful degradation
 * to O(n) worst case only under heavy collision scenarios.
 * 
 * Polynomial Rolling Hash Function provides excellent distribution for
 * string keys, reducing collision probability and maintaining O(1) average
 * performance.
 * 
 * [COMPLEXITY]
 * Time Complexity (search/insert/delete): O(1) average, O(n) worst case
 * Space Complexity: O(n + m) where n is elements, m is table capacity
 */

class HashNode {
public:
    string key;
    void* value;  // Generic pointer to store any data type
    HashNode* next;
    
    HashNode(const string& k, void* v) : key(k), value(v), next(nullptr) {}
};

class HashTable {
private:
    HashNode** table;
    int capacity;
    int size;
    
    /**
     * [FUNCTION PURPOSE]
     * Polynomial Rolling Hash Function - converts string key to hash index.
     * Handles uppercase, lowercase, numbers, and special characters.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(k) where k is key length
     * Space Complexity: O(1) - Only uses local variables
     */
    int hashFunction(const string& key) const {
        const int p = 31;
        const int m = capacity;
        long long hashValue = 0;
        long long p_power = 1;
        
        for (int i = 0; i < key.length(); i++) {
            char c = key[i];
            int charValue = 0;
            
            // Convert character to a numeric value
            if (c >= 'a' && c <= 'z') {
                // Lowercase letters: 1-26
                charValue = c - 'a' + 1;
            } else if (c >= 'A' && c <= 'Z') {
                // Uppercase letters: 27-52
                charValue = c - 'A' + 27;
            } else if (c >= '0' && c <= '9') {
                // Numbers: 53-62
                charValue = c - '0' + 53;
            } else {
                // Special characters: use ASCII value mod 1000 to keep it reasonable
                charValue = (int)c % 1000;
            }
            
            hashValue = (hashValue + charValue * p_power) % m;
            p_power = (p_power * p) % m;
        }
        return hashValue % capacity;
    }
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs a hash table with separate chaining for collision resolution.
     * Uses prime number capacity (1009) for better hash distribution.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array allocation
     * Space Complexity: O(n) - Allocates array of pointers
     * 
     * [PARAMETERS]
     * cap: Initial capacity of the hash table (default 1009, a prime number)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates array of HashNode pointers on heap. Each bucket is initialized
     * to nullptr. Prime number capacity reduces collision probability.
     */
    HashTable(int cap = 1009) : capacity(cap), size(0) {
        if (cap <= 0) {
            cerr << "Error: Invalid hash table capacity. Using default capacity 1009." << endl;
            capacity = 1009;
        }
        table = new HashNode*[capacity];
        if (!table) {
            cerr << "Error: Memory allocation failed for hash table!" << endl;
            capacity = 0;
            return;
        }
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Rehashes the table when load factor exceeds 0.75 to maintain O(1) performance.
     * Doubles capacity and redistributes all elements using new hash function.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must rehash all existing elements
     * Space Complexity: O(n) - Allocates new table of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new table, rehashes all elements, then deletes old table.
     * Prevents performance degradation when table becomes too full.
     */
    void rehash() {
        if (size < capacity * 0.75) return;  // Load factor OK
        
        int oldCapacity = capacity;
        HashNode** oldTable = table;
        
        capacity = capacity * 2;
        table = new HashNode*[capacity];
        if (!table) {
            cerr << "Error: Memory allocation failed for rehashing!" << endl;
            table = oldTable;
            capacity = oldCapacity;
            return;
        }
        
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
        
        size = 0;
        for (int i = 0; i < oldCapacity; i++) {
            HashNode* node = oldTable[i];
            while (node) {
                HashNode* next = node->next;
                node->next = nullptr;
                // Re-insert using new hash function
                int index = hashFunction(node->key);
                if (index < 0 || index >= capacity) {
                    cerr << "Error: Invalid hash index during rehash!" << endl;
                    delete node;
                    node = next;
                    continue;
                }
                node->next = table[index];
                table[index] = node;
                size++;
                node = next;
            }
        }
        
        delete[] oldTable;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Inserts a key-value pair into the hash table using separate chaining.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average, O(n) worst case (amortized with rehashing)
     * Space Complexity: O(1) - Only creates one HashNode
     * 
     * [PARAMETERS]
     * key: String key for lookup
     * value: Generic pointer to value (caller manages value memory)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new HashNode on heap. Node is deallocated in remove() or destructor.
     * Rehashes automatically if load factor exceeds 0.75 to maintain performance.
     */
    void insert(string key, void* value) {
        if (capacity == 0) {
            cerr << "Error: Hash table not properly initialized!" << endl;
            return;
        }
        if (key.length() == 0) {
            cerr << "Warning: Attempting to insert empty key. Operation skipped." << endl;
            return;
        }
        if (!value) {
            cerr << "Warning: Attempting to insert null value for key '" << key << "'." << endl;
        }
        
        if (keyExists(key)) {
            return;
        }
        
        rehash();
        
        int index = hashFunction(key);
        if (index < 0 || index >= capacity) {
            cerr << "Error: Hash function returned invalid index: " << index << endl;
            return;
        }
        HashNode* newNode = new HashNode(key, value);
        if (!newNode) {
            cerr << "Error: Memory allocation failed for hash node!" << endl;
            return;
        }
        newNode->next = table[index];
        table[index] = newNode;
        size++;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Searches for a key in the hash table and returns its associated value.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average, O(n) worst case (when all keys hash to same bucket)
     * Space Complexity: O(1) - No additional space used
     * 
     * [PARAMETERS]
     * key: String key to search for
     * 
     * [RETURNS]
     * Pointer to value if found, nullptr otherwise
     */
    void* search(string key) {
        if (capacity == 0) return nullptr;
        if (key.length() == 0) return nullptr;
        int index = hashFunction(key);
        if (index < 0 || index >= capacity) return nullptr;
        HashNode* temp = table[index];
        while (temp) {
            if (temp->key == key) {
                return temp->value;
            }
            temp = temp->next;
        }
        return nullptr;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Checks if a key exists in the hash table (for duplicate detection).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average, O(n) worst case
     * Space Complexity: O(1) - No additional space used
     * 
     * [PARAMETERS]
     * key: String key to check
     * 
     * [RETURNS]
     * true if key exists, false otherwise
     */
    bool keyExists(string key) {
        return search(key) != nullptr;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Removes a key-value pair from the hash table.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) average, O(n) worst case
     * Space Complexity: O(1) - Only deletes one node
     * 
     * [PARAMETERS]
     * key: String key to remove
     * 
     * [RETURNS]
     * true if key was found and removed, false otherwise
     * 
     * [MEMORY MANAGEMENT]
     * Manually deletes HashNode using delete operator.
     * Updates chain pointers to maintain list structure.
     */
    bool remove(string key) {
        int index = hashFunction(key);
        HashNode* temp = table[index];
        HashNode* prev = nullptr;
        
        while (temp) {
            if (temp->key == key) {
                if (prev) {
                    prev->next = temp->next;
                } else {
                    table[index] = temp->next;
                }
                delete temp;
                size--;
                return true;
            }
            prev = temp;
            temp = temp->next;
        }
        return false;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Retrieves all values from the hash table for census reports and statistics.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) where n is the number of entries
     * Space Complexity: O(1) - Fills provided array
     * 
     * [PARAMETERS]
     * values: Pre-allocated array to store value pointers
     * count: Output parameter for number of values found
     * 
     * [MEMORY MANAGEMENT]
     * Caller must provide pre-allocated array. Function only fills the array.
     */
    void getAllValues(void** values, int& count) {
        count = 0;
        if (!values || capacity == 0) return;
        
        for (int i = 0; i < capacity; i++) {
            HashNode* temp = table[i];
            while (temp) {
                values[count++] = temp->value;
                temp = temp->next;
            }
        }
    }
    
    // Get the current size of the hash table
    int getSize() const {
        return size;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all hash nodes and the table array.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(n) - Must traverse all chains
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Iteratively deletes all HashNodes in each bucket chain, then deletes
     * the table array. Prevents memory leaks when hash table is destroyed.
     */
    ~HashTable() {
        for (int i = 0; i < capacity; i++) {
            HashNode* temp = table[i];
            while (temp) {
                HashNode* toDelete = temp;
                temp = temp->next;
                delete toDelete;
            }
        }
        delete[] table;
    }
};

// ----------------------------------------------------------------------------
// 6. N-ARY TREE (General Tree)
// Used for: Islamabad Administrative Hierarchy (Sector -> Street -> House)
// Structure: First-Child, Next-Sibling representation
// ----------------------------------------------------------------------------

class TreeNode {
public:
    string data;
    string type;  // "Sector", "Street", "House", "Family", "Resident"
    TreeNode* firstChild;
    TreeNode* nextSibling;
    
    TreeNode(string d, string t) : data(d), type(t), firstChild(nullptr), nextSibling(nullptr) {}
};

class NaryTree {
private:
    TreeNode* root;
    
    // Time Complexity: O(n) - Tree traversal
    TreeNode* findNode(TreeNode* node, string data, string type) {
        if (!node) return nullptr;
        if (node->data == data && node->type == type) return node;
        
        TreeNode* result = findNode(node->firstChild, data, type);
        if (result) return result;
        
        return findNode(node->nextSibling, data, type);
    }
    
    // Time Complexity: O(n) - Tree traversal
    void insertChild(TreeNode* parent, TreeNode* child) {
        if (!parent->firstChild) {
            parent->firstChild = child;
        } else {
            TreeNode* temp = parent->firstChild;
            while (temp->nextSibling) {
                temp = temp->nextSibling;
            }
            temp->nextSibling = child;
        }
    }
    
    // Time Complexity: O(n) - Tree traversal
    int countResidents(TreeNode* node) {
        if (!node) return 0;
        int count = 0;
        if (node->type == "Resident") count = 1;
        count += countResidents(node->firstChild);
        count += countResidents(node->nextSibling);
        return count;
    }
    
public:
    NaryTree() : root(nullptr) {}
    
    // Time Complexity: O(n) - Tree search
    // Hierarchy: Sector -> Street -> House -> Family -> Resident
    void insert(string sector, string street, string house, string resident, string familyName = "") {
        TreeNode* sectorNode = nullptr;
        TreeNode* streetNode = nullptr;
        TreeNode* houseNode = nullptr;
        TreeNode* familyNode = nullptr;
        
        if (!root) {
            root = new TreeNode("Islamabad", "City");
        }
        
        // Find or create Sector
        sectorNode = findNode(root, sector, "Sector");
        if (!sectorNode) {
            sectorNode = new TreeNode(sector, "Sector");
            insertChild(root, sectorNode);
        }
        
        // Find or create Street
        streetNode = findNode(sectorNode, street, "Street");
        if (!streetNode) {
            streetNode = new TreeNode(street, "Street");
            insertChild(sectorNode, streetNode);
        }
        
        // Find or create House
        houseNode = findNode(streetNode, house, "House");
        if (!houseNode) {
            houseNode = new TreeNode(house, "House");
            insertChild(streetNode, houseNode);
        }
        
        // Extract family name from resident name if not provided
        if (familyName.length() == 0 && resident.length() > 0) {
            // Extract last word as family name
            int lastSpace = static_cast<int>(resident.length() - 1);
            while (lastSpace >= 0 && resident[lastSpace] != ' ') {
                lastSpace--;
            }
            if (lastSpace >= 0 && lastSpace < (int)resident.length() - 1) {
                familyName = resident.substr(lastSpace + 1);
            } else {
                // If no space found, use first part as family name
                familyName = resident;
            }
        }
        
        // If still no family name, use "Family" as default
        if (familyName.length() == 0) {
            familyName = "Family";
        }
        
        // Find or create Family
        familyNode = findNode(houseNode, familyName, "Family");
        if (!familyNode) {
            familyNode = new TreeNode(familyName, "Family");
            insertChild(houseNode, familyNode);
        }
        
        // Add Resident under Family
        TreeNode* residentNode = new TreeNode(resident, "Resident");
        insertChild(familyNode, residentNode);
    }
    
    // Time Complexity: O(n) - Tree traversal
    void displayHierarchy(TreeNode* node, int level = 0) {
        if (!node) return;
        
        for (int i = 0; i < level; i++) cout << "  ";
        cout << node->type << ": " << node->data << endl;
        
        displayHierarchy(node->firstChild, level + 1);
        displayHierarchy(node->nextSibling, level);
    }
    
    // Time Complexity: O(n) - Tree traversal
    int getPopulationBySector(string sector) {
        TreeNode* sectorNode = findNode(root, sector, "Sector");
        if (!sectorNode) return 0;
        return countResidents(sectorNode);
    }
    
    void display() {
        displayHierarchy(root);
    }
    
    TreeNode* getRoot() { return root; }
    
    // Time Complexity: O(n) - Recursive tree traversal
    void deleteTree(TreeNode* node) {
        if (!node) return;
        deleteTree(node->firstChild);
        deleteTree(node->nextSibling);
        delete node;
    }
    
    // Time Complexity: O(n) - Deletes all nodes in tree
    ~NaryTree() {
        deleteTree(root);
        root = nullptr;
    }
};

// ----------------------------------------------------------------------------
// 7. GRAPH (Adjacency List)
// Used for: Map/Transport network
// Structure: Array of Linked Lists
// ----------------------------------------------------------------------------

class GraphNode {
public:
    int vertex;
    double weight;
    GraphNode* next;
    
    GraphNode(int v, double w) : vertex(v), weight(w), next(nullptr) {}
};

class Graph {
    friend class CityRenderer; // Allow renderer to access adjacency list for drawing roads
private:
    GraphNode** adjList;
    string* stopNames;
    int numVertices;
    int maxVertices;
    
public:
    /**
     * [FUNCTION PURPOSE]
     * Constructs an adjacency list representation of the transport network graph.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Array allocation
     * Space Complexity: O(V) - Allocates arrays for V vertices
     * 
     * [PARAMETERS]
     * maxV: Maximum number of vertices (default 1000)
     * 
     * [MEMORY MANAGEMENT]
     * Allocates array of GraphNode pointers (adjacency lists) and string array
     * for vertex names. Both arrays are deallocated in destructor.
     */
    Graph(int maxV = 1000) : maxVertices(maxV), numVertices(0) {
        if (maxV <= 0) {
            cerr << "Error: Invalid graph size. Using default size 1000." << endl;
            maxVertices = 1000;
        }
        adjList = new GraphNode*[maxVertices];
        stopNames = new string[maxVertices];
        if (!adjList || !stopNames) {
            cerr << "Error: Memory allocation failed for graph!" << endl;
            maxVertices = 0;
            return;
        }
        for (int i = 0; i < maxVertices; i++) {
            adjList[i] = nullptr;
            stopNames[i] = "";
        }
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Expands graph capacity by doubling when vertex limit is reached.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Must copy all existing vertices
     * Space Complexity: O(V) - Allocates new arrays of double size
     * 
     * [MEMORY MANAGEMENT]
     * Allocates new arrays, copies existing data, then deletes old arrays.
     * Prevents graph overflow during stop loading.
     */
    void expandCapacity() {
        int newCapacity = maxVertices * 2;
        GraphNode** newAdjList = new GraphNode*[newCapacity];
        string* newStopNames = new string[newCapacity];
        
        if (!newAdjList || !newStopNames) {
            cerr << "Error: Memory allocation failed for graph expansion!" << endl;
            if (newAdjList) delete[] newAdjList;
            if (newStopNames) delete[] newStopNames;
            return;
        }
        
        for (int i = 0; i < numVertices; i++) {
            newAdjList[i] = adjList[i];
            newStopNames[i] = stopNames[i];
        }
        
        for (int i = numVertices; i < newCapacity; i++) {
            newAdjList[i] = nullptr;
            newStopNames[i] = "";
        }
        
        delete[] adjList;
        delete[] stopNames;
        
        adjList = newAdjList;
        stopNames = newStopNames;
        maxVertices = newCapacity;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Adds a vertex (stop) to the graph.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - Only stores one string
     */
    int addVertex(const string& name) {
        if (numVertices >= maxVertices) {
            expandCapacity();  // Dynamic resize instead of failing
        }
        stopNames[numVertices] = name;
        return numVertices++;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Finds the vertex index by name (linear search).
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V) - Linear search through vertices
     * Space Complexity: O(1) - No additional space used
     */
    int findVertex(const string& name) const {
        for (int i = 0; i < numVertices; i++) {
            if (stopNames[i] == name) return i;
        }
        return -1;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Returns the name of a vertex by its index.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct array access
     * Space Complexity: O(1) - Returns string by value
     */
    string getVertexName(int index) const {
        if (index >= 0 && index < numVertices) {
            return stopNames[index];
        }
        return "";
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Returns the number of vertices in the graph.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Direct access
     * Space Complexity: O(1) - No additional space
     */
    int getNumVertices() const { return numVertices; }
    
    /**
     * [FUNCTION PURPOSE]
     * Gets the weight of an edge between two vertices.
     * Returns 0.0 if no edge exists, or a large value if vertices are invalid.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(E) where E is edges from src vertex
     * Space Complexity: O(1)
     */
    double getEdgeWeight(int src, int dest) const {
        if (src < 0 || src >= numVertices || dest < 0 || dest >= numVertices) {
            return 999999.0; // Invalid vertices
        }
        GraphNode* temp = adjList[src];
        while (temp) {
            if (temp->vertex == dest) {
                return temp->weight;
            }
            temp = temp->next;
        }
        return 0.0; // No edge exists
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Adds a weighted edge between two vertices.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(1) - Linked list insertion at head
     * Space Complexity: O(1) - Creates one edge node
     */
    void addEdge(int src, int dest, double weight) {
        if (src < 0 || src >= numVertices || dest < 0 || dest >= numVertices) {
            cerr << "Error: Invalid vertex indices for edge (" << src << ", " << dest << ")" << endl;
            return;
        }
        if (weight < 0) {
            cerr << "Warning: Negative edge weight detected. Using absolute value." << endl;
            weight = (weight < 0) ? -weight : weight;
        }
        
        GraphNode* temp = adjList[src];
        while (temp) {
            if (temp->vertex == dest) {
                if (weight < temp->weight) {
                    temp->weight = weight;
                }
                return;
            }
            temp = temp->next;
        }
        
        GraphNode* newNode = new GraphNode(dest, weight);
        if (!newNode) {
            cerr << "Error: Memory allocation failed for graph edge!" << endl;
            return;
        }
        newNode->next = adjList[src];
        adjList[src] = newNode;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Implements Dijkstra's shortest path algorithm to find shortest path
     * from source to destination vertex.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2) - Standard Dijkstra with array-based priority queue
     * Space Complexity: O(V) - Distance, parent, and visited arrays
     */
    void dijkstra(int src, int dest, int* parent, double* dist) const {
        const double INF = 999999.0;  // Large value representing infinity
        bool* visited = new bool[numVertices];
        
        for (int i = 0; i < numVertices; i++) {
            dist[i] = INF;
            visited[i] = false;
            parent[i] = -1;
        }
        
        dist[src] = 0;
        
        // Main Dijkstra loop: find shortest path to all vertices
        for (int count = 0; count < numVertices - 1; count++) {
            int u = -1;
            double minDist = INF;
            
            // Find unvisited vertex with minimum distance
            for (int v = 0; v < numVertices; v++) {
                if (!visited[v] && dist[v] < minDist) {
                    minDist = dist[v];
                    u = v;
                }
            }
            
            if (u == -1) break;
            visited[u] = true;
            
            // Relax edges from selected vertex
            GraphNode* temp = adjList[u];
            while (temp) {
                int v = temp->vertex;
                if (!visited[v] && dist[u] != INF && dist[u] + temp->weight < dist[v]) {
                    dist[v] = dist[u] + temp->weight;
                    parent[v] = u;
                }
                temp = temp->next;
            }
        }
        
        delete[] visited;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Finds and prints the shortest path between two stops using Dijkstra's
     * algorithm, including path reconstruction.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V^2) - Dijkstra's algorithm dominates
     * Space Complexity: O(V) - For path reconstruction stack
     */
    void printShortestPath(const string& srcName, const string& destName) const {
        if (numVertices == 0) {
            cerr << "Error: Graph is empty. No stops loaded." << endl;
            return;
        }
        
        int src = findVertex(srcName);
        int dest = findVertex(destName);
        
        // If exact match not found, try fuzzy/partial matching for source
        if (src == -1) {
            string bestMatch = "";
            double bestScore = 0.0;
            int bestIndex = -1;
            
            for (int i = 0; i < numVertices; i++) {
                string stopName = getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                string normalizedSrc = Utils::toUpper(srcName);
                
                // First try substring matching (faster)
                if (normalizedStop.find(normalizedSrc) != string::npos || 
                    normalizedSrc.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    src = i;
                    break; // Take first substring match
                }
                
                // If no substring match, calculate similarity
                double score = Utils::calculateSimilarity(srcName, stopName);
                if (score > bestScore) {
                    bestScore = score;
                    bestMatch = stopName;
                    bestIndex = i;
                }
            }
            
            // Use best similarity match if above threshold
            if (src == -1 && bestScore >= 0.6) {
                src = bestIndex;
                cout << "Note: Using source '" << bestMatch << "' (matched from '" << srcName << "', similarity: " << (int)(bestScore * 100) << "%)" << endl;
            }
        }
        
        // If exact match not found, try fuzzy/partial matching for destination
        if (dest == -1) {
            string bestMatch = "";
            double bestScore = 0.0;
            int bestIndex = -1;
            
            for (int i = 0; i < numVertices; i++) {
                string stopName = getVertexName(i);
                string normalizedStop = Utils::toUpper(stopName);
                string normalizedDest = Utils::toUpper(destName);
                
                // First try substring matching (faster)
                if (normalizedStop.find(normalizedDest) != string::npos || 
                    normalizedDest.find(normalizedStop) != string::npos) {
                    bestMatch = stopName;
                    dest = i;
                    break; // Take first substring match
                }
                
                // If no substring match, calculate similarity
                double score = Utils::calculateSimilarity(destName, stopName);
                if (score > bestScore) {
                    bestScore = score;
                    bestMatch = stopName;
                    bestIndex = i;
                }
            }
            
            // Use best similarity match if above threshold
            if (dest == -1 && bestScore >= 0.6) {
                dest = bestIndex;
                cout << "Note: Using destination '" << bestMatch << "' (matched from '" << destName << "', similarity: " << (int)(bestScore * 100) << "%)" << endl;
            }
        }
        
        // If still not found, show suggestions
        if (src == -1) {
            cerr << "Error: Source stop '" << srcName << "' not found." << endl;
            // Show similar stops
            cout << "\nDid you mean one of these?" << endl;
            
            // Calculate similarity for all stops and find top 3
            struct MatchInfo {
                string name;
                double score = 0.0;
            };
            MatchInfo* matches = new MatchInfo[numVertices];
            for (int i = 0; i < numVertices; i++) {
                matches[i].name = getVertexName(i);
                matches[i].score = Utils::calculateSimilarity(srcName, matches[i].name);
            }
            
            // Simple bubble sort to get top 3 (only need top 3, so partial sort)
            for (int i = 0; i < 3 && i < numVertices - 1; i++) {
                for (int j = 0; j < numVertices - 1 - i; j++) {
                    if (matches[j].score < matches[j + 1].score) {
                        MatchInfo temp = matches[j];
                        matches[j] = matches[j + 1];
                        matches[j + 1] = temp;
                    }
                }
            }
            
            // Show top 3 matches above threshold
            int shown = 0;
            for (int i = 0; i < numVertices && shown < 3; i++) {
                if (matches[i].score >= 0.3) {
                    cout << "  - " << matches[i].name << " (similarity: " << (int)(matches[i].score * 100) << "%)" << endl;
                    shown++;
                }
            }
            if (shown == 0) {
                cout << "  No similar stops found." << endl;
            }
            delete[] matches;
            return;
        }
        if (dest == -1) {
            cerr << "Error: Destination stop '" << destName << "' not found." << endl;
            // Show similar stops
            cout << "\nDid you mean one of these?" << endl;
            
            // Calculate similarity for all stops and find top 3
            struct MatchInfo {
                string name;
                double score = 0.0;
            };
            MatchInfo* matches = new MatchInfo[numVertices];
            for (int i = 0; i < numVertices; i++) {
                matches[i].name = getVertexName(i);
                matches[i].score = Utils::calculateSimilarity(destName, matches[i].name);
            }
            
            // Simple bubble sort to get top 3 (only need top 3, so partial sort)
            for (int i = 0; i < 3 && i < numVertices - 1; i++) {
                for (int j = 0; j < numVertices - 1 - i; j++) {
                    if (matches[j].score < matches[j + 1].score) {
                        MatchInfo temp = matches[j];
                        matches[j] = matches[j + 1];
                        matches[j + 1] = temp;
                    }
                }
            }
            
            // Show top 3 matches above threshold
            int shown = 0;
            for (int i = 0; i < numVertices && shown < 3; i++) {
                if (matches[i].score >= 0.3) {
                    cout << "  - " << matches[i].name << " (similarity: " << (int)(matches[i].score * 100) << "%)" << endl;
                    shown++;
                }
            }
            if (shown == 0) {
                cout << "  No similar stops found." << endl;
            }
            delete[] matches;
            return;
        }
        if (src == dest) {
            cout << "Source and destination are the same: " << srcName << endl;
            cout << "Distance: 0 km" << endl;
            return;
        }
        
        int* parent = new int[numVertices];
        double* dist = new double[numVertices];
        if (!parent || !dist) {
            cerr << "Error: Memory allocation failed for path calculation!" << endl;
            if (parent) delete[] parent;
            if (dist) delete[] dist;
            return;
        }
        
        const double INF = 999999.0;
        
        dijkstra(src, dest, parent, dist);
        
        if (dist[dest] >= INF) {
            cout << "No path exists between " << srcName << " and " << destName << endl;
            cout << "The stops may be in disconnected parts of the network." << endl;
            delete[] parent;
            delete[] dist;
            return;
        }
        
        // Save the distance from Dijkstra
        double pathDistance = dist[dest];
        
        // Reconstruct path to get vertices in order
        int* pathVertices = new int[numVertices];
        int pathLength = 0;
        int current = dest;
        while (current != -1 && pathLength < numVertices) {
            pathVertices[pathLength] = current;
            pathLength++;
            current = parent[current];
        }
        
        // Reverse path to get source->destination order
        for (int i = 0; i < pathLength / 2; i++) {
            int tmp = pathVertices[i];
            pathVertices[i] = pathVertices[pathLength - 1 - i];
            pathVertices[pathLength - 1 - i] = tmp;
        }
        
        cout << fixed << setprecision(6);
        cout << "\n=== Distance Calculation Details ===" << endl;
        
        double recalculatedDistance = 0.0;
        for (int i = 0; i + 1 < pathLength; i++) {
            int from = pathVertices[i];
            int to = pathVertices[i + 1];
            string fromName = getVertexName(from);
            string toName = getVertexName(to);
            double edgeWeight = getEdgeWeight(from, to);
            
            if (edgeWeight > 0.0) {
                cout << "\nSegment " << (i + 1) << ": " << fromName << " -> " << toName << endl;
                cout << "  Edge Weight: " << fixed << setprecision(2) << edgeWeight << " km" << endl;
                recalculatedDistance += edgeWeight;
            }
        }
        
        if (recalculatedDistance > 0.0 && recalculatedDistance < INF) {
            pathDistance = recalculatedDistance;
        }
        
        cout << "\n=== Path Summary ===" << endl;
        cout << fixed << setprecision(2);
        cout << "Total Distance: " << pathDistance << " km" << endl;
        cout << "Path: ";
        
        for (int i = 0; i < pathLength; i++) {
            cout << getVertexName(pathVertices[i]);
            if (i < pathLength - 1) cout << " -> ";
        }
        cout << endl;
        
        delete[] pathVertices;
        delete[] parent;
        delete[] dist;
    }
    
    /**
     * [FUNCTION PURPOSE]
     * Destructor that deallocates all graph edges and arrays.
     * 
     * [COMPLEXITY]
     * Time Complexity: O(V + E) - Must traverse all adjacency lists
     * Space Complexity: O(1) - Only deallocates existing memory
     * 
     * [MEMORY MANAGEMENT]
     * Iteratively deletes all GraphNodes in each adjacency list, then deletes
     * the arrays. Prevents memory leaks when graph is destroyed.
     */
    ~Graph() {
        for (int i = 0; i < maxVertices; i++) {
            GraphNode* temp = adjList[i];
            while (temp) {
                GraphNode* toDelete = temp;
                temp = temp->next;
                delete toDelete;
            }
        }
        delete[] adjList;
        delete[] stopNames;
    }
};

#endif // DATASTRUCTURES_H

