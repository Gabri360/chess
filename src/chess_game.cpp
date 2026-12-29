#include "chess_game.hpp"
#include <iostream>
#include <vector>

bool Chess::is_white(int i, int j) {
	return ((state[i][j] > 0) ? true : false);
}

void Chess::check_pawn(int i, int j) {
	pos list_piece;
	std::vector<pos_xy> pos_pawn;
    pos_xy test_pos;
    if ((is_white(i, j) ? (i != 0 && state[i - 1][j] == 0)
         : (i != 7 && state[i + 1][j] == 0))) {
		test_pos.x = is_white(i, j) ? i - 1 : i + 1;
		test_pos.y = j;
		pos_pawn.push_back(test_pos);

		if ((is_white(i,j)) ? (i == 6 && state[i - 2][j] == 0) : (i == 1 && state[i + 2][j] == 0)) {
			test_pos.x = is_white(i, j) ? i - 2 : i + 2;
			test_pos.y = j;
			pos_pawn.push_back(test_pos);
		}
	}
	if (is_white(i,j) ? (j != 0 && state[i - 1][j - 1] < 0) : (j != 0 && state[i + 1][j - 1] > 0)) {
		test_pos.x = is_white(i, j) ? i - 1 : i + 1;
		test_pos.y = j - 1;
		pos_pawn.push_back(test_pos);
	}
	if (is_white(i,j) ? (j != 0 && state[i - 1][j + 1] < 0) : (j != 0 && state[i + 1][j + 1] > 0)) {
		test_pos.x = is_white(i, j) ? i - 1 : i + 1;
		test_pos.y = j + 1;
		pos_pawn.push_back(test_pos);
    }
    if (is_en_passant &&
        ((en_passant_loc.x == i + 1 || en_passant_loc.x == i - 1) &&
         (en_passant_loc.y == j + 1 || en_passant_loc.y == j - 1))) {
		test_pos.x = en_passant_loc.x;
        test_pos.y = en_passant_loc.y;
        pos_pawn.push_back(test_pos);
    }

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_pawn;
    if(is_white(i,j))
		white_list.push_back(list_piece);
    else
		black_list.push_back(list_piece);
}

void Chess::check_king(int i, int j) {
	pos list_piece;
	pos_xy test_pos;
    std::vector<pos_xy> pos_king;

    for (int s = -1; s < 2; s++) {
		if (j + s >= 0 && j + s < 8 && i != 0 &&
			(is_white(i, j) ? state[i - 1][j + s] <= 0
             : state[i - 1][j + s] >= 0)) {
			test_pos.x = i - 1;
			test_pos.y = j + s;
			pos_king.push_back(test_pos);
		}
		if (j + s >= 0 && j + s < 8 && i != 7 &&
			(is_white(i, j) ? state[i + 1][j + s] <= 0
             : state[i + 1][j + s] >= 0)) {
			test_pos.x = i + 1;
			test_pos.y = j + s;
			pos_king.push_back(test_pos);
		}
    }

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_king;
    if(is_white(i,j))
		white_list.push_back(list_piece);
    else
		black_list.push_back(list_piece);
}

