#pragma once
#include "state.hpp"


class menu_state : public State {
public:
  SDL_AppResult handle_event(const SDL_Event& e) override;
  void update(float dt) override;
  void render(SDL_Renderer *r) override;

private:
  float time = 0.0f;
};
