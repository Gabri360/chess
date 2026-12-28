#pragma once
#include "state.hpp"
#include "chess_game.hpp"
#include <compare>

struct posf {
  float x;
  float y;
};

class play_state : public State {
public:
  SDL_AppResult handle_event(const SDL_Event& e) override;
  void update(float dt) override;
  void render(SDL_Renderer *r) override;

private:
  void update_board_layout(int w, int h);
  void draw_board(SDL_Renderer* r);
  void draw_labels(SDL_Renderer* r);
  void draw_pieces(SDL_Renderer *r);
  void draw_poss(SDL_Renderer *r);
  posf grid_to_pixel(int i, int j);

  float time = 0.0f;

  float board_x_ = 0.0f;
  float board_y_ = 0.0f;
  float cell_ = 0.0f;
  float board_size_ = 0.0f;

  Chess chess;
};
