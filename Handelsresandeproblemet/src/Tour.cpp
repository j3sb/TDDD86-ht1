// This is the .cpp file you will edit and turn in.
// We have provided a skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own.
// TODO: remove this comment header

#include <iostream>
#include "Tour.h"
#include "Node.h"
#include "Point.h"
#include "float.h"

Tour::Tour()
{
	// TODO: write this member
	path = nullptr;
}

Tour::~Tour()
{
	// TODO: write this member
	Node *start = path;
	Node *current = start->next;
	delete start;
	while (current != start)
	{
		Node *temp = current->next;
		delete current;
		current = temp;
	}
}

void Tour::show()
{
	// TODO: write this member
	Node *start = path;
	Node *current = start->next;
	cout << start->point << endl;
	while (current != start)
	{
		cout << current->point << endl;
		current = current->next;
	}
}

void Tour::draw(QGraphicsScene *scene)
{
	// TODO: write this member
	Node *start = path;
	Node *current = start->next;
	Node *last = start;
	while (current != start)
	{
		last->point.drawTo(current->point, scene);
		last = current;
		current = current->next;
	}
	last->point.drawTo(current->point, scene);
}

int Tour::size()
{
	Node *start = path;
	Node *current = start->next;

	int i = 1;
	while (current != start)
	{
		i++;
		current = current->next;
	}
	return i;
}

double Tour::distance()
{
	Node *start = path;
	Node *current = start->next;

	double dist = path->point.distanceTo(current->point);
	while (current != start)
	{
		dist += current->point.distanceTo(current->next->point);
		current = current->next;
	}
	return dist;
}

void Tour::insertAfter(Point &p, Node &after)
{
	Node *next = after.next;
	after.next = new Node(p, next);
}

void Tour::insertNearest(Point p)
{
	// TODO: write this member
	if (path == nullptr)
	{
		path = new Node(p, nullptr); // create object to get address
		path->next = path;
		return;
	}

	Node *nearest;
	double minDist; // get the biggest number possible
	Node *start = path;
	Node *current = start->next;

	nearest = start;
	minDist = p.distanceTo(start->point);

	while (current != start)
	{
		double currentDist = p.distanceTo(current->point);
		if (currentDist < minDist)
		{
			nearest = current;
			minDist = currentDist;
		}
		current = current->next;
	}

	insertAfter(p, *nearest);
}

void Tour::insertSmallest(Point p)
{
	// TODO: write this member
}
