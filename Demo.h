#pragma once
#include <Novice.h>
#include <cstdint>
#include <vector>

enum class DiceType { D4 = 4, D6 = 6, D8 = 8, D10 = 10, D20 = 20 };

struct Face {
	float x1, y1, x2, y2, x3, y3;
	unsigned int color;
	int number = 1;
	int maxSides;
	int faceID;
	float squareX = 0, squareY = 0, squareSize = 0;
	bool isSquare = false;
};

class Demo {
public:
	Demo();
	~Demo();

	void Initialize();
	void Update();
	void Draw();

private:
	void AddFace(float x1, float y1, float x2, float y2, float x3, float y3, int sides);
	void AddSquare(float x, float y, float size, int sides);

	void InitiateDice();

	bool isInside(float px, float py, float x1, float y1, float x2, float y2, float x3, float y3);
	
	std::vector<Face> allFaces;

	int mouseX = 0, mouseY = 0;
	int colorID = 0;

	DiceType currentDice = DiceType::D4;
	int numberOfDice = 1;
	bool hasRolled = false;
	int lastRolls[5] = {0};
	int totalRoll = 0;

	unsigned int faceColor[6] = {
	    0x000000FF, // Black
	    0xFF0000FF, // Red
	    0x00AA00FF, // Green
	    0x0000FFFF, // Blue
	    0xAAAA00FF, // Yellow
	    0xFF00FFFF  // Magenta
	};
};