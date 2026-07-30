#ifndef __ASSET_H__
#define __ASSET_H__

#include <core/common.hpp>
#include <core/file.hpp>
#ifdef CO_MULTI_THREADING
#include <thread>
#endif

//This is a very dumbed down version of an asset loader, but for good reason.
//The two original versions had the assets managed by an asset manager; But now, whoever requests the asset manages it.
//This also allows for asset references to be removed, which saves a lot of memory, and abstractions!

namespace Asset {
	//Any other Asset Loader can be defined anywhere else, but these two are the most common.
	extern void AL_BasicAsset(void**, File);
	extern void AL_Texture(void**, File);
	extern void AL_Sound(void**, File);
	extern void AL_Sprite(void**, File);

	//Loads the default assets when stuff is loading
	void Init();
//#ifdef CO_MULTI_THREADING
//	std::thread* Request(void** pOutput, const char* pDirectory, void(*AssetLoader)(void**, File));
//#else
	bool Request(void** pOutput, const char* pDirectory, void(*AssetLoader)(void**, File));
//#endif
}

#endif