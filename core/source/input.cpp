#include <core/input.hpp>

#include <core/common.hpp>

#include <core/file.hpp>

#include <SDL3/SDL_keyboard.h>

#include <vector>

namespace Input {

	InputState* gStates = nullptr;

	

	MouseState gMouseState = {0};

	InputBinding* gBindings = nullptr;
	u8 gBindingCount = 0;

	Axis* gAxis = nullptr;
	u8 gAxisCount = 0;

	void Init() {
		size_t fileSize = 0;
		u8* file = (u8*)SDL_LoadFile(FileSystem::GetStringAsAsset("_dev/inputs.txt"), &fileSize);
		if (!file) {
			//delete file;
			Log("Failed to load inputs.txt! Reverting...");
			return;
		}

		//char* file = (char*)pInputs.Read(pInputs.mInfo.size);
		//if (!file) return;

		//Temp string for reading
		char temp[32] = "!";
		u8 tempIndex = 0;


		std::vector<InputBinding> tempBindings;
		std::vector<Axis> tempAxis;
		u8 mode = 0;
		/* Modes
		0 - Read file and check for special strings
		1 - Read to binding (name)
		2 - Read to binding (keyboard)
		3 - Read to binding (gamepad)
		4 - Read to axis (name)
		5 - Read to axis (binding1)
		6 - Read to axis (binding2)
			7 Total modes */ 

		u32 i = 0;

		bool doContinue = false;
		bool skipWhitespace = true;
		while (i < fileSize) {
			//Skip whitespace
			if (skipWhitespace && (file[i] == '\n' || file[i] == 0x0A || file[i] == 0x0D)) {
				i++;
				continue;
			}
			switch (mode) {
			case 0:
				//We have defined a type region
				if (file[i] == ':') {
					temp[tempIndex] = '\0';
					if (SDL_strcmp(temp, "KEYS") == 0) {
						mode = 1;
					}
					else if (SDL_strcmp(temp, "AXIS") == 0) {
						mode = 4;
					}
					tempIndex = 0;
					doContinue = true;
					skipWhitespace = false;
				}
			break;

			case 1: { //Read name
				if (file[i] == '\n' || file[i] == 0x0A || file[i] == 0x0D) {
					temp[tempIndex] = '\0';
					if (SDL_strcmp(temp, "END") == 0) {
						mode = 0;
						tempIndex = 0;
						doContinue = true;
						break;
					}
				}
				else if (file[i] != ' ') break;
				temp[tempIndex] = '\0';
				tempBindings.push_back(InputBinding());
				SDL_strlcpy(tempBindings.front().name, temp, 17);
				tempIndex = 0;
				doContinue = true;
				//skipWhitespace = false;
				mode = 2;
			}	break;

			case 2: //Read keyboard
				if (file[i] == '\n' || file[i] == 0x0A || file[i] == 0x0D) {
					skipWhitespace = true;
				}
				else if (file[i] != ' ') break;
				temp[tempIndex] = '\0';
				tempBindings.front().keyboard = SDL_GetScancodeFromName(temp);
				if (tempBindings.front().keyboard == SDL_SCANCODE_UNKNOWN) {
					Log("(Input::Init) Keyboard at (%d) is undefined! (%s)", i, temp);
				}
				mode = (skipWhitespace ? 1 : 3);
				doContinue = true;
				tempIndex = 0;
				break;
			case 3: //Read gamepad
				if (file[i] != '\n' && file[i] != 0x0A && file[i] != 0x0D) break;
				temp[tempIndex] = '\0';
				tempBindings.front().button = SDL_GetGamepadButtonFromString(temp);
				if (tempBindings.front().button == SDL_GAMEPAD_BUTTON_INVALID && temp[0] != '!') {
					Log("(Input::Init) gamepad at (%d) is undefined! (%s)", i, temp);
				}
				tempIndex = 0;
				doContinue = true;
				mode = 1;
				skipWhitespace = true;
				break;
			case 4:
				throw("Unimplemented!");
				break;
			}
			if (doContinue) {
				tempIndex = 0;
				i++;
				doContinue = false;
				continue;
			}

			temp[tempIndex++] = file[i];
			i++;
		}

		delete[] file;
		u32 bindingSize = static_cast<u32>(tempBindings.size());
		u32 axisSize = static_cast<u32>(tempAxis.size());
		gStates = new InputState[bindingSize];
		gBindings = new InputBinding[bindingSize];


		for (u32 i = 0; i < bindingSize;i++) {
			InputBinding& b = tempBindings.at(i);
			for (u8 j = 0; j < 18;j++) {
				if (b.name[j] == '\0') break;
				gBindings[i].name[j] = b.name[j];
			}
			gBindings[i].keyboard = b.keyboard;
			gBindings[i].button = b.button;
		}
		gBindingCount = static_cast<u8>(tempBindings.size());
		if (tempAxis.size() != 0) {
			gAxis = new Axis[tempAxis.size()];
			for (u8 i = 0; i < tempAxis.size();i++) {
				Axis& a = tempAxis.at(i);
				for (u8 j = 0; j < 18;j++) {
					if (a.name[j] == '\0') break;
					gAxis[i].name[j] = a.name[j];
				}
				gAxis[i].binding1 = a.binding1;
				gAxis[i].binding2 = a.binding2;
			}
			gAxisCount = static_cast<u8>(tempAxis.size());
		}
	}
	
	void UpdateAllInput() {
		const bool* keyboard = SDL_GetKeyboardState(NULL);
		for (u8 i = 0; i < gBindingCount;i++) {
			gStates[i].previous = gStates[i].current;
			gStates[i].current = keyboard[gBindings[i].keyboard];
			//if (keyboard[i]) {
			//	SDL_Log("%s is true!", SDL_GetScancodeName((SDL_Scancode)i));
			//}
		}
	}

	//static_assert(typeid(inputname_t) == typeid(const char*), "Test");

	

	InputState* findStateForBinding(inputname_t pName) {
		for (u8 i = 0; i < gBindingCount;i++) {
			if (SDL_strcmp(gBindings[i].name, pName) == 0)
				return &gStates[i];
		}
		return nullptr;
	}

	char GetAxisState(inputname_t pName) {
		for (u8 i = 0; i < gAxisCount;i++) {
			if (SDL_strcmp(gAxis[i].name, pName) == 0) {
				return gAxis[i].state;
			}
		}
		return 0;
	}

	bool GetBindingIsUp(inputname_t pCode) {
		InputState* b = findStateForBinding(pCode);
		if (!b) {
			Log("Input binding is undefined! (%s)", pCode);
			return false;
		}
		return b->current & 0;
	}
	bool GetBindingWentDown(inputname_t pCode) {
		InputState* b = findStateForBinding(pCode);
		if (!b) {
			Log("Input binding is undefined! (%s)", pCode);
			return false;
		}
		return b->current && !b->previous;
	}
	bool GetBindingIsDown(inputname_t pCode) {
		InputState* b = findStateForBinding(pCode);
		if (!b) {
			Log("Input binding is undefined! (%s)", pCode);
			return false;
		}
		return b->current & 1;
	}
	bool GetBindingWentUp(inputname_t pCode) {
		InputState* b = findStateForBinding(pCode);
		if (!b) {
			Log("Input binding is undefined! (%s)", pCode);
			return false;
		}
		return !b->current && b->previous;
	}
}