#pragma once

#include "state.hpp"
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_stdinc.h>
#include <SDL3/SDL_video.h>
#include <memory>

class Game {

public:
  bool init();
  void tick();
  void render();
  SDL_AppResult handle_event(const SDL_Event& e);
  void quit();

  void change_state(std::unique_ptr<State> next);
  void change_state_now(std::unique_ptr<State> next);

private:
  SDL_Window* window_ = nullptr;
  SDL_Renderer *renderer_ = nullptr;
  Uint64 last_ = 0;
  Uint64 freq_ = 0;


  std::unique_ptr<State> current_;
  std::unique_ptr<State> pending_;

};
