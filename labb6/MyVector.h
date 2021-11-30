// alges694 och jonbo278
// A self made vector class for storing data

#ifndef MY_VECTOR_H
#define MY_VECTOR_H

#include "MyException.h"

#define DEFAULT_CAPACITY 1

template <typename T>
class MyVector
{

public:
	MyVector(); // constructor

	~MyVector(); // Deconstructor

	MyVector(const MyVector &other); // Constructor

	MyVector &operator=(const MyVector &other); // Konstruktoroperator

	void push_back(const T &); // Appends at back of vector

	void pop_back(); // Removes last element of vector

	T &operator[](unsigned i);

	const T &operator[](unsigned i) const;

	void remove(unsigned i); // Removes element on index i

	bool empty() const; // checks if they vector is empty

	T *begin(); // first element of array

	T *end(); // last element of array

	void clear(); // empty list

	unsigned size() const; // size of array

private:
	// array size
	unsigned capacity = DEFAULT_CAPACITY;
	// number of elements in array
	unsigned numberOfElements = 0;
	// array
	T *storage = new T[capacity];

	void resize(const unsigned &new_capacity); // resizes storage

	bool needToResizeUp(); // returns whenever storage is too small to store all elements

	bool needToResizeDown(); // returns whenever storage is big enough to be made smaller
};

template <typename T>
MyVector<T>::MyVector()
{
}

template <typename T>
MyVector<T>::~MyVector()
{
	delete[] storage;
}

template <typename T>
MyVector<T>::MyVector(const MyVector &other)
{
	for (int i = 0; i < other.numberOfElements; i++)
	{
		push_back(other[i]);
	}
}

template <typename T>
MyVector<T> &MyVector<T>::operator=(const MyVector &other)
{
	clear();
	for (int i = 0; i < other.numberOfElements; i++)
	{
		push_back(other[i]);
	}
}

template <typename T>
void MyVector<T>::push_back(const T &e)
{

	if (needToResizeUp())
	{
		// O(n)
		// resize(capacity + 1);
		// O(1)
		resize(capacity * 2);
	}
	numberOfElements++;
	storage[numberOfElements - 1] = e;
}

template <typename T>
void MyVector<T>::pop_back()
{
	numberOfElements--;

	if (needToResizeDown())
	{
		resize(capacity / 2);
	}
}

template <typename T>
T &MyVector<T>::operator[](unsigned i)
{
	return storage[i];
}

template <typename T>
const T &MyVector<T>::operator[](unsigned i) const
{
	return storage[i];
}

template <typename T>
bool MyVector<T>::empty() const
{
	return numberOfElements == 0;
}

template <typename T>
void MyVector<T>::clear()
{
	delete[] storage;
	capacity = DEFAULT_CAPACITY;
	numberOfElements = 0;
	storage = new T[capacity];
}

template <typename T>
unsigned MyVector<T>::size() const
{
	return numberOfElements;
}

template <typename T>
T *MyVector<T>::begin()
{
	return &storage[0];
}

template <typename T>
T *MyVector<T>::end()
{
	return &storage[numberOfElements];
}

template <typename T>
bool MyVector<T>::needToResizeUp()
{
	return capacity < numberOfElements + 1;
}

template <typename T>
bool MyVector<T>::needToResizeDown()
{
	return numberOfElements < capacity / 4;
}

template <typename T>
void MyVector<T>::resize(const unsigned &new_capacity)
{
	capacity = new_capacity;
	T *new_storage = new T[new_capacity];
	for (int i = 0; i < numberOfElements; i++)
	{
		new_storage[i] = storage[i];
	}
	delete[] storage;
	storage = new_storage;
}

#endif // MY_VECTOR_H
