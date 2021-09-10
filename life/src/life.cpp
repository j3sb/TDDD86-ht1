// Algot E. (Alges694) och Jonas B. (jonbo278)

#include <iostream>
#include "grid.h"
#include "lifeutil.h"
#include <string>
#include <fstream>

#define CELL "X"
#define EMPTY "."


bool isEmpty(const Grid<bool> &grid);
void showGrid(const Grid<bool> &grid);
void advanceGrid(Grid<bool> &grid);

using namespace std;

// Runs life from a text file
int main() {

    // Done: Finish the program!
	cout << "enter a filename pliss" << endl;
    string fileName;
	cin >> fileName;
	cout << fileName << endl;

	// read and print file
    ifstream inputFile;
	inputFile.open(fileName);
	string line;
	while (getline(inputFile, line)) {
		cout << line << endl;
	}
    
	// generate grid object

	// back to first line
	inputFile.clear();
	inputFile.seekg(0);
    
	// get height
	getline(inputFile, line);
	int height = stoi(line);
	
    // get width
    getline(inputFile, line);
    int width = stoi(line);

    // creating grid  
	Grid<bool> grid = Grid<bool>(height, width);

    // set values in grid
	char c;
    int row = 0;
    int column = 0;

	int count = 0;
    while(inputFile.get(c)){
        
		if(c == '#'){
			break;
		}
		
        if(c != '\n' && c != '\r'){
			column = count % width;
			row = count / width;

			cout << "col: " << column << " row: " << row << " char: " << c << endl;

			// if there is a cell (X), grid value is true
			grid.set(row, column, c == 'X');

			count++;
        }
		
	}

    inputFile.close();

	cout << grid.toString() << endl;
	
	
	
	//clearConsole();
	while(true){

		cout << "(a)nimate - (t)ick - (q)uit: ";
		char command;
		cin >> command;
		cout << endl;
		switch(command){
			case 'a':
				while(true){
					clearConsole();
					showGrid(grid);
					if(isEmpty(grid)){
						cout << "Have a nice Life! "  << endl;
						return 0;
					}
					advanceGrid(grid);
					pause(100);
				}
			case 't':
				showGrid(grid);
				advanceGrid(grid);
			break;
			case 'q':
				cout << "Have a nice Life! "  << endl;
				return 0;
			break;
			default:
				cout << "wot???" << endl;
		}
	}
	
    cout << "Have a nice Life! "  << endl;
    return 0;
}

// Checks grid for active cells
bool isEmpty(const Grid<bool>& grid){
	for(int y = 0; y < grid.numRows(); y++){
		for(int x = 0; x < grid.numCols(); x++){
			if(grid.get(y,x)){
				return false;
			}
		}
	}
	return true;
}

// Displays the grid in console
void showGrid(const Grid<bool>& grid){
	for(int y = 0; y < grid.numRows(); y++){
		for(int x = 0; x < grid.numCols(); x++){
			if(grid.get(y,x)){
				cout << CELL;
			}
			else{
				cout << EMPTY;
			}
		}
		
		cout << endl;
	}
}

// Iterates the grid once
void advanceGrid(Grid<bool>& grid){
	// advance grid
	Grid<bool> tempGrid = Grid<bool>(grid.numRows(), grid.numCols());
	for(int y = 0; y < grid.numRows(); y++){
		for(int x = 0; x < grid.numCols(); x++){
			// count neighbours
			int count = 0;
			for(int y_offset = -1; y_offset <= 1; y_offset++){
				for(int x_offset = -1; x_offset <= 1; x_offset++){
					if(grid.inBounds(y + y_offset, x + x_offset)){
						count += grid.get(y + y_offset, x + x_offset);
					}
				}
			}
			// remove 1 count if it was a cell because it also counts with 0,0 offset
			if(grid.get(y,x)){
				count--;
			}

			// apply life rules
			if(count <= 1){
				tempGrid.set(y,x,false);
			}else if(count == 2){
				tempGrid.set(y,x,grid.get(y,x));
			}else if(count == 3){
				tempGrid.set(y,x,true);
			}
		}
	}
	
	// copy back
	grid = tempGrid;
}