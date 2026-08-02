#ifndef __ENGINE_H__
#define __ENGINE_H__

//Exposes core engine functions to other files

#include <SDL3/SDL.h>


namespace Engine {
	/*	Initializes the engine and its components.
		Return values:
		0 - No errors occured
		1 - Some components failed to init, but they aren't necessary
		2 - Core components failed to init, do not continue!

	*/
	extern unsigned char Init();
	extern void UpdateAndRender();
	extern SDL_AppResult HandleEvent(SDL_Event* event);
	extern void Stop(SDL_AppResult result);
}


#endif