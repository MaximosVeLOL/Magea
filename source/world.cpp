#include <world.h>
#include <object.h>

#include <core/renderer.hpp>

namespace World {

#pragma region World Stuff
	Object** gObjects = nullptr;
	u8 gObjectCount = 0;

	CollisionBase* gCollision = nullptr;
	u8 gCollisionCount = 0;

#pragma endregion

	//The threads used for updating the objects

	void Init() {
		gObjects = new Object * [OBJECT_MAX] {nullptr};
		gCollision = new CollisionBase[COLLISION_MAX]{0};
	}

	void AddObject(Object* pObject) {
		if (gObjectCount + 1 >= OBJECT_MAX) return;
		pObject->PreCache();
		gObjects[gObjectCount++] = pObject;
	}

	void AddCollision(CollisionBase pCollision) {
		if (gCollisionCount + 1 >= COLLISION_MAX) return;
		gCollision[gCollisionCount++] = pCollision;
	}

	bool doCollisionWithEverything(Object* p1, u8 p1Index) {
		rect r = p1->mTransform.AsRect();
		r.x += p1->mTransform.velocity.x;
		r.y += p1->mTransform.velocity.y;
		rect s = {0};
		for (u8 i = 0; i < gObjectCount;i++) {
			if (i == p1Index) continue;
			s = gObjects[i]->mTransform.AsRect();
			
			bool xAxis = r.x >= s.x && r.x <= s.x + s.width;
			bool yAxis = r.y >= s.y && r.y <= s.y + s.height;
			if (yAxis) {
				
			}

			//if (vector_distance(&p1->mTransform.position, &gObjects[i]->mTransform.position) >= p1->mTransform.height + p1->mTransform.width + 20) continue;
			
		}
		return true;
	}

	void Update() {
		//Log("Setting color");
		for (u8 i = 0; i < gObjectCount;i++) {
			//Log("Updating %d", i);
			gObjects[i]->Tick();
			//doCollisionWithEverything(gObjects[i], i);
			//gObjects[i]->mTransform.position += gObjects[i]->mTransform.velocity;
		}
	}

	void Render() {
		Render::SetColor({ 0, 144, 0});
		for (u8 i = 0; i < gObjectCount;i++) {
			if (gObjects[i]->mVisual.visible) {
				if (gObjects[i]->mVisual.useSprite) {
					Render::Texture(gObjects[i]->mVisual.texture, gObjects[i]->mTransform.AsRRect());
				}
				else Render::FillRect(gObjects[i]->mTransform.AsRRect());
			}
		}
		if (true) {

		}
	}

	void DestroyAllObjects() {
		for (u8 i = 0; i < gObjectCount;i++) {
			gObjects[i]->CleanUp();
			delete gObjects[i];
		}
		gObjectCount = 0;
	}

	void DestroyAllCollision() {
		gCollision = { 0 };
		gCollisionCount = 0;
	}

	void Reset() {
		DestroyAllObjects();
		DestroyAllCollision();
	}
	/*
	void Destroy() {
		delete[] gObjects;
	}*/
}