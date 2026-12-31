#pragma once

#include <vector>
#include <algorithm>

struct pos_xy {
  int x;
  int y;
};

struct pos {
  int x;
  int y;
  std::vector<pos_xy> list;
};

using Board = int[8][8];

class Chess {
private:
  void check_pawn(const Board& b, int i, int j, std::vector<pos>& list);
  void check_rock(const Board& b, int i, int j, std::vector<pos>& list);
  void check_king(const Board& b, int i, int j, std::vector<pos>& list);
  void check_knight(const Board& b, int i, int j, std::vector<pos>& list);
  void check_bishop(const Board& b, int i, int j, std::vector<pos>& list);
  void check_queen(const Board& b, int i, int j, std::vector<pos>& list);
  bool is_white(const Board& b, int i, int j);
  void copy_state_test();
  void en_passant_store(pos_xy selected, pos_xy poss);
  std::vector<pos_xy> list_direction(const Board& b, int i, int j, int dir);

  void test_move(int ix, int iy, int fx, int fy);
  bool is_king_attacked_on_test(bool mover);
  bool castle_traversed_squares_safe(int ix, int iy, int fy);

  pos_xy en_passant_loc;
  bool is_en_passant = false;
  bool is_castle_L_white = true;
  bool is_castle_white = true;
  bool is_castle_L_black = true;
  bool is_castle_black = true;
public:
  void check_move(bool x);
  void erase_not_legal();
  void make_move(pos_xy selected, pos_xy poss);
  bool move(pos_xy selected, pos_xy poss);

  Board state = {
      {-6, -5, -4, -3, -2, -4, -5, -6},
      {-1, -1, -1, -1, -1, -1, -1, -1},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {1, 1, 1, 1, 1, 1, 1, 1},
      {6, 5, 4, 3, 2, 4, 5, 6}};

  Board state_test;

  std::vector<pos> white_list;
  std::vector<pos> black_list;

  std::vector<pos> white_list_test;
  std::vector<pos> black_list_test;

  int turn = 0;
};
