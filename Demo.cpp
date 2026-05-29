#include "Demo.h"
#include "2d/ImGuiManager.h"
#include <ctime>
#include <stdio.h>
#include <map>

Demo::Demo() {}
Demo::~Demo() {}

void Demo::Initialize() {
	srand(static_cast<unsigned int>(time(nullptr)));
	InitiateDice(); // Initial setup
}

void Demo::InitiateDice() {
	allFaces.clear();
	float baseX = 280;
	float baseY;
	float s;
	float sz;
	float h;

	switch (currentDice) {
	case DiceType::D4: {
		baseY = 140;
		s = 140.0f;
		h = s * 0.9f;

		AddFace( // Central triangle (pointing up)
			baseX, baseY + 2*h, baseX + s, baseY + 2*h, baseX + s / 2, baseY + h, 4);

		AddFace( // Bottom-left attached
			baseX - s / 2, baseY + h, baseX + s / 2, baseY + h, baseX, baseY + h * 2, 4);

		AddFace( // Bottom-right attached
			baseX + s / 2, baseY + h, baseX + s * 1.5f, baseY + h, baseX + s, baseY + h * 2, 4);

		AddFace( // Top attached (pointing down)
			baseX, baseY + 2 * h, baseX + s, baseY + 2* h, baseX + s / 2, baseY + 3 * h, 4);
	} break;

	case DiceType::D6: {
		sz = 96.0f;
		baseX = 280;
		baseY = 280;

		AddSquare(baseX, baseY, sz, 6);          // Center
		AddSquare(baseX, baseY - sz, sz, 6);     // Top
		AddSquare(baseX, baseY + sz, sz, 6);     // Bottom
		AddSquare(baseX - sz, baseY, sz, 6);     // Left
		AddSquare(baseX + sz, baseY, sz, 6);     // Right
		AddSquare(baseX, baseY + sz * 2, sz, 6); // Bottom extension
	} break;

	case DiceType::D8: {
		s = 120.0f;
		h = s * 0.9f;
		baseY = 180;

		AddFace( // Central triangle (pointing up)
			baseX, baseY + 2 * h, baseX + s, baseY + 2 * h, baseX + s / 2, baseY + h, 8);

		AddFace( // left of center attached (pointing down) 
			baseX - s / 2, baseY + h, baseX + s / 2, baseY + h, baseX, baseY + h * 2, 8);

		AddFace( // right of center attached (pointing down)
			baseX + s / 2, baseY + h, baseX + s * 1.5f, baseY + h, baseX + s, baseY + h * 2, 8);

		AddFace( // below center (pointing down)
			baseX, baseY + 2 * h, baseX + s, baseY + 2 * h, baseX + s / 2, baseY + 3 * h, 8);

		AddFace( // center rightmost (pointing up)
			baseX + s, baseY + 2 * h, baseX +  2* s, baseY + 2 * h, baseX + s* 3/2, baseY + h, 8);

		AddFace( // right center (pointing up)
			baseX + s / 2, baseY + h, baseX + s * 1.5f, baseY + h, baseX + s, baseY, 8);

		AddFace( // Bottom-right attached (pointing up)
			baseX - s / 2, baseY + 3 * h, baseX, baseY + 2* h, baseX + s/2, baseY + h * 3, 8);

		AddFace( // Topmost right (pointing down)
			baseX + s, baseY, baseX + 2* s, baseY, baseX + s * 1.5f, baseY + h, 8);
	} break;
	case DiceType::D10:
	case DiceType::D20:
		baseY = 200;
		sz = (currentDice == DiceType::D10) ? 100.0f : 96.0f;
		h = sz * 0.8f;
		int count = (currentDice == DiceType::D10) ? 10 : 20;
		int cols = (currentDice == DiceType::D10) ? 2 : 5;
		for (int i = 0; i < count; i++) {
			float x = baseX + (i % cols) * (sz);
			float y = baseY + (i / cols) * (h);
			AddFace(x, y, x + sz, y, x + sz / 2, y + h, static_cast<int>(currentDice));
		}
		break;
	}
}

void Demo::AddFace(float x1, float y1, float x2, float y2, float x3, float y3, int sides) {
	Face f;
	f.x1 = x1;
	f.y1 = y1;
	f.x2 = x2;
	f.y2 = y2;
	f.x3 = x3;
	f.y3 = y3;
	f.color = faceColor[0];
	f.maxSides = sides;
	f.number = 1;
	f.isSquare = false;
	allFaces.push_back(f);
}

void Demo::AddSquare(float x, float y, float size, int sides) {
	Face f;
	f.x1 = x;
	f.y1 = y;
	f.x2 = x + size;
	f.y2 = y;
	f.x3 = x;
	f.y3 = y + size; // Using only 3 points for compatibility
	f.color = faceColor[0];
	f.maxSides = sides;
	f.number = 1;
	f.isSquare = true; // New flag
	f.squareX = x;
	f.squareY = y;
	f.squareSize = size;
	allFaces.push_back(f);
}

