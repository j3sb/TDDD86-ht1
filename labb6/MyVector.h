// This is the first .h file you will edit
// We have provided a skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own, as well as on the members.
// TODO: remove this comment header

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

	void resize(unsigned new_capacity); // resizes storage

	bool needToResizeUp(); // returns whenever storage is too small to store all elements

	bool needToResizeDown(); // returns whenever storage is big enough to be made smaller
};

/*
#include <iostream>
using namespace std;
*/

template <typename T>
MyVector<T>::MyVector()
{
	// cout << "called constructor capacity: " << capacity << " noe: " << numberOfElements << endl;
}

template <typename T>
MyVector<T>::~MyVector()
{
    delete [] storage;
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
	for (int i = 0; i < other.numberOfElements; i++)
	{
		push_back(other[i]);
	}
	other.clear();
}

template <typename T>
void MyVector<T>::push_back(const T &e)
{
	numberOfElements++;
	if (needToResizeUp())
	{
        resize(capacity * 2);
	}
	storage[numberOfElements - 1] = e;

	// cout << "element " << numberOfElements - 1 << ": " << storage[numberOfElements - 1] << " capacity: " << capacity << " noe: " << numberOfElements << endl;
}

template <typename T>
void MyVector<T>::pop_back()
{
	numberOfElements--;
	if (needToResizeDown())
	{
		resize(capacity / 2);
	}
	// cout << "element " << numberOfElements - 1 << ": " << storage[numberOfElements - 1] << " capacity: " << capacity << " noe: " << numberOfElements << endl;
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
    delete [] storage;
    capacity = 1;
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
	return storage[0];
}

template <typename T>
T *MyVector<T>::end()
{
	return storage[numberOfElements - 1];
}

template <typename T>
bool MyVector<T>::needToResizeUp()
{
	return capacity < numberOfElements;
}

template <typename T>
bool MyVector<T>::needToResizeDown()
{
	return numberOfElements < capacity / 2;
}

template <typename T>
void MyVector<T>::resize(unsigned new_capacity)
{
	capacity = new_capacity;
	T *new_storage = new T[new_capacity];
	for (int i = 0; i < numberOfElements - 1; i++)
	{
		new_storage[i] = storage[i];
    }
    delete [] storage;
	storage = new_storage;
}

#endif // MY_VECTOR_H
