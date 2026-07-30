#include <core/common.hpp>
#include <SDL3/SDL.h>


void Log(const char* pFormat, ...) {
	SDL_Log(pFormat);
}

char* format(const char* pFormat, ...) {
	va_list args;
	va_start(args, pFormat);
	char* ret = new char[256];
	SDL_vsnprintf(ret, 255, pFormat, args);
	va_end(args);
	return ret;
}