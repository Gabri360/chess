#define SDL_MAIN_USE_CALLBACKS 1
#include <SDL3/SDL_init.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>
#include "game.hpp"

Game game;


extern "C" {

	SDL_AppResult SDLCALL SDL_AppInit(void** appstate, int argc, char* argv[]) {
		(void)argc;
		(void)argv;
        (void)appstate;

		if(!game.init()) return SDL_APP_FAILURE;

		return SDL_APP_CONTINUE;
	}

	SDL_AppResult SDLCALL SDL_AppIterate(void* appstate) {
        (void)appstate;

        game.tick();
		game.render();
		return SDL_APP_CONTINUE;
	}

	SDL_AppResult SDLCALL SDL_AppEvent(void* appstate, SDL_Event* event) {
		(void)appstate;

        return game.handle_event(*event);

	}

	void SDLCALL SDL_AppQuit(void* appstate, SDL_AppResult result) {
        (void)result;
        (void)appstate;
		game.quit();
	}

}
