#pragma once

// GRID
#define GRID_ROWS 10
#define GRID_COLS 25

class GlobalSettings
{
private:
	static int screenWidth;
	static int screenHeight;

	static int fullScreenWidth;
	static int fullScreenHeight;

public:
	static bool fullScreen;

	static int GetScreenWidth();
	static int GetScreenHeight();

	static void SetResolution(int w, int h);
	static void InitFullScreenResolution();
};