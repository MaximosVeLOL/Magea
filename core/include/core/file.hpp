#ifndef __FILE_H__
#define __FILE_H__

#include <SDL3/SDL.h>
#include <core/common.hpp>

namespace FileSystem {
	inline const char* GetBaseGameDirectory() {
		return "C:/source/MageaGame";
	}

	inline const char* GetAssetDirectory() {
		return "C:/source/MageaGame/assets";
	}

	inline char* GetStringAsAsset(const char* pDirectory) {
		const char* assetDir = FileSystem::GetAssetDirectory();
		size_t realDirLen = SDL_strlen(assetDir) + SDL_strlen(pDirectory) + 1 + 1 + 1;
		char* realDirectory = new char[realDirLen];
		SDL_snprintf(realDirectory, realDirLen - 1, "%s/%s", assetDir, pDirectory);
		return realDirectory;
	}
}

struct File {
	SDL_IOStream* mStream = nullptr;
	char* mDirectory = nullptr;

	SDL_PathInfo mInfo = SDL_PathInfo();

	bool Open(const char* pDirectory, const char* pMode = "r") {

		char* realDirectory = FileSystem::GetStringAsAsset(pDirectory);
		mStream = SDL_IOFromFile(realDirectory, pMode);
		if (!mStream)
			return false;
		size_t l = SDL_strlen(realDirectory);
		mDirectory = new char[l + 1];
		SDL_strlcpy(mDirectory, realDirectory, l + 1);
		if(pMode[0] != 'w') SDL_GetPathInfo(mDirectory, &mInfo);
		return true;
	}

	//Returns based if mStream != nullptr
	bool IsOpen() { return mStream; };
	template<typename T>
	T Read() {
		if (!mStream) return T();
		T ret = T();
		SDL_ReadIO(mStream, &ret, sizeof(T));
		return ret;
	}
	void* Read(u8 pLength) {
		u8* ret = new u8[pLength];
		SDL_ReadIO(mStream, ret, pLength);
		return ret;
	}

	void Write(void* pData, u32 pSize) {
		SDL_WriteIO(mStream, pData, pSize);
	}
	template<typename T>
	void Write(T pValue) {
		SDL_WriteIO(mStream, &pValue, sizeof(T));
	}

	void Close() {
		if (mStream) {
			SDL_FlushIO(mStream);
			SDL_CloseIO(mStream);
			mStream = nullptr;
		}
		if (mDirectory) {
			delete[] mDirectory;
			mDirectory = nullptr;
		}
	}

	operator bool() {
		return IsOpen();
	}

	File() { 
		mInfo.access_time = 0;
		mInfo.create_time = 0;
		mInfo.modify_time = 0;
		mInfo.size = 0;
		mInfo.type = SDL_PATHTYPE_NONE; 
	
	}
	File(const char* pDirectory, const char* pMode = "r") : File() { Open(pDirectory, pMode); }

	~File() {
		//delete[] mDirectory;
		//if (mStream) Close();
	}
};

#endif