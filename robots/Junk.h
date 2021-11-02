/**
 * Copyright (C) David Wolfe, 1999.  All rights reserved.
 * Ported to Qt and adapted for TDDD86, 2015.
 */

#ifndef JUNK_H
#define JUNK_H

#include "Robot.h"
#include <QGraphicsScene>

class Junk : public Robot
{
public:
	// uses robot's constructor
	Junk(const Point &p) : Robot(p) {}

	// clones the object
	Junk* clone() const;
	/*
    * Draws this junk onto the given QGraphicsScene.
    */
	void draw(QGraphicsScene *scene) const;
	// Junk does not crash, empty function
	void doCrash() override;
	// junk cannot move. Returns false
	bool canMove() const override;
	// junk cannot crash. Returns false
	bool justCrashed() const override;
	// Junk still can't move. empty function
	void moveTowards(const Unit &) override;
};

#endif // JUNK_H
