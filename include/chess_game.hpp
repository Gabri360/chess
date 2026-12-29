#pragma once

#include <vector>

struct pos_xy {
  int x;
  int y;
};

struct pos {
  int x;
  int y;
  std::vector<pos_xy> list;
};

class Chess {
private:
  void check_pawn(int i, int j);
  void check_rock(int i, int j);
  void check_king(int i, int j);
  void check_knight(int i, int j);
  void check_bishop(int i, int j);
  void check_queen(int i, int j);
  bool is_white(int i, int j);
  void en_passant_store(pos_xy selected, pos_xy poss);
  std::vector<pos_xy> list_direction(int i, int j, int dir);

  pos_xy en_passant_loc;
  bool is_en_passant = false;
public:
  void check_move();
  void make_move(pos_xy selected, pos_xy poss);
  bool move(pos_xy selected, pos_xy poss);

  int state[8][8] = {
      {-6, -5, -4, -3, -2, -4, -5, -6},
      {-1, -1, -1, -1, -1, -1, -1, -1},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {1, 1, 1, 1, 1, 1, 1, 1},
      {6, 5, 4, 3, 2, 4, 5, 6}};

  std::vector<pos> white_list;
  std::vector<pos> black_list;

  int turn = 0;
};
