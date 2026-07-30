#ifndef __RENDERER_H__
#define __RENDERER_H__

#include <SDL3/SDL.h>

#include <core/common.hpp> //For u8
#include <core/rect.hpp> //For RRect
#include <core/vector.hpp> //For RVector

namespace Render {

	constexpr bool sUseHA = true;

	struct Color {
		u8 r = 0, g = 0, b = 0;
		operator SDL_Rect() {
			return { r, g, b, 0xFF };
		}
	};

	//Needed by both versions
	//SDL_Window* gWindow = nullptr;
	
	//Can either be a SDL_Window or a SDL_Renderer


	//Can either be a SDL_Texture* or a SDL_Surface* depending on sUseHA
	typedef void texture_t;

	SDL_Renderer* GetRender();
	SDL_Surface* GetSurface();

	[[nodiscard]] bool Init();

	//namespace Draw {

	void Clear();

	void SetColor(Color pColor);

	void Rect(RRect pPosition);
	void Rect(RRect pPosition, Color pColor);
	void FillRect(RRect pPosition);

	void FillRect(RRect pPosition, Color pColor);

	void Texture(void* pTexture, RRect pPosition);
	void Texture(void* pTexture, RRect pPosition, RRect pPart);

	void Text(RVector pPosition, const char* pFormat, ...);

	void Present();
	//}
}

#endif