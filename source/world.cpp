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
			gObjects[i]->mTransform.velocity.y += 1;
			u8 j = 0;

			gObjects[i]->mTransform.position.x += gObjects[i]->mTransform.velocity.x;
			gObjects[i]->mTransform.position.y += gObjects[i]->mTransform.velocity.y;

			rect s = gObjects[i]->mTransform.AsRect();
			short sVelX = s.x;
			short sVelY = s.y;
			//short sVelX = s.x + gObjects[i]->mTransform.velocity.x;
			//short sVelY = s.y += gObjects[i]->mTransform.velocity.y;
			bool xAxis, yAxis;
			for (; j < gObjectCount;j++) {
				if (j == i) continue;
				
				rect r = gObjects[j]->mTransform.AsRect();
				xAxis = r.x > s.x && r.x <= s.x + s.width;
				yAxis = r.y > s.y && r.y <= s.y + s.height;
				if (yAxis) {
					//If we are moving horizontally into a wall
					while (r.x > sVelX && r.x < sVelX + s.width) {
						gObjects[i]->mTransform.position.x -= SIGN(gObjects[i]->mTransform.velocity.x);
					}
					gObjects[i]->mTransform.velocity.x = 0;
				}
				if (xAxis) {
					while (r.y > sVelY && r.y < sVelY + s.height) {
						gObjects[i]->mTransform.position.y -= SIGN(gObjects[i]->mTransform.velocity.y);
					}
					gObjects[i]->mTransform.velocity.y = 0;
				}

			}

			for (u8 j = 0; j < gCollisionCount;j++) {

				
				CollisionBase& r = gCollision[i];
				xAxis = r.position.x > s.x && r.position.x <= s.x + s.width;
				yAxis = r.position.y > s.y && r.position.y <= s.y + s.height;
				if (yAxis) {
					//If we are moving horizontally into a wall
					while (r.position.x > sVelX && r.position.x < sVelX + s.width) {
						gObjects[i]->mTransform.position.x -= SIGN(gObjects[i]->mTransform.velocity.x);
					}
					gObjects[i]->mTransform.velocity.x = 0;
				}
				if (xAxis) {
					while (r.position.y > sVelY && r.position.y < sVelY + s.height) {
						gObjects[i]->mTransform.position.y -= SIGN(gObjects[i]->mTransform.velocity.y);
					}
					gObjects[i]->mTransform.velocity.y = 0;
				}
				xAxis = s.x > r.position.x && s.x < r.position.x + r.width;
				yAxis = s.y > r.position.y && s.y < r.position.y + r.height;
				if (yAxis) {
					while (sVelX > r.position.x && sVelX < r.position.x + r.width) {
						gObjects[i]->mTransform.position.x -= SIGN(gObjects[i]->mTransform.velocity.x);
					}
					gObjects[i]->mTransform.velocity.x = 0;
				}
				if (xAxis) {
					while (sVelY > r.position.y && sVelY < r.position.y + r.height) {
						gObjects[i]->mTransform.position.y -= SIGN(gObjects[i]->mTransform.velocity.y);
					}
					gObjects[i]->mTransform.velocity.y = 0;
				}

			}
			//doCollisionWithEverything(gObjects[i], i);
			//gObjects[i]->mTransform.position += gObjects[i]->mTransform.velocity;
		}
	}

	void Render() {
		if (!gActive) return;
		for (u8 i = 0; i < gObjectCount;i++) {
			if (gObjects[i]->mVisual.visible) {
				if (gObjects[i]->mVisual.texture) {
					if (gObjects[i]->mVisual.useSprite)
						throw("Unimplemented!");
					else Render::Texture(gObjects[i]->mVisual.texture, gObjects[i]->mTransform.AsRRect());
				}
				else Render::FillRect(gObjects[i]->mTransform.AsRRect(), {0, 144, 0, 255});
			}
			Render::FillRect(gObjects[i]->mTransform.AsRRect(), { 255, 0, 0, 144 });
		}
		//Render collisions (debug)
		if (true) {
			Render::SetColor({ 255, 0, 0 });
			for (u8 i = 0; i < gCollisionCount;i++) {
				CollisionBase& c = gCollision[i];
				Render::FillRect({ c.position.x, c.position.y, c.width, c.height });
			}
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
		//gCollision = { 0 };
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
		u8 i = 0;
		for (; i < readObjectCount;i++) {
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
		gCollisionCount = pInput.Read<u8>();
		for (i = 0; i < gCollisionCount;i++) {
			gCollision[i].position.x = pInput.Read<s16>();
			gCollision[i].position.y = pInput.Read<s16>();
			gCollision[i].width = pInput.Read<s16>();
			gCollision[i].height = pInput.Read<s16>();
			//Skip the shape byte!
			gCollision[i].shape = (CollisionShape)pInput.Read<u8>();
			//mModeCollision.rects[i].shape = (CollisionShape)pInput.Read<u8>();
		}

		pInput.Close();
	}

	/*
	void Destroy() {
		delete[] gObjects;
	}*/
}