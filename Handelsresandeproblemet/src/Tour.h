// This is the .h file you will edit and turn in.
// We have provided a skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own, as well as on the members.
// TODO: remove this comment header

#ifndef TOUR_H
#define TOUR_H

#include "Node.h"
#include "Point.h"

class Tour
{
public:
	Tour();							  // create an empty tour
	~Tour();						  // free all (murica) memory used by list nodes
	void show();					  // print the tour to standard output
	void draw(QGraphicsScene *scene); // draw Tour on scene
	int size();						  // number of points on tour
	double distance();				  // return the total distance of the tour
	void insertNearest(Point p);	  // insert p using nearest neighbor heuristic	0->1->4 --3-- ->  0->1->4->3
	void insertSmallest(Point p);	  // insert p using smallest increase heuristic	0->1->4 --3-- ->  3->0->1->4 -> 0->3->1->4 -> 0->1->4->3 -> 0->1->3->4
	void insertMagic(Point p);	  // idk why but this gets better results than insertSmallest

private:
	Node *path;

	void insertAfter(Point &p, Node &after); 	// inserts new node, p, after 'after'

	void removeAfter(Node &after); 				// removes the node after "after"
};

#endif // TOUR_H
