/*
Raylib example file.
This is an example main file for a simple raylib project.
Use this as a starting point or replace it with your code.

by Jeffery Myers is marked with CC0 1.0. To view a copy of this license, visit https://creativecommons.org/publicdomain/zero/1.0/

*/

#include "raylib.h"
#include "resource_dir.h"	// utility header for 
#include <vector>
#include <ctime>
const int screenWidth = 800;
const int screenHeight = 800;

const int gridwidth = 80;
const int gridheight = 80;

const float cellWidth = screenWidth/(float)gridwidth;
const float cellHeight = screenHeight/(float)gridheight;
using Cells = std::vector<bool>;

bool ReadCell(int x, int y, const Cells& cells) {
	if (x < 0) x = gridwidth - 1;
	else if (x > gridwidth - 1) x = 0;
	if(y < 0) y = gridheight - 1;
	else if (y > gridheight - 1) y = 0;
	return cells[x + (y * gridwidth)];
}

void WriteCell(int x, int y, Cells& cells, bool value) {
	cells[x + y * gridwidth] = value;
}

void RandomizeCells(Cells& cells) {
	for (int i = 0; i < cells.size(); i++) {
		cells[i] = (GetRandomValue(0, 1) == 1);
	}
}

int CountNeighbors(int x, int y, const Cells& cells) {
	int count = 0;
	for (int offsetY = -1; offsetY <= 1; offsetY++) {
		for (int offsetX = -1; offsetX <= 1; offsetX++) {
			if (offsetX == 0 && offsetY == 0) continue;
			if (ReadCell(x + offsetX, y + offsetY, cells)) {
				count++;
			}
		}
	}
	return count;
}

int main ()
{

	SetRandomSeed((unsigned int)time(NULL));

	// Tell the window to use vsync and work on high DPI displays
	SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_HIGHDPI);

	// Create the window and OpenGL context
	InitWindow(screenWidth,screenHeight, "Game of Life");

	// Utility function from resource_dir.h to find the resources folder and set it as the current working directory so we can load from it
	SearchAndSetResourceDir("resources");

	Cells currentGeneration(gridwidth * gridheight);
	Cells nextGeneration(gridwidth * gridheight);

	RandomizeCells(currentGeneration);

	// Load a texture from the resources directory
	//Texture wabbit = LoadTexture("wabbit_alpha.png");
	
	// game loop
	while (!WindowShouldClose())		// run the loop until the user presses ESCAPE or presses the Close button on the window
	{
		std::fill(nextGeneration.begin(), nextGeneration.end(), false);

		if(GetKeyPressed() == KEY_SPACE) {
			RandomizeCells(currentGeneration);
		}

		for (int y = 1; y < gridheight - 1; y++) {
			for (int x = 1; x < gridwidth - 1; x++) {
				int count = CountNeighbors(x, y, currentGeneration);
				bool isAlive = ReadCell(x, y, currentGeneration);

				// Conway's Game of Life rules:
				// 1. Live cell with 2-3 neighbors survives
				// 2. Dead cell with exactly 3 neighbors becomes alive
				// 3. All other cells die or stay dead
				if(isAlive) {
					if(count == 2 || count == 3) {
						WriteCell(x, y, nextGeneration, true);
					}
				} else {
					if(count == 3) {
						WriteCell(x, y, nextGeneration, true);
					}
				}
			}
		}


		// drawing
		BeginDrawing();

		// Setup the back buffer for drawing (clear color and depth buffers)
		ClearBackground(BLACK);


		// draw next generation cells
		// go through cells and if the cell is alive use draw rectangle
		// need to set x and y of rectangle using cell size (see below)
		// DRAW CELLS HERE


		for (int y = 0; y < gridheight; y++) {
			for (int x = 0; x < gridwidth; x++) {
				if (ReadCell(x, y, currentGeneration)) {
					DrawRectangle((int)(x * cellWidth), (int)(y * cellHeight), cellWidth, cellHeight, WHITE);
				}
			}
		}

		// draw some text using the default font
		DrawText("Space:Randomize", 40,20,20,WHITE);
		DrawFPS(40, 40);

		
		// end the frame and get ready for the next one  (display frame, poll input, etc...)
		EndDrawing();

		currentGeneration = nextGeneration;
	}

	// cleanup


	// destroy the window and cleanup the OpenGL context
	CloseWindow();
	return 0;
}
