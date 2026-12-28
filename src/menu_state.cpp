#include "menu_state.hpp"
#include "play_state.hpp"
#include "game.hpp"
#include "render.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keycode.h>
#include <memory>
#include <string>
#include <format>

SDL_AppResult menu_state::handle_event(const SDL_Event &e) {
	switch (e.type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;

		case SDL_EVENT_KEY_DOWN:
			if (!e.key.repeat && e.key.key == SDLK_Q) {
				return SDL_APP_SUCCESS;
            }
            if (!e.key.repeat && e.key.key == SDLK_RETURN) {
				game_->change_state(std::make_unique<play_state>());
			}
			break;

		default:
			break;
		}

		return SDL_APP_CONTINUE;
}

void menu_state::update(float dt) {
	time += dt;
}

void menu_state::render(SDL_Renderer *r) {
	SDL_SetRenderDrawColor(r, 17, 33, 34, 255);
	SDL_RenderClear(r);

	int w = 0;
	int h = 0;
	SDL_GetCurrentRenderOutputSize(r, &w, &h);
	const float cx = static_cast<float>(w) * 0.5f;

	const SDL_Color title_color{240, 240, 245, 255};
	const SDL_Color text_color{170, 175, 190, 255};

    render::draw_text_centered(r, "Chess", "Montserrat/static/Montserrat-Bold.ttf", 72.0f, cx, static_cast<float>(h) * 0.30f, title_color);

    std::string text = "time: " + std::format("{:.1f}", time);

	render::draw_text_centered(r, text, "Montserrat/static/Montserrat-Regular.ttf", 28.0f, cx, static_cast<float>(h) * 0.55f, text_color);

	SDL_RenderPresent(r);
}
