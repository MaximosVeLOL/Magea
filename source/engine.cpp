#include <core/common.hpp>

#include <core/renderer.hpp>
#include <core/input.hpp>
#include <magea/world.hpp>
#include <magea/asset.hpp>


#include <magea/game.hpp>
#include <core/audio.hpp>

#include <magea/developer.hpp>

namespace Engine {
	unsigned char Init() {
		Log("!!Start of engine!!");
		if (!Render::Init()) [[unlikely]]
			return 2;
		if (!Audio::Init()) [[unlikely]]
			return 2;
		/*bool notGood;
		notGood = */Input::Init();

		Developer::LoadTool("editor");

		//notGood = World::Init();
		//notGood = Asset::Init();
		World::Init();
		Asset::Init();
		if (!Game::Init()) [[unlikely]] {
			Log("Failed to load game dll! (%s)", SDL_GetError());
			return SDL_APP_FAILURE;
		}

		//SDL_Log("!!End of AppInit!!");
		return 0;
		//return (notGood ? 1 : 0);
	}

	void UpdateAndRender() {
		Input::UpdateAllInput();

		Render::SetColor({ 255, 255, 255 });
		Render::Clear();

		World::Update();
		//Render::FillRect({ 200, 200, 50, 50 }, {0, 144, 0, 255});
		if (Input::GetBindingWentDown("dev_tools_toggle")) {
			Developer::ToggleTools();
			World::Reset();
		}
		Developer::Update();
		Audio::Update();


		World::Render();
		
		Render::Present();
		

		SDL_Delay(16);
	}

	SDL_AppResult HandleEvent(SDL_Event* event) {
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

	void Stop(SDL_AppResult result) {
		Log("!!End of engine!!");
		if (result == SDL_APP_FAILURE || true) {
			Log("Printing stdout to log.txt...");
			SDL_IOStream* s = SDL_IOFromFile("./log.txt", "w");
			if (!s) return;
			SDL_IOprintf(s, "Exited with error message (%s)\n\nstdout:\n\n", SDL_GetError());
			//SDL_IOprintf(s, "%s", stdout);
		}
		SDL_Quit();
		MIX_Quit();
	}
}