std::vector<pos_xy> Chess::list_direction(int i, int j, int dir) {
	// dir = 0 -> diagonale || dir = 1 -> ortogonale || dir = 2 -> entrambi

	std::vector<pos_xy> pos_piece;
    pos_xy test_pos;
    if (dir == 1 || dir == 2) {
		for (int s = i + 1; s < 8; s++) {
			if (state[s][j] == 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(i, j) ? state[s][j] > 0 : state[s][j] < 0) {
				break;
			}
			if (is_white(i, j) ? state[s][j] < 0 : state[s][j] > 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				break;
			}
        }
        for (int s = i - 1; s >= 0; s--) {
			if (state[s][j] == 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(i, j) ? state[s][j] > 0 : state[s][j] < 0) {
				break;
			}
			if (is_white(i, j) ? state[s][j] < 0 : state[s][j] > 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				break;
			}
        }
        for (int s = j + 1; s < 8; s++) {
			if (state[i][s] == 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(i, j) ? state[i][s] > 0 : state[i][s] < 0) {
				break;
			}
			if (is_white(i, j) ? state[i][s] < 0 : state[i][s] > 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				break;
			}
        }
        for (int s = j - 1; s >= 0; s--) {
			if (state[i][s] == 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(i, j) ? state[i][s] > 0 : state[i][s] < 0) {
				break;
			}
			if (is_white(i, j) ? state[i][s] < 0 : state[i][s] > 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				break;
			}
        }
    }
    if (dir == 0 || dir == 2) {
		for (int s = 1; s < (j > i ? 8 - j : 8 - i); s++) {
			if (state[i+s][j+s] == 0) {
				test_pos.x = i + s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(i, j) ? state[i + s][j + s] > 0 : state[i + s][j + s] < 0) {
				break;
            }
            if (is_white(i, j) ? state[i + s][j + s] < 0 : state[i + s][j + s] > 0) {
				test_pos.x = i + s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
        for (int s = 1; s <= (j < i ?  j : i); s++) {
			if (state[i - s][j - s] == 0) {
				test_pos.x = i - s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(i, j) ? state[i - s][j - s] > 0 : state[i - s][j - s] < 0) {
				break;
            }
            if (is_white(i, j) ? state[i - s][j - s] < 0 : state[i - s][j - s] > 0) {
				test_pos.x = i - s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
        for (int s = 1; s <= (j < 7 - i ? j : 7 - i); s++) {
			if (state[i + s][j - s] == 0) {
				test_pos.x = i + s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(i, j) ? state[i + s][j - s] > 0 : state[i + s][j - s] < 0) {
				break;
            }
            if (is_white(i, j) ? state[i + s][j - s] < 0 : state[i + s][j - s] > 0) {
				test_pos.x = i + s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
        for (int s = 1; s <= (i < 7 - j ? i : 7 - j); s++) {
			if (state[i - s][j + s] == 0) {
				test_pos.x = i - s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(i, j) ? state[i - s][j + s] > 0 : state[i - s][j + s] < 0) {
				break;
            }
            if (is_white(i, j) ? state[i - s][j + s] < 0 : state[i - s][j + s] > 0) {
				test_pos.x = i - s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
    }
	return pos_piece;
}

void Chess::check_knight(int i, int j) {
	pos list_piece;
	pos_xy test_pos;
    std::vector<pos_xy> pos_knight;

    if (i + 2 < 8 && j + 1 < 8 &&
        (is_white(i, j) ? state[i + 2][j + 1] <= 0
         : state[i + 2][j + 1] >= 0)) {
		test_pos.x = i + 2;
        test_pos.y = j + 1;
		pos_knight.push_back(test_pos);
    }
    if (i + 2 < 8 && j - 1 > -1 &&
        (is_white(i, j) ? state[i + 2][j - 1] <= 0
         : state[i + 2][j - 1] >= 0)) {
		test_pos.x = i + 2;
        test_pos.y = j - 1;
		pos_knight.push_back(test_pos);
    }
    if (i - 2 > -1 && j + 1 < 8 &&
        (is_white(i, j) ? state[i - 2][j + 1] <= 0
         : state[i - 2][j + 1] >= 0)) {
		test_pos.x = i - 2;
        test_pos.y = j + 1;
		pos_knight.push_back(test_pos);
    }
    if (i - 2 > -1 && j - 1 > -1 &&
        (is_white(i, j) ? state[i - 2][j - 1] <= 0
         : state[i - 2][j - 1] >= 0)) {
		test_pos.x = i - 2;
        test_pos.y = j - 1;
		pos_knight.push_back(test_pos);
    }
    if (i + 1 < 8 && j + 2 < 8 &&
        (is_white(i, j) ? state[i + 1][j + 2] <= 0
         : state[i + 1][j + 2] >= 0)) {
		test_pos.x = i + 1;
        test_pos.y = j + 2;
		pos_knight.push_back(test_pos);
    }
    if (i - 1 > -1 && j + 2 < 8 &&
        (is_white(i, j) ? state[i - 1][j + 2] <= 0
         : state[i - 1][j + 2] >= 0)) {
		test_pos.x = i - 1;
        test_pos.y = j + 2;
		pos_knight.push_back(test_pos);
    }
    if (i + 1 < 8 && j - 2 > -1 &&
        (is_white(i, j) ? state[i + 1][j - 2] <= 0
         : state[i + 1][j - 2] >= 0)) {
		test_pos.x = i + 1;
        test_pos.y = j - 2;
		pos_knight.push_back(test_pos);
    }
    if (i - 1 > -1 && j - 2 > -1 &&
        (is_white(i, j) ? state[i - 1][j - 2] <= 0
         : state[i - 1][j - 2] >= 0)) {
		test_pos.x = i - 1;
        test_pos.y = j - 2;
		pos_knight.push_back(test_pos);
    }

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_knight;
    if(is_white(i,j))
		white_list.push_back(list_piece);
    else
		black_list.push_back(list_piece);
}

void Chess::check_rock(int i, int j) {
	pos list_piece;
    std::vector<pos_xy> pos_rock = list_direction(i, j, 1);

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_rock;
    if(is_white(i,j))
		white_list.push_back(list_piece);
    else
		black_list.push_back(list_piece);
}

void Chess::check_bishop(int i, int j) {
	pos list_piece;
    std::vector<pos_xy> pos_bishop = list_direction(i, j, 0);

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_bishop;
    if(is_white(i,j))
		white_list.push_back(list_piece);
    else
		black_list.push_back(list_piece);
}

void Chess::check_queen(int i, int j) {
	pos list_piece;
    std::vector<pos_xy> pos_queen = list_direction(i, j, 2);

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_queen;
    if(is_white(i,j))
		white_list.push_back(list_piece);
    else
		black_list.push_back(list_piece);
}

void Chess::check_move() {
	black_list.clear();
	white_list.clear();
	for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {


			if (state[i][j] == 0)
				continue;
            if (state[i][j] == 1 || state[i][j] == -1) {
				check_pawn(i, j);
				continue;
            }
            if (state[i][j] == -6 || state[i][j] == 6) {
				check_rock(i, j);
				continue;
            }
            if (state[i][j] == -5 || state[i][j] == 5) {
				check_knight(i, j);
				continue;
            }
            if (state[i][j] == -4 || state[i][j] == 4) {
				check_bishop(i, j);
				continue;
            }
            if (state[i][j] == -3 || state[i][j] == 3) {
				check_queen(i, j);
				continue;
            }
            if (state[i][j] == -2 || state[i][j] == 2) {
				check_king(i, j);
				continue;
            }
		}
	}
}
void Chess::en_passant_store(pos_xy selected, pos_xy poss) {
	is_en_passant = false;
    if (state[selected.x][selected.y] == 1 && selected.x - poss.x == 2 &&
        (((poss.y > 0) ? (state[poss.x][poss.y - 1] == -1) : false) ||
         ((poss.y < 7) ? (state[poss.x][poss.y + 1] == -1) : false))) {
		is_en_passant = true;
        en_passant_loc.x = poss.x + 1;
        en_passant_loc.y = poss.y;
    }
    if (state[selected.x][selected.y] == -1 && poss.x - selected.x == 2 &&
        (((poss.y > 0) ? (state[poss.x][poss.y - 1] == 1) : false) ||
         ((poss.y < 7) ? (state[poss.x][poss.y + 1] == 1) : false))) {
		is_en_passant = true;
        en_passant_loc.x = poss.x - 1;
        en_passant_loc.y = poss.y;
	}
}



void Chess::make_move(pos_xy selected, pos_xy poss) {
	bool temp_en_passant = is_en_passant;
	en_passant_store(selected, poss);
	state[poss.x][poss.y] = state[selected.x][selected.y];
    state[selected.x][selected.y] = 0;
    if (temp_en_passant && poss.x == en_passant_loc.x &&
        poss.y == en_passant_loc.y) {
		if (state[poss.x - 1][poss.y] == 1)
            state[poss.x - 1][poss.y] = 0;
        if (state[poss.x + 1][poss.y] == -1)
            state[poss.x + 1][poss.y] = 0;
    }
    turn ^= 1;
}

bool Chess::move(pos_xy selected, pos_xy poss) {
	for (auto a : (turn ? black_list : white_list)) {
		if (a.x == selected.x && a.y == selected.y) {
			for (auto b : a.list) {
				if (b.x == poss.x &&b.y == poss.y) {
					return true;
				}
			}
			return false;
		}
	}
	return false;
}
