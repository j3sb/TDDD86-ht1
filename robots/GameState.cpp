/**
 * Copyright (C) David Wolfe, 1999.  All rights reserved.
 * Ported to Qt and adapted for TDDD86, 2015.
 * Updated for TDDD86, 2021.
 */

#include "GameState.h"
#include "utilities.h"
#include "constants.h"
#include <iostream>

GameState::GameState(int numberOfRobots)
{
	//std::cout << numberOfRobots << std::endl;
	// std::cout << "creating robots" << std::endl;
	for (int i = 0; i < numberOfRobots; i++)
	{

		// std::cout << "i: " << i << std::endl;
		Robot *robot = new Robot();
		while (!isEmpty(*robot))
		{
			delete robot;
			robot = new Robot();
		}
		robots.push_back(robot);
	}
	// std::cout << "created robots" << std::endl;
	teleportHero();
}

GameState::~GameState()
{
	//std::cout << robots.size() << std::endl;

	for (size_t i = 0; i < robots.size(); i++)
	{
		//std::cout << i << std::endl;
		delete robots[i];
	}
	//std::cout << "clearing" << std::endl;
	robots.clear();
	//std::cout << "after clearing" << std::endl;
}

GameState::GameState(const GameState& oldState){
	hero = oldState.hero;
	for(auto robot: oldState.robots){
		robots.push_back(robot->clone());
	}
}

GameState& GameState::operator=(const GameState& oldState)
{
	if (this != &oldState){
		hero = oldState.hero;


		for(int i = 0; i < robots.size(); i++){
			delete(robots[i]);
		}

		robots.clear();

		for(int i = 0; i < oldState.robots.size(); i++){
			robots.push_back(oldState.robots[i]->clone());
		}
		
	}
	return *this;
}

void GameState::draw(QGraphicsScene *scene) const
{
	// std::cout << "drawing scene" << std::endl;
	scene->clear();
	hero.draw(scene);
	for (auto &robot : robots)
		robot->draw(scene);
	// for (const Junk& junk: junks)
	//     junk.draw(scene);
}

void GameState::teleportHero()
{

	// std::cout << "teleporting hero" << std::endl;
	do
		hero.teleport();
	while (!isEmpty(hero));
	// std::cout << "teleported" << std::endl;
}

void GameState::moveRobots()
{
	// std::cout << "Move robots" << std::endl;
	for (auto &robot : robots)
		robot->moveTowards(hero);
}

void GameState::updateCrashes()
{
	for (unsigned i = 0; i < robots.size(); ++i)
	{
		// for(unsigned j=0; j < junks.size(); ++j){
		//     if(robots[i].at(junks[j])){
		//         robots[i].doCrash();
		//     }
		// }
		for (unsigned o = i + 1; o < robots.size(); ++o)
		{
			if (robots[i]->at(*robots[o]))
			{
				robots[i]->doCrash();
				robots[o]->doCrash();
			}
		}
	}
}

int GameState::countJustCrashed() const
{
	int numberDestroyed = 0;
	for (unsigned i = 0; i < robots.size(); ++i)
		if (robots[i]->justCrashed())
			numberDestroyed++;
	return numberDestroyed;
}

void GameState::junkTheCrashed()
{
	// std::cout << "before" << robots.size() << std::endl;
	for (unsigned i = 0; i < robots.size(); ++i)
	{
		if (robots[i]->justCrashed())
		{
			robots.push_back(new Junk(robots[i]->asPoint()));
			delete robots[i];
			robots[i] = robots[robots.size() - 1];
			robots.pop_back();
		}
	}
	// std::cout << "after" << robots.size() << std::endl;
}

bool GameState::stillLiveRobots() const
{
	for (unsigned i = 0; i < robots.size(); ++i)
		if (robots[i]->canMove())
			return true;
	return false;
}

bool GameState::heroDead() const
{
	for (auto &robot : robots)
	{
		if (hero.at(*robot))
		{
			return true;
		}
	}
	// for(const Junk& junk: junks){
	//     if(hero.at(junk)){
	//         return true;
	//     }
	// }
	return false;
}

void GameState::moveHeroTowards(const Point &dir)
{
	hero.moveTowards(dir);
}

Point GameState::getHeroAsPoint() const { return hero.asPoint(); }

/*
 * Free of robots and junk
 */
bool GameState::isEmpty(const Unit &unit) const
{
	// std::cout << robots.size() << std::endl;
	for (auto &robot : robots)
	{
		// std::cout << robot->asPoint().x << ", " << robot->asPoint().y << " = " << unit.asPoint().x << ", " << unit.asPoint().y << std::endl;
		if (robot->at(unit))
		{
			// std::cout << "false!" << std::endl;
			return false;
		}
	}
	// for(const Junk& junk: junks)
	//     if(junk.at(unit))
	//         return false;
	// std::cout << "true!" << std::endl;
	return true;
}
