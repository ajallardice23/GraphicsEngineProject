#pragma once
#include "../BaseFiles/Maths.h"

//corners for the collision box (bnack and front)
struct boxC {
	Vec3 corner1;
	Vec3 corner2;
};

boxC createBox(Vec3 modelPos, float boxW, float boxH, float boxD) {
	boxC collisionBox;
	//half width height and depth to create box around modeel
	collisionBox.corner1 = Vec3(modelPos.x - boxW / 2.0f, modelPos.y - boxH / 2.0f, modelPos.z - boxD / 2.0f); 
	collisionBox.corner2 = Vec3(modelPos.x + boxW / 2.0f, modelPos.y + boxH / 2.0f,	modelPos.z + boxD / 2.0f);
	return collisionBox;
}

bool checkForCol (boxC Rooster, boxC Duck) {
	//check if boxes for rooster and duck overlap eachother, if so return true (I will check for this in main every framee)
	if (Rooster.corner1.x <= Duck.corner2.x && Rooster.corner2.x >= Duck.corner1.x) {
		if (Rooster.corner1.y <= Duck.corner2.y && Rooster.corner2.y >= Duck.corner1.y) {
			if (Rooster.corner1.z <= Duck.corner2.z && Rooster.corner2.z >= Duck.corner1.z) {
				return true;
			}
		}
	}
	return false;
}