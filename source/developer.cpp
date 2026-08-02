#include <magea/developer.hpp>

#include <core/file.hpp>

#include <SDL3/SDL_loadso.h>

#include <core/common.hpp>

//Built ins
#include <core/renderer.hpp>
#include <core/input.hpp>
#include <magea/world.hpp>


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
	
	void mguiMainButtonResetClicked();

	void mguiMainEnumModeOnSelect(u8, u8);

	void mguiMainButtonTestClicked();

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

			void reset() {
				for (u8 i = 0; i < objectCount;i++) {
					createdObjects[i] = {{0}, 0};
				}
				objectCount = 0;
			}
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
			mScreenMain->AddWidget(new wEnum({ 20, 40, 100, 20 }, modeStrings, 2, 20, mguiMainEnumModeOnSelect));

			mScreenMain->AddWidget(new wButton(RRect{20, 200, 100, 20}, mguiMainButtonResetClicked, "Reset Objects"));
			mScreenMain->AddWidget(new wButton(RRect{ 20, 240, 100, 20 }, mguiMainButtonTestClicked, "Test in-game"));
		}

		void Update() override {

			mScreenMain->UpdateAndRender();
			static u8 prevMouseState = 0;
			Definition& d = mDefs[mModeObject.curDef];
			Render::Text({ 20, 120 }, "Mode: %d", (int)mMode);
			Render::Text({ 20, 140 }, "Current Object: %s", d.name);

			if (!mScreenMain->mMouseOverWidget) {
				switch (mMode) {
				case 0:
					RRect curObject = RRect{ static_cast<s16>(Input::gMouseState.x), static_cast<s16>(Input::gMouseState.y), d.width, d.height };
					Render::FillRect(curObject, Render::Color{ 0, 255, 0 });
					if (Input::gMouseState.state == SDL_BUTTON_LEFT && prevMouseState == 0) {
						if (mModeObject.objectCount + 1 >= World::OBJECT_MAX) {
							Log("Object limit reached!");
							return;
						}
						mModeObject.createdObjects[mModeObject.objectCount++] = { curObject, mModeObject.curDef };
					}
					if (Input::GetBindingWentDown("dev_editor_export")) {
						uExportWS();
					}
					else if (Input::GetBindingWentDown("dev_editor_import")) {
						File pInput("_dev/worldspacetest.ws", "r");
						if (!pInput.IsOpen())
							return;
						char* header = (char*)pInput.Read(4);
						if (header[0] != 'w' || header[1] != 'o' || header[2] != 'r' || header[3] != 'd') {
							Log("Unexpected header!");
							pInput.Close();
							return;
						}
						delete[] header;
						mModeObject.objectCount = pInput.Read<u8>();
						RRect* temp = nullptr;
						char readName[32] = "!";
						u8 readIndex = 0;
						char read = 0;

						u8 d;
						u8 defAmount = (sizeof(mDefs) / 8);
						
						u8 strLen = 0;
						for (u8 i = 0; i < mModeObject.objectCount;i++) {
							temp = reinterpret_cast<RRect*>(pInput.Read(8));
							mModeObject.createdObjects[i].position = *temp;
							delete temp;
							strLen = pInput.Read<u8>();

							//The null terminated string
							char* readName = new char[strLen + 1];
							//The read file
							char* readString = (char*)pInput.Read(strLen);
							SDL_strlcpy(readName, readString, strLen + 1);

							for (d = 0; d < defAmount;d++) {
								if (SDL_strcmp(mDefs[d].name, readName) == 0) {
									mModeObject.createdObjects[i].id = d;
									break;
								}
							}
							delete[] readName;
							delete[] readString;
							if (d == defAmount) {
								throw("Failed to find object definition!");
							}
						}
						pInput.Close();
					}

					break;
				}
				Render::Text({ (s16)Input::gMouseState.x, static_cast<s16>(Input::gMouseState.y - 8) }, "(%hu, %hu)", Input::gMouseState.x, Input::gMouseState.y);

			}

			for (u8 i = 0; i < mModeObject.objectCount;i++) {
				Render::FillRect(mModeObject.createdObjects[i].position, { 0, 144, 0 });
			}

			prevMouseState = Input::gMouseState.state;
		}

		void uExportWS() {
			File pOutput("_dev/worldspacetest.ws", "w");
			if (!pOutput.IsOpen())
				return;
			char header[] = { 'w', 'o', 'r', 'd' };
			pOutput.Write(header, 4);
			pOutput.Write(&mModeObject.objectCount, 1);
			u8 strLen = 0;
			for (u8 i = 0; i < mModeObject.objectCount;i++) {
				//Should be 8 bytes
				pOutput.Write(&mModeObject.createdObjects[i].position, 8);
				strLen = (u8)SDL_strlen(mDefs[mModeObject.createdObjects[i].id].name);
				pOutput.Write<u8>(strLen);
				pOutput.Write(mDefs[mModeObject.createdObjects[i].id].name, strLen);
				//pOutput.Write<u8>(0xFF);
			}


			pOutput.Close();
		}
	};

	void mguiMainButtonResetClicked() {
		reinterpret_cast<tEditor*>(dLoadedTools[0])->mModeObject.reset();
	}

	void mguiMainEnumModeOnSelect(u8 pPrev, u8 pNext) {
		reinterpret_cast<tEditor*>(dLoadedTools[0])->mMode = pNext;
	}

	void mguiMainButtonTestClicked() {
		reinterpret_cast<tEditor*>(dLoadedTools[0])->uExportWS();
		ToggleTools();
		World::LoadFromFile("_dev/worldspacetest.ws", true);
	}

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

	bool dUpdate = true;

	void ToggleTools() {
		dUpdate = !dUpdate;
	}

	

	void Update() {
		if (!dUpdate) return;
		for (u8 i = 0; i < dLoadedToolCount;i++) {
			dLoadedTools[i]->Update();
		}
	}
}