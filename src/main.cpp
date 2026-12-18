#define SDL_MAIN_USE_CALLBACKS 1

#include <iostream>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>

namespace {

struct AppState {
	SDL_Window* window = nullptr;
	SDL_Renderer* renderer = nullptr;
};

}

extern "C" {

	SDL_AppResult SDLCALL SDL_AppInit(void** appstate, int argc, char* argv[]) {
		(void)argc;
		(void)argv;

		if (!SDL_Init(SDL_INIT_VIDEO)) {
			std::cerr << "SDL_Init fallita: " << SDL_GetError() << std::endl;
			return SDL_APP_FAILURE;
		}

		auto* state = new AppState();
		state->window = SDL_CreateWindow("Chess", 800, 600, SDL_WINDOW_RESIZABLE);
		if (!state->window) {
			std::cerr << "SDL_CreateWindow fallita: " << SDL_GetError() << std::endl;
			delete state;
			SDL_Quit();
			return SDL_APP_FAILURE;
		}


		state->renderer = SDL_CreateRenderer(state->window, nullptr);
		if (!state->renderer) {
			std::cerr << "SDL_CreateRenderer fallita: " << SDL_GetError() << std::endl;
			SDL_DestroyWindow(state->window);
			delete state;
			SDL_Quit();
			return SDL_APP_FAILURE;
		}

		SDL_SetRenderVSync(state->renderer, 1);

		*appstate = state;
		return SDL_APP_CONTINUE;
	}

	SDL_AppResult SDLCALL SDL_AppIterate(void* appstate) {
		auto* state = static_cast<AppState*>(appstate);

		SDL_SetRenderDrawColor(state->renderer, 30, 30, 40, 255);
		SDL_RenderClear(state->renderer);

		SDL_RenderPresent(state->renderer);
		return SDL_APP_CONTINUE;
	}

	SDL_AppResult SDLCALL SDL_AppEvent(void* appstate, SDL_Event* event) {
		(void)appstate;

		switch (event->type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;

		case SDL_EVENT_KEY_DOWN:
			if (!event->key.repeat && event->key.key == SDLK_Q) {
				return SDL_APP_SUCCESS;
			}
			break;

		default:
			break;
		}

		return SDL_APP_CONTINUE;
	}

	void SDLCALL SDL_AppQuit(void* appstate, SDL_AppResult result) {
		(void)result;
		if (appstate) {
			auto* state = static_cast<AppState*>(appstate);
			if (state->renderer) {
				SDL_DestroyRenderer(state->renderer);
			}
			if (state->window) {
				SDL_DestroyWindow(state->window);
			}
			delete state;
		}
		SDL_Quit();
	}

}
