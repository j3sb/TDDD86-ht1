/*
 * TDDD86 Pattern Recognition
 * This program computes and plots all line segments involving 4 points
 * in a file using Qt.
 * alges694 och jonbo278
 */

#include <QApplication>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <chrono>
#include <utility>
#include "Point.h"

// constants
static const int SCENE_WIDTH = 512;
static const int SCENE_HEIGHT = 512;

void render_points(QGraphicsScene *scene, const vector<Point> &points)
{
	for (const auto &point : points)
	{
		point.draw(scene);
	}
}

void render_line(QGraphicsScene *scene, const Point &p1, const Point &p2)
{
	p1.lineTo(scene, p2);
}

bool compareSlopes(const pair<double, Point> &i, const pair<double, Point> &j)
{
	return (i.first < j.first);
}

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);

	// open file
	string filename = "mystery10089.txt";
	ifstream input;
	input.open(filename);

	// the vector of points
	vector<Point> points;

	// read points from file
	int N;
	int x;
	int y;

	input >> N;

	for (int i = 0; i < N; ++i)
	{
		input >> x >> y;
		points.push_back(Point(x, y));
	}
	input.close();

	// setup graphical window
	QGraphicsView *view = new QGraphicsView();
	QGraphicsScene *scene = new QGraphicsScene(0, 0, SCENE_WIDTH, SCENE_HEIGHT);
	view->setScene(scene);
	// draw points to screen all at once
	render_points(scene, points);
	view->scale(1, -1); // screen y-axis is inverted
	view->resize(view->sizeHint());
	view->setWindowTitle("faster Pattern Recognition");
	view->show();

	// sort points by natural order
	// makes finding endpoints of line segments easy

	sort(points.begin(), points.end());
	auto begin = chrono::high_resolution_clock::now();

	// iterate through all combinations of 4 points
	// compares the slopes to all other points from each point as reference
	for (const Point &reference : points)
	{
		vector<pair<double, Point>> slopes;
		// generate list of slopes
		for (const Point &point : points)
		{
			slopes.push_back(pair<double, Point>(reference.slopeTo(point), point));
		}

		sort(slopes.begin(), slopes.end(), compareSlopes); // n log(n)

		int nb_slopes = 0;
		double current_slope = 0;

		// compares the slopes in the sorted list and draws when needed.
		for (const pair<double, Point> &slope : slopes)
		{
			double next_slope = slope.first;
			Point point = slope.second;

			// increment if same.
			if (next_slope == current_slope)
			{
				nb_slopes++;
			}
			else // else reset counter
			{
				nb_slopes = 1;
			}
			// update current_lutining
			current_slope = next_slope;
			
			// draw line when correct amount of slopes match
			if (nb_slopes >= 3)
			{
				render_line(scene, reference, point);
				a.processEvents(); // show rendered line
			}
		}
	}

	auto end = chrono::high_resolution_clock::now();
	cout << "Computing line segments took "
		 << std::chrono::duration_cast<chrono::milliseconds>(end - begin).count()
		 << " milliseconds." << endl;

	return a.exec(); // start Qt event loop
}