void Demo::Update() {
	Novice::GetMousePosition(&mouseX, &mouseY);

	for (auto& face : allFaces) {
		if (face.isSquare) {
			Novice::DrawBox((int)face.squareX, (int)face.squareY, (int)face.squareSize, (int)face.squareSize, 0.0f, face.color, kFillModeSolid);
			Novice::DrawBox((int)face.squareX, (int)face.squareY, (int)face.squareSize, (int)face.squareSize, 0.0f, WHITE, kFillModeWireFrame);
		} else {
			Novice::DrawTriangle((int)face.x1, (int)face.y1, (int)face.x2, (int)face.y2, (int)face.x3, (int)face.y3, face.color, kFillModeSolid);
			Novice::DrawTriangle((int)face.x1, (int)face.y1, (int)face.x2, (int)face.y2, (int)face.x3, (int)face.y3, WHITE, kFillModeWireFrame);
		}

		float cx = face.isSquare ? face.squareX + face.squareSize / 2 : (face.x1 + face.x2 + face.x3) / 3.0f;
		float cy = face.isSquare ? face.squareY + face.squareSize / 2 : (face.y1 + face.y2 + face.y3) / 3.0f;

		Novice::ScreenPrintf((int)cx - 8, (int)cy - 8, "%d", face.number);

		// Interaction
		if (isInside((float)mouseX, (float)mouseY, face.x1, face.y1, face.x2, face.y2, face.x3, face.y3)) {
			if (Novice::IsTriggerMouse(0))
				face.number = (face.number % face.maxSides) + 1;
			if (Novice::IsTriggerMouse(1)) {
				colorID = (colorID + 1) % 6;
				face.color = faceColor[colorID];
			}
		}
	}

	// === ImGui UI ===
	ImGui::Begin("Customize Dice");

	ImGui::Text("Select Dice:");

	DiceType previousDice = currentDice;

	if (ImGui::Button("d4", ImVec2(40, 30)))
		currentDice = DiceType::D4;
	ImGui::SameLine();
	if (ImGui::Button("d6", ImVec2(40, 30)))
		currentDice = DiceType::D6;
	ImGui::SameLine();
	if (ImGui::Button("d8", ImVec2(40, 30)))
		currentDice = DiceType::D8;
	ImGui::SameLine();
	if (ImGui::Button("d10", ImVec2(40, 30)))
		currentDice = DiceType::D10;
	ImGui::SameLine();
	if (ImGui::Button("d20", ImVec2(40, 30)))
		currentDice = DiceType::D20;

	// Auto-refresh when dice type changes
	if (previousDice != currentDice) {
		InitiateDice();
	}

	ImGui::Separator();
	ImGui::Text("Number of Dice");
	for (int i = 1; i <= 5; i++) {
		if (i > 1)
			ImGui::SameLine();
		char label[8];
		sprintf_s(label, "%d", i);
		if (ImGui::Button(label, ImVec2(40, 30))) {
			numberOfDice = i;
			hasRolled = false;
		}
	}

	ImGui::Separator();
	float diceSides = static_cast<float>(currentDice);
	ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "Current Dice: d%.0f", diceSides);
	ImGui::TextColored(ImVec4(1.0f, 0.8f, 0.0f, 1.0f), "Number of rolls: %d", numberOfDice);

	if (ImGui::Button("🎲 Roll Dice", ImVec2(200, 40))) {
		int sides = static_cast<int>(currentDice);
		totalRoll = 0;
		hasRolled = true;
		for (int i = 0; i < numberOfDice; i++) {
			lastRolls[i] = (rand() % sides) + 1;
			totalRoll += lastRolls[i];
		}
	}

	if (hasRolled) {
		ImGui::Separator();
		ImGui::Text("Results:");
		for (int i = 0; i < numberOfDice; i++) {
			ImGui::Text("Roll%d : %d", i + 1, lastRolls[i]);
		}
		if (numberOfDice > 1) {
			ImGui::TextColored(ImVec4(0.0f, 1.0f, 0.0f, 1.0f), "Total: %d", totalRoll);
		}
	}

	ImGui::End();
}

void Demo::Draw() {
	int totalFaces = (int)allFaces.size();
	if (totalFaces == 0)
		return;

	std::map<int, int> numberCount;
	std::map<unsigned int, int> colorCount;

	for (const auto& face : allFaces) {
		numberCount[face.number]++;
		colorCount[face.color]++;
	}

	Novice::ScreenPrintf(20, 20, "Current: d%d  |  Total Faces: %d", static_cast<int>(currentDice), totalFaces);

	Novice::ScreenPrintf(20, 45, "=== Number Probability ===");
	for (const auto& [num, count] : numberCount) {
		float percent = (count * 100.0f) / totalFaces;
		Novice::ScreenPrintf(20, 65 + num * 20, "roll %d : %d faces (%.1f%%)", num, count, percent);
	}

	Novice::ScreenPrintf(380, 45, "=== Color Distribution ===");
	int y = 65;
	for (const auto& [col, count] : colorCount) {
		float percent = (count * 100.0f) / totalFaces;
		Novice::ScreenPrintf(380, y, "Color: %d faces (%.1f%%)", count, percent);
		y += 20;
	}
}

bool Demo::isInside(float px, float py, float x1, float y1, float x2, float y2, float x3, float y3) {
	auto cross = [](float ax, float ay, float bx, float by, float cx, float cy) { return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax); };
	bool b1 = cross(px, py, x1, y1, x2, y2) > 0;
	bool b2 = cross(px, py, x2, y2, x3, y3) > 0;
	bool b3 = cross(px, py, x3, y3, x1, y1) > 0;
	return (b1 == b2) && (b2 == b3);
}

