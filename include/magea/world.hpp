#ifndef __WORLD_H__
#define __WORLD_H__

class Object;

#include <core/common.hpp>
#include <core/vector.hpp>

namespace World {

	constexpr u8 OBJECT_MAX = 20;
	constexpr u8 COLLISION_MAX = 20;

	constexpr u8 GRID_SIZE = 32;

	enum CollisionShape : u8 {
		CS_BOX = 0,
		CS_TRIANGLE = 1,
		CS_CIRCLE = 2, //Not going to be implemented!
	};

	struct CollisionBase {
		vector position = { 0 };
		u8 width = 0, height = 0; //This is in grid terms, so 1 = 32, and 2 = 64
		CollisionShape shape = CS_BOX;
	};

	extern Object** gObjects;

	extern CollisionBase* gCollision;

	void Init();

	void Update();

	void Render();

	void ToggleActive();

	void AddObject(Object* pObject);

	void AddCollision(CollisionShape pShape);

	void ResetObjects();
	void ResetCollision();

	void Reset();

	void LoadFromFile(const char* pDirectory, bool pReset = true);
}

#endif