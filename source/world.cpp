#include <magea/world.hpp>
#include <magea/object.hpp>

#include <core/renderer.hpp>
#include <core/file.hpp>
#include <magea/game.hpp>

namespace World {

#pragma region World Stuff
	Object** gObjects = nullptr;
	u8 gObjectCount = 0;

	CollisionBase* gCollision = nullptr;
	u8 gCollisionCount = 0;

	bool gActive = true;

#pragma endregion




	//The threads used for updating the objects

	void Init() {
		gObjects = new Object * [OBJECT_MAX] {nullptr};
		gCollision = new CollisionBase[COLLISION_MAX]{0};
	}

	void AddObject(Object* pObject) {
		if (gObjectCount + 1 >= OBJECT_MAX) return;
		pObject->mVisual.visible = true; //HACK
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
		if (!gActive) return;
		//Log("Setting color");
		for (u8 i = 0; i < gObjectCount;i++) {
			//Log("Updating %d", i);
			gObjects[i]->Tick();
			gObjects[i]->mTransform.position.x += gObjects[i]->mTransform.velocity.x;
			gObjects[i]->mTransform.position.y += gObjects[i]->mTransform.velocity.y;
			//doCollisionWithEverything(gObjects[i], i);
			//gObjects[i]->mTransform.position += gObjects[i]->mTransform.velocity;
		}
	}

	void Render() {
		if (!gActive) return;
		Render::SetColor({ 0, 144, 0});
		for (u8 i = 0; i < gObjectCount;i++) {
			if (gObjects[i]->mVisual.visible) {
				if (gObjects[i]->mVisual.texture) {
					if (gObjects[i]->mVisual.useSprite)
						throw("Unimplemented!");
					else Render::Texture(gObjects[i]->mVisual.texture, gObjects[i]->mTransform.AsRRect());
				}
				else Render::FillRect(gObjects[i]->mTransform.AsRRect());
			}
		}
		if (true) {

		}
	}

	void ToggleActive() {
		gActive = !gActive;
	}

	void ResetObjects() {
		for (u8 i = 0; i < gObjectCount;i++) {
			gObjects[i]->CleanUp();
			delete gObjects[i];
		}
		gObjectCount = 0;
	}

	void ResetCollision() {
		gCollision = { 0 };
		gCollisionCount = 0;
	}

	void Reset() {
		ResetObjects();
		ResetCollision();
	}
	void LoadFromFile(const char* pDirectory, bool pReset) {
		if (pReset)
			Reset();
		File pInput(pDirectory, "r");
		if (!pInput.IsOpen())
			return;
		char* header = (char*)pInput.Read(4);
		if (header[0] != 'w' || header[1] != 'o' || header[2] != 'r' || header[3] != 'd') {
			Log("Unexpected header!");
			pInput.Close();
			return;
		}
		delete[] header;
		u8 readObjectCount = pInput.Read<u8>();
		RRect* temp = nullptr;


		u8 strLen = 0;
		for (u8 i = 0; i < readObjectCount;i++) {
			temp = reinterpret_cast<RRect*>(pInput.Read(8));

			strLen = pInput.Read<u8>();

			//The null terminated string
			char* readName = new char[strLen + 1];
			//The read file
			char* readString = (char*)pInput.Read(strLen);
			SDL_strlcpy(readName, readString, strLen + 1);
			
			//SDL_strlcat(readName, "Ext", strLen + 4);
			//It automatically puts Ext at the end of the name...
			Object* inst = Game::CreateInstanceByName(readName);
			if (!inst) {
				throw("Failed to create object!");
			}
			inst->mTransform.position = { static_cast<short>(temp->x), static_cast<short>(temp->y) };
			inst->mTransform.width = static_cast<u8>(temp->width);
			inst->mTransform.height = static_cast<u8>(temp->height);
			AddObject(inst);
			delete temp;
		}
		pInput.Close();
	}

	/*
	void Destroy() {
		delete[] gObjects;
	}*/
}