#pragma once
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_render.h>

class Game;

class State {
public:
  virtual ~State() = default;
  virtual void enter() {}
  virtual void exit() {}
  virtual SDL_AppResult handle_event(const SDL_Event& e) = 0;
  virtual void update(float dt) = 0;
  virtual void render(SDL_Renderer *r) = 0;
protected:
  Game* game_ = nullptr;

private:
  friend class Game;
};
