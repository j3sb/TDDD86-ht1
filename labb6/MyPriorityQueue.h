// alges694 och jonbo278
// A priorityqueue for storing data in a min-heap

#ifndef MY_PRIORITY_QUEUE_H
#define MY_PRIORITY_QUEUE_H

#include "MyVector.h"
#include "MyException.h"

#include <vector>

using namespace std;

template <typename T, typename C>
class MyPriorityQueue
{
public:
	MyPriorityQueue(); // default constructor

	~MyPriorityQueue(); // default deconstructor

	void push(const T &t); // adds an element to the priorityQueue

	T top() const; // returns the first element of the priorityQueue

	void pop(); // removes the top element

	bool empty() const; // returns true whenever the queue is empty

private:
	MyVector<T> heap;
	// vector<T> heap;

	C strictly_larger_operator;

	int getLeftChild(const int &index); // returns index of left child

	int getRightChild(const int &index); // returns index of right child

	int getParent(const int &index); // returns index of parent

	bool isLeaf(const int &index); // checks if a given index is a leaf node

	void swap(const int &a, const int &b); // swaps the element on index a and b
};

template <typename T, typename C>
MyPriorityQueue<T, C>::MyPriorityQueue()
{
}

template <typename T, typename C>
MyPriorityQueue<T, C>::~MyPriorityQueue()
{
}

template <typename T, typename C>
void MyPriorityQueue<T, C>::push(const T &t)
{
	heap.push_back(t);
	int index = heap.size() - 1;

	int parent = getParent(index);
	while (strictly_larger_operator(heap[parent], heap[index]))
	{
		swap(index, parent);
		index = parent;
		parent = getParent(index);
	}
}

template <typename T, typename C>
T MyPriorityQueue<T, C>::top() const
{
	return heap[0];
}

template <typename T, typename C>
void MyPriorityQueue<T, C>::pop()
{
	swap(0, heap.size() - 1);
	heap.pop_back();

	// sift down
	int index = 0;
	int left = getLeftChild(index);
	int right = getRightChild(index);
	bool hasRightChild = right < heap.size();

	while (!isLeaf(index) &&
		   (strictly_larger_operator(heap[index], heap[left]) ||
			(hasRightChild &&
			 strictly_larger_operator(heap[index], heap[right]))))
	{
		// there are 2 possible cases when the node is not a leaf:
		if (hasRightChild)
		{
			if (strictly_larger_operator(heap[left], heap[right]))
			{
				swap(index, right);
				index = right;
			}
			else
			{
				swap(index, left);
				index = left;
			}
		}
		else
		{
			swap(index, left);
			index = left;
		}

		left = getLeftChild(index);
		right = getRightChild(index);
		hasRightChild = right < heap.size();
	}
}

template <typename T, typename C>
bool MyPriorityQueue<T, C>::empty() const
{
	return heap.empty();
}

template <typename T, typename C>
int MyPriorityQueue<T, C>::getLeftChild(const int &index)
{
	return index * 2 + 1;
}

template <typename T, typename C>
int MyPriorityQueue<T, C>::getRightChild(const int &index)
{
	return index * 2 + 2;
}

template <typename T, typename C>
int MyPriorityQueue<T, C>::getParent(const int &index)
{
	return (index - 1) / 2;
}

template <typename T, typename C>
bool MyPriorityQueue<T, C>::isLeaf(const int &index)
{
	return heap.size() / 2 <= index;
}

template <typename T, typename C>
void MyPriorityQueue<T, C>::swap(const int &a, const int &b)
{
	T temp = heap[a];
	heap[a] = heap[b];
	heap[b] = temp;
}

#endif // MY_PRIORITY_QUEUE_H
