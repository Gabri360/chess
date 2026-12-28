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
public:
  void check_move();

  int state[8][8] = {
      {-6, -5, -4, -3, -2, -4, -5, -6},
      {-1, -1, -1, -1, -1, -1, -1, -1},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {0, 0, 0, 0, 0, 0, 0, 0},
      {1, 1, 1, 1, 1, 1, 1, 1},
      {6, 5, 4, 3, 2, 4, 5, 6}};

  std::vector<pos> total_list;
};
