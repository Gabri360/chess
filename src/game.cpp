#include "game.hpp"
#include "state.hpp"
#include "menu_state.hpp"
#include "render.hpp"
#include <SDL3/SDL.h>
#include <iostream>
#include <memory>


bool Game::init() {

	if (!SDL_Init(SDL_INIT_VIDEO)) {
		std::cerr << "SDL_Init fallita: " << SDL_GetError() << std::endl;
		return false;
    }
    last_ = SDL_GetPerformanceCounter();
	freq_ = SDL_GetPerformanceFrequency();

	window_ = SDL_CreateWindow("Chess", 1000, 1000, SDL_WINDOW_RESIZABLE);
	if (!window_) {
		std::cerr << "SDL_CreateWindow fallita: " << SDL_GetError() << std::endl;
		SDL_Quit();
		return false;
	}


	renderer_ = SDL_CreateRenderer(window_, nullptr);
	if (!renderer_) {
		std::cerr << "SDL_CreateRenderer fallita: " << SDL_GetError() << std::endl;
		SDL_DestroyWindow(window_);
		SDL_Quit();
		return false;
	}

    SDL_SetRenderVSync(renderer_, 1);

    if (!render::init()) {
        SDL_DestroyRenderer(renderer_);
        SDL_DestroyWindow(window_);
        SDL_Quit();
        return false;
    }

    change_state_now(std::make_unique<menu_state>());
    return true;
}

void Game::change_state(std::unique_ptr<State> next) {
	pending_=std::move(next);
}

void Game::change_state_now(std::unique_ptr<State> next) {
	if(current_) current_->exit();
	current_ = std::move(next);
    if (current_) {
		current_->game_ = this;
        current_->enter();
    }
}

void Game::tick() {
	Uint64 now = SDL_GetPerformanceCounter();
	float dt = static_cast<float>(static_cast<double>(now - last_) / static_cast<double>(freq_));
	last_ = now;
	current_->update(dt);
	if (pending_){
        change_state_now(std::move(pending_));
    }
}
void Game::render() {
	current_->render(renderer_);
}

SDL_AppResult Game::handle_event(const SDL_Event &e) {
	return current_->handle_event(e);
}

void Game::quit() {
	render::shutdown();

	if (renderer_) {
		SDL_DestroyRenderer(renderer_);
        renderer_ = nullptr;
	}
	if (window_) {
		SDL_DestroyWindow(window_);
        window_ = nullptr;
    }
	if (current_) {
		current_->exit();
		current_.reset();
	}
    pending_.reset();

	SDL_Quit();
}
