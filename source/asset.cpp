#include <magea/asset.hpp>
#include <core/renderer.hpp>
#include <core/audio.hpp>
#include <magea/sprite.hpp>
#include <magea/comopt.hpp>

#ifdef CO_O_MULTI_THREADING
#include <thread>
#endif

namespace Asset {
#ifndef CO_O_LOWRAM
	namespace Default {
		u8 data[8] = {0, 128, 255, 0, 128, 255, 0, 128};
		SDL_Surface* surface = nullptr;
		SDL_Texture* texture = nullptr;
		MIX_Audio* sound = nullptr;
		Sprite sprite = {0};
	}
#define SET_DEFAULT(x) *pOutput = x;

#endif

#define SET_DEFAULT(x)

#define FAIL_ON_DEBUG if constexpr (false) return

	void AL_BasicAsset(void** pOutput, File pFile) {
		SET_DEFAULT(Default::data);
		FAIL_ON_DEBUG;
		*pOutput = pFile.Read(pFile.mInfo.size);
	}
	void AL_Texture(void** pOutput, File pFile) {
		if (Render::sUseHA) {
			SET_DEFAULT(Default::texture);
			FAIL_ON_DEBUG;
			SDL_Surface* s = SDL_LoadPNG_IO(pFile.mStream, false);
			if (s) {
				SDL_Texture* t = SDL_CreateTextureFromSurface(Render::GetRender(), s);
				if(t)
					*pOutput = t;
			}
			SDL_DestroySurface(s);
			return;
		}
		SET_DEFAULT(Default::surface);
		FAIL_ON_DEBUG;
		SDL_Surface* s = SDL_LoadPNG_IO(pFile.mStream, false);
		//if (!t) return;
		if(s)
			*pOutput = s;
	}
	void AL_Sound(void** pOutput, File pFile) {
		SET_DEFAULT(Default::sound);
		FAIL_ON_DEBUG;
		*pOutput = (void*)MIX_LoadAudio_IO(Audio::gMixer, pFile.mStream, true, false);
		pFile.Close();
	}
	void AL_Sprite(void** pOutput, File pFile) {
		SET_DEFAULT((void*)&Default::sprite);
		FAIL_ON_DEBUG;
		char* read = (char*)pFile.Read(3);
		if (read[0] != 's' || read[1] != 'p' || read[2] != 'r') {
			delete[] read;
			pFile.Close();
			return;
		}
		delete[] read;
		u8 animCount = pFile.Read<u8>();
		Sprite* sprite = new Sprite();
		sprite->anims = new Sprite_Animation[animCount];
		sprite->offsets = new u16[animCount];
		u16 totalOffset = 0;
		Sprite_Animation c;
		for (u8 i = 0; i < animCount;i++) {
			sprite->offsets[i] = totalOffset;
			sprite->anims[i].width = pFile.Read<SIZE_TYPE>();
			sprite->anims[i].height = pFile.Read<SIZE_TYPE>();
			sprite->anims[i].frameAmount = pFile.Read<u8>();
			sprite->anims[i].frameDelay = pFile.Read<u8>();
			totalOffset += sprite->anims[i].height;
		}

		*pOutput = sprite;

	}

	void Init() {
#ifndef CO_O_LOWRAM
		File f("texture/default.png");
		if (f.IsOpen()) {
			Default::surface = SDL_LoadPNG_IO(f.mStream, false);
			Default::texture = SDL_CreateTextureFromSurface(Render::GetRender(), Default::surface);
			f.Close();
		}
		f.Open("sound/default.mp3");
		if (f.IsOpen()) {
			Default::sound = MIX_LoadAudio_IO(Audio::gMixer, f.mStream, true, false);
			f.Close();
		}
		Default::sprite.texture = Default::texture;
		Default::sprite.offsets = new u16[1]{ 0 };
		Default::sprite.anims = new Sprite_Animation[1]{64, 64, 1, 0};
#endif
	}
/*
#if CO_MULTI_THREADING
	std::thread* Request(void** pOutput, const char* pDirectory, void(*AssetLoader)(void**, File)) {
		File f(pDirectory);
		if (!f.mStream) {
			*pOutput = nullptr;
			return nullptr;
		}
		std::thread* t = new std::thread(AssetLoader, pOutput, f);
		t->detach();
		return t;
	}
#else
*/
	bool Request(void** pOutput, const char* pDirectory, void(*AssetLoader)(void**, File)) {
		File f(pDirectory);
		if (!f.mStream) {
			*pOutput = nullptr;
			return false;
		}
#if CO_O_MULTI_THREADING == 1
		//This has the potential to cause some issues, as it accesses invalid memory addresses
		std::thread t(AssetLoader, pOutput, f);
		t.detach();
#else
		AssetLoader(pOutput, f);
#endif
		return true;
	}
//#endif
}