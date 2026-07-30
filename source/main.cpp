#include <core/renderer.hpp>
#include <core/input.hpp>
#include <world.h>
#include <asset.hpp>
#include <SDL3/SDL.h>

#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_main.h>

#include <game.hpp>
#include <core/audio.hpp>

#include <developer.hpp>


void buttonClickEvent() {
	Log("I have been clicked!");
}

SDL_AppResult SDL_AppInit(void** appstate, int argc, char* argv[]) {
	SDL_Log("!!Start of app!!");
	if(!Render::Init()) [[unlikely]]
		return SDL_APP_FAILURE;
	if (!Audio::Init()) [[unlikely]]
		return SDL_APP_FAILURE;
	
	Input::Init();
	
	Developer::LoadTool("editor");

	World::Init();
	Asset::Init();
	
	if (!Game::Init()) [[unlikely]] {
		Log("Failed to load game dll! (%s)", SDL_GetError());
		return SDL_APP_FAILURE;
	}

	//SDL_Log("!!End of AppInit!!");
	return SDL_APP_CONTINUE;

}





SDL_AppResult SDL_AppIterate(void* appstate) {
	//Log("!!Start of AppIterate!!");
	Input::UpdateAllInput();
	
	Render::SetColor({ 255, 255, 255 });
	Render::Clear();
	World::Update();
	//Render::FillRect({ 200, 200, 50, 50 }, {0, 144, 0, 255});
	Developer::Update();
	Render::Present();
	//Audio::Update();
	
	SDL_Delay(16);
	//Log("!!End of AppIterate!!");

	return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event) {
	if (event->type == SDL_EVENT_QUIT) return SDL_APP_SUCCESS;
	switch (event->type) {
	case SDL_EVENT_QUIT:
		return SDL_APP_SUCCESS;
	case SDL_EVENT_MOUSE_MOTION:
		Input::gMouseState.x = event->motion.x;
		Input::gMouseState.y = event->motion.y;
		//Input::gMouseState.state = event->motion.state;
		break;
	case SDL_EVENT_MOUSE_BUTTON_DOWN:
		Input::gMouseState.state = event->button.button;
		break;
	case SDL_EVENT_MOUSE_BUTTON_UP:
		Input::gMouseState.state = 0;
		break;
	}
	return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void* appstate, SDL_AppResult result) {
	SDL_Quit();
	MIX_Quit();
	if (result == SDL_APP_FAILURE || true) {
		SDL_IOStream* s = SDL_IOFromFile("log.txt", "w");
		SDL_IOprintf(s, "Failed with error message (%s), cout:\n\n", SDL_GetError());
		//SDL_IOprintf(s, "%s", stdout);
	}
}