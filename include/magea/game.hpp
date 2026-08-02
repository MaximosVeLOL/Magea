#ifndef __GAME_H__
#define __GAME_H__

//Connects the game stuff to the engine stuff, easy!




#include <core/common.hpp>

#include <core/audio.hpp>
class Object;
#include <core/file.hpp>

#include <SDL3/SDL.h> //For SDL_Scancode;
#include <SDL3/SDL_loadso.h>

#include <core/input.hpp>

namespace Game {
	constexpr bool dUseDLL = false;

	//const char* gGameName = "game";
#define GAME_NAME "game"

	struct API {
		//Console output
		void(*Log)(const char* pFormat, ...);
		//Formatted string
		char* (*format)(const char* pFormat, ...);
		//Request an asset of any type using the AL_ functions
		bool(*Asset_Request)(void** pOutput, const char* pDirectory, void(*AssetLoader)(void**, File));
		//Add an instance to the world, should probably make this easier
		void(*World_AddInstance)(Object* pObject);
		
		//Asset Loaders
		void (*AL_BasicAsset)(void**, File);
		void (*AL_Texture)(void**, File);
		void (*AL_Sound)(void**, File);
		void (*AL_Sprite)(void**, File);

		//Input_GetBinding functions to get if an input is down or not
		bool (*Input_GetBindingIsUp)(Input::inputname_t pCode);
		bool (*Input_GetBindingWentDown)(Input::inputname_t pCode);
		bool (*Input_GetBindingIsDown)(Input::inputname_t pCode);
		bool (*Input_GetBindingWentUp)(Input::inputname_t pCode);
		
		//Audio utility
		u8(*Audio_PlaySound)(MIX_Audio*);
		void(*Audio_StopChannel)(u8, s64);
		void(*Audio_PlayMusic)(MIX_Audio*, bool);
		void(*Audio_StopMusic)(s64);
		
	};


	struct {
		bool(*Init)();
		//Object*(*CreateInstance)(u8 pObjectID);
		//This should be defined in engine, not game
		//Object*(*GetBindingObjectByName)(const char* pObjectName);
		u8(*GetExpectedEngineVersion)();
		void(*Unload)();
		API* (*GetEngineFunctions)();
	} gGame;
	
	extern SDL_SharedObject* gGameDLL;
	

	[[nodiscard]] bool Init();

	void Unload();

	void dUpdate();

	Object* CreateInstanceByName(const char* pName);



}

#endif