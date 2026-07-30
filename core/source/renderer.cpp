#include <core/renderer.hpp>

namespace Render {

	//Atleast 8 bytes
	union {
		SDL_Renderer* render;
		SDL_Window* window;
	} gRenderStuff;

	//These 3 should only be used by the renderer
	
	SDL_Renderer* GetRender() { return gRenderStuff.render; }
	SDL_Surface* GetSurface() { return SDL_GetWindowSurface(gRenderStuff.window); }

	//SDL_Renderer* GetRender() { return static_cast<SDL_Renderer*>(gRenderThing); }
	//SDL_Surface* GetSurface() { return SDL_GetWindowSurface(static_cast<SDL_Window*>(gRenderThing)); }
	//SDL_Surface * GetSurface() { return static_cast<SDL_Surface*>(gRenderThing); }
	//SDL_FRect RectToFloat(SDL_Rect pIn) { return { static_cast<float>(pIn.x), static_cast<float>(pIn.y), static_cast<float>(pIn.w), static_cast<float>(pIn.h) }; }

	SDL_Rect RectToSDLRect(RRect pRect) {
		return {static_cast<int>(pRect.x), static_cast<int>(pRect.y), static_cast<int>(pRect.width), static_cast<int>(pRect.height) };
	}
	SDL_FRect RectToSDLFloatRect(RRect pRect) {
		return {static_cast<float>(pRect.x), static_cast<float>(pRect.y), static_cast<float>(pRect.width), static_cast<float>(pRect.height) };
	}


	[[nodiscard]] bool Init() {
		if (!SDL_Init(SDL_INIT_EVENTS | SDL_INIT_VIDEO | SDL_INIT_GAMEPAD)) return false;
		SDL_Window* w = SDL_CreateWindow("Application", 960, 540, SDL_WINDOW_RESIZABLE);
		if (!w) return false;

		if (sUseHA) gRenderStuff.render = SDL_CreateRenderer(w, NULL);
		else gRenderStuff.window = w;
		//gRenderThing = (sUseHA ? (void*)SDL_CreateRenderer(w, NULL) : w); //If anything other than NULL is used, it crashes
		if (!gRenderStuff.render) return false;
		return true;
	}

	void Clear() {
		if (sUseHA) {
			SDL_RenderClear(GetRender());
			return;
		}
		SDL_ClearSurface(GetSurface(), 1, 1, 1, 1);
	}

	void SetColor(Color pColor) {
		if (sUseHA) {
			SDL_SetRenderDrawColor(GetRender(), pColor.r, pColor.g, pColor.b, 0xFF);
		}
	}

	//Renders a rect with the current draw color
	void Rect(RRect pPosition) {
		if (sUseHA) {
			SDL_FRect pos = RectToSDLFloatRect(pPosition);
			SDL_RenderRect(GetRender(), &pos);
			return;
		}
		SDL_Surface* s = SDL_CreateSurface(1, 1, SDL_PIXELFORMAT_XRGB8888);
		SDL_FillSurfaceRect(s, NULL, 0xFFFFFFFF);
		SDL_Rect pos = RectToSDLRect(pPosition);
		SDL_BlitSurface(s, NULL, GetSurface(), &pos);

	}
	//Renders a rect with the selected color
	void Rect(RRect pPosition, Color pColor) {
		SetColor(pColor);
		Rect(pPosition);
	}

	//Renders a filled rect with the current draw color
	void FillRect(RRect pPosition) {
		if (sUseHA) {
			SDL_FRect pos = RectToSDLFloatRect(pPosition);
			SDL_RenderFillRect(GetRender(), &pos);
		}
	}
	//Renders a filled rect with the selected color
	void FillRect(RRect pPosition, Color pColor) {
		SetColor(pColor);
		FillRect(pPosition);
	}

	void Texture(void* pTexture, RRect pPosition) {
		if (sUseHA) {
			SDL_FRect pos = RectToSDLFloatRect(pPosition);
			SDL_RenderTexture(GetRender(), static_cast<SDL_Texture*>(pTexture), NULL, &pos);
			return;
		}
		SDL_Surface* s = static_cast<SDL_Surface*>(pTexture);
		SDL_Rect pos = RectToSDLRect(pPosition);
		SDL_BlitSurface(s, NULL, GetSurface(), &pos);
		//TODO - Implement
	}
	void Texture(void* pTexture, RRect pPosition, RRect pPart) {
		SDL_FRect r1 = RectToSDLFloatRect(pPosition);
		SDL_FRect r2 = RectToSDLFloatRect(pPart);
		SDL_RenderTexture(GetRender(), static_cast<SDL_Texture*>(pTexture), &r1, &r2);
	}

	void Text(RVector pPosition, const char* pFormat, ...) {
		if (sUseHA) {
			SetColor({ 0, 0, 0 });
			char* text = format(pFormat);
			SDL_RenderDebugText(GetRender(), static_cast<float>(pPosition.x), static_cast<float>(pPosition.y), text);
			delete[] text;
			//SDL_RenderDebugTextFormat(GetRender(), static_cast<float>(pPosition.x), static_cast<float>(pPosition.y), pFormat);
			return;
		}
		FillRect({ static_cast<u16>(pPosition.x), static_cast<u16>(pPosition.y), 16, static_cast<u8>(SDL_strlen(pFormat) * 16) }, { 255, 0, 255 });
	}

	void Present() {
		if (sUseHA) {
			SDL_RenderPresent(GetRender());
			return;
		}
		SDL_UpdateWindowSurface(gRenderStuff.window);
	}
}