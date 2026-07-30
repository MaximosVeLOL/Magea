#include <developer.hpp>

#include <core/file.hpp>

#include <SDL3/SDL_loadso.h>

#include <core/common.hpp>

//Built ins
#include <core/renderer.hpp>
#include <core/input.hpp>
#include <world.h>


#include <mgui/handler.hpp>
#include <mgui/elements/all.hpp>
using namespace MGUI;

namespace Developer {
	//Array of tools, only available here!
	Tool** dLoadedTools = nullptr;
	u8 dLoadedToolCount = 0;

	//Are the tools defined in the engine?
	constexpr bool dUseBuiltIn = true;


#pragma region Built Ins
	struct Definition {
		char name[16] = "!";
		u8 width = 0, height = 0;
	};

	struct EditorObject {
		RRect position = { 0 };
		u8 id = 0; //The name's index in the definitions
	};
	
	class tEditor : public Tool {
	public:
		Screen* mScreenMain = nullptr;

		//MGUI::Screen* mScreenMain = nullptr;
		u8 mMode = 0;
		//0 - object placement
		//1 - collision placement

		//Object definitions
		Definition* mDefs = nullptr;

		struct {
			EditorObject createdObjects[World::OBJECT_MAX];
			u8 objectCount = 0;
			u8 curDef = 0;
		} mModeObject;

		void OnLoad() override {
			//mScreenMain = new MGUI::Screen();
			Log("(Tool) Loading editor.dll...");
			//mScreenMain->AddWidget(new MGUI::wLabel({20, 20}, "Editor Tool v0.1"));
			File defines;
			defines.Open("_dev/objects.txt");
			if (!defines.IsOpen()) {
				defines.Close();
				Log("Failed to load defines.txt! Reverting...");
				return;
			}

			//Are we reading the size data
			bool readSize = false;

			char temp[16] = "!";
			u8 tempIndex = 0;

			//Get definition amount
			temp[0] = defines.Read<char>();
			temp[1] = '\0';
			defines.Read<char>(); //Skip the \n
			defines.Read<char>(); //Skip the \n
			u8 defCount = SDL_atoi(temp);
			mDefs = new Definition[defCount];

			u8 defIndex = 0;
			for (u64 i = 0; i < defines.mInfo.size;i++) {
				char read = defines.Read<char>();
				if (readSize) {
					if (read == ' ' || read == 0x20) {
						temp[tempIndex] = '\0';
						mDefs[defIndex].width = SDL_atoi(temp);
						tempIndex = 0;
						continue;
					}
					else if (read == 0x0A || read == 0x0D) {
						temp[tempIndex] = '\0';
						mDefs[defIndex].height = SDL_atoi(temp);
						if (++defIndex >= defCount) {
							break;
						}
						readSize = false;
						tempIndex = 0;
						defines.Read<char>();
						continue;
					}

				}
				else {
					if (read == ' ' || read == 0x20) {
						temp[tempIndex] = '\0';
						SDL_strlcpy(mDefs[defIndex].name, temp, 16);
						readSize = true;
						tempIndex = 0;
						continue;
					}
				}
				temp[tempIndex++] = read;
			}

			defines.Close();
			
			mScreenMain = new Screen();
			mScreenMain->AddWidget(new wWindow({ 0, 0, 300, 540 }, Style::C_W_BACKGROUND, true));

			mScreenMain->AddWidget(new wLabel({ 20, 20, 0, 0 }, "Editor Mode"));
			const char* modeStrings[] = {
				"Object Placement",
				"Collision Placement"
			};
			mScreenMain->AddWidget(new wEnum({ 20, 40, 100, 20 }, modeStrings, 2, 20));
		}

		void Update() override {

			mScreenMain->UpdateAndRender();
			static u8 prevMouseState = 0;
			Definition& d = mDefs[mModeObject.curDef];
			Render::Text({ 20, 120 }, "Mode: %d", mMode);
			Render::Text({ 20, 140 }, "Current Object: %s", d.name);

			if (mScreenMain->mMouseOverWidget) return;
			switch (mMode) {
			case 0:
				RRect curObject = RRect{ static_cast<u16>(Input::gMouseState.x), static_cast<u16>(Input::gMouseState.y), d.width, d.height };
				Render::FillRect(curObject, Render::Color{ 0, 255, 0 });
				if (Input::gMouseState.state == SDL_BUTTON_LEFT && prevMouseState == 0) {
					if (mModeObject.objectCount + 1 >= World::OBJECT_MAX) {
						Log("Object limit reached!");
						return;
					}
					mModeObject.createdObjects[mModeObject.objectCount++] = { curObject, mModeObject.curDef};
				}
				if (Input::GetBindingWentDown("dev_editor_export")) {
					File pOutput("_dev/worldspacetest.ws", "w");
					if (!pOutput.IsOpen())
						return;
					char header[] = { 'w', 'o', 'r', 'd' };
					pOutput.Write(header, 4);
					pOutput.Write(&mModeObject.objectCount, 1);
					for (u8 i = 0; i < mModeObject.objectCount;i++) {
						//Should be 8 bytes
						pOutput.Write(&mModeObject.createdObjects[i].position, 2);
						pOutput.Write(mDefs[mModeObject.createdObjects[i].id].name, SDL_strlen(mDefs[mModeObject.createdObjects[i].id].name));
						pOutput.Write<u8>(0xFF);
					}


					pOutput.Close();
				}
				for (u8 i = 0; i < mModeObject.objectCount;i++) {
					Render::FillRect(mModeObject.createdObjects[i].position, { 0, 144, 0 });
				}
				break;
			}
			prevMouseState = Input::gMouseState.state;
		}
	};

#pragma endregion

	void LoadTool(const char* pDirectory, bool pIsAsset) {
		if (!dLoadedTools) {
			dLoadedTools = new Tool * [8];
		}
		if constexpr(dUseBuiltIn) {
			if (SDL_strcmp(pDirectory, "editor") == 0) {

				if (dLoadedToolCount + 1 >= 8) {
					return;
				}
				dLoadedTools[dLoadedToolCount++] = new tEditor();
				dLoadedTools[dLoadedToolCount - 1]->OnLoad();
			}
			return;
		}
		const char* realDir = (pIsAsset ? FileSystem::GetStringAsAsset(pDirectory) : pDirectory);

		SDL_SharedObject* dll = nullptr;

		//Delete the char* array!
		if (pIsAsset) {
			delete[] realDir;
		}
	}

	void Update() {
		for (u8 i = 0; i < dLoadedToolCount;i++) {
			dLoadedTools[i]->Update();
		}
	}
}