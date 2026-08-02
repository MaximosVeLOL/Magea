#include <magea/game.hpp>

//For definitions
#include <magea/object.hpp>
#include <magea/asset.hpp>
#include <magea/world.hpp>
#include <core/input.hpp>


//#include <filesystem>

#include <magea/comopt.hpp>

namespace Game {

	SDL_SharedObject* gGameDLL = nullptr;

	constexpr u8 ENGINE_VERSION = 0x00;

	constexpr bool dUseHotReload = true;

	SDL_Time dDLLCreateTime = 0;

	bool SetupDLLFunctions() {
#ifdef CO_G_SCRIPTING
#else
		gGame.Init = (bool(*)())SDL_LoadFunction(gGameDLL, "Init");
		//gGame.CreateInstance = (Object*(*)(u8))SDL_LoadFunction(gGameDLL, "CreateInstance");
		//gGame.GetObjectByName = (Object*(*)(const char*))SDL_LoadFunction(gGameDLL, "GetObjectByName");
		gGame.GetEngineFunctions = (API * (*)())SDL_LoadFunction(gGameDLL, "GetEngineFunctions");
		gGame.GetExpectedEngineVersion = (u8(*)())SDL_LoadFunction(gGameDLL, "GetExpectedEngineVersion");
		gGame.Unload = (void(*)())SDL_LoadFunction(gGameDLL, "Unload");

		if (!gGameDLL || !gGame.Init || /*!gGame.CreateInstance || !gGame.GetObjectByName || */ !gGame.GetEngineFunctions || !gGame.GetExpectedEngineVersion || !gGame.Unload)
			return false;

		if (gGame.GetExpectedEngineVersion() != ENGINE_VERSION) {
			Unload();
			return false;
		}


		API* f = gGame.GetEngineFunctions();
		f->Log = Log;

		f->format = format;
		
		f->Asset_Request = Asset::Request;
		f->World_AddInstance = World::AddObject;
		f->AL_BasicAsset = Asset::AL_BasicAsset;
		f->AL_Texture = Asset::AL_Texture;
		f->AL_Sound = Asset::AL_Sound;

		f->Input_GetBindingIsUp = Input::GetBindingIsUp;
		f->Input_GetBindingWentDown = Input::GetBindingWentDown;
		f->Input_GetBindingIsDown = Input::GetBindingIsDown;
		f->Input_GetBindingWentUp = Input::GetBindingWentUp;

		f->Audio_PlaySound = Audio::PlaySound;
		f->Audio_StopChannel = Audio::StopChannel;
		f->Audio_PlayMusic = Audio::PlayMusic;
		f->Audio_StopMusic = Audio::StopMusic;

		return true;
#endif
	}

	[[nodiscard]] bool Init() {
#ifdef CO_G_SCRIPTING

#else
		Log("Going to load game dll...");
		//char* dllDirectory = FileSystem::GetStringAsAsset("dlls/" GAME_NAME ".dll");
		char* dllDirectory = nullptr;
		if constexpr (dUseHotReload) {
			char* dllPath = FileSystem::GetStringAsAsset("dlls/" GAME_NAME ".dll");
			if (!SDL_GetPathInfo(dllPath, NULL) )
				return false;
			char* hotPath = FileSystem::GetStringAsAsset("dlls/" GAME_NAME "_hotreload.dll");;
			if (!SDL_CopyFile(dllPath, hotPath)) {
				Log("Failed to copy the hot-reload DLL! Reverting to no hot-reload...");
				dllDirectory = dllPath;
				delete[] hotPath;
			}
			else {
				delete[] dllPath;
				dllDirectory = hotPath;
			}
			
		}
		else dllDirectory = FileSystem::GetStringAsAsset("dlls/" GAME_NAME ".dll");

		gGameDLL = SDL_LoadObject(dllDirectory);
		delete[] dllDirectory;

		SetupDLLFunctions();

		gGame.Init();
#endif
		return true;
	}

	void Unload() {
		gGame.Unload();
		SDL_UnloadObject(gGameDLL);
	}

	void dUpdate() {
		static SDL_PathInfo i;
		static char* dllPath = FileSystem::GetStringAsAsset("dlls/" GAME_NAME ".dll");
		SDL_GetPathInfo(dllPath, &i);
		if (i.create_time != dDLLCreateTime && dDLLCreateTime != 0) {
			//SDL_UnloadObject(gGameDLL);
			//gGameDLL = nullptr;
			SDL_SharedObject* newObject = SDL_LoadObject(dllPath);
			if (!newObject) {
				Log("Failed to load the new game.dll!\nReverting changes...");
				dDLLCreateTime = 0;
				return;
			}
			gGameDLL = newObject;
			SetupDLLFunctions();

			//Just incase??
			//gGame.Init();
			
			dDLLCreateTime = i.create_time;
		}
	}

	Object* CreateInstanceByName(const char* pName) {
		char* realName = format("%sExt", pName);
		
		Object* (*content)() = (Object * (*)())SDL_LoadFunction(gGameDLL, realName);
		delete[] realName;
		if (!content) return nullptr;
		return content();
	}
}