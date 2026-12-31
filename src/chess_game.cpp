#include "chess_game.hpp"
#include <cstdlib>
#include <iostream>
#include <vector>

bool Chess::is_white(const Board& b, int i, int j) {
	return ((b[i][j] > 0) ? true : false);
}

void Chess::copy_state_test() {
	for (int i = 0; i < 8; i++)
		for (int j = 0; j < 8; j++) {
			state_test[i][j]=state[i][j];
		}
}

void Chess::check_pawn(const Board& b, int i, int j, std::vector<pos>& list) {
	pos list_piece;
	std::vector<pos_xy> pos_pawn;
    pos_xy test_pos;
    if ((is_white(b, i, j) ? (i != 0 && b[i - 1][j] == 0)
         : (i != 7 && b[i + 1][j] == 0))) {
		test_pos.x = is_white(b, i, j) ? i - 1 : i + 1;
		test_pos.y = j;
		pos_pawn.push_back(test_pos);

		if ((is_white(b, i, j)) ? (i == 6 && b[i - 2][j] == 0) : (i == 1 && b[i + 2][j] == 0)) {
			test_pos.x = is_white(b, i, j) ? i - 2 : i + 2;
			test_pos.y = j;
			pos_pawn.push_back(test_pos);
		}
	}
	if (is_white(b, i, j) ? (j != 0 && b[i - 1][j - 1] < 0) : (j != 0 && b[i + 1][j - 1] > 0)) {
		test_pos.x = is_white(b, i, j) ? i - 1 : i + 1;
		test_pos.y = j - 1;
		pos_pawn.push_back(test_pos);
	}
	if (is_white(b, i, j) ? (j != 0 && b[i - 1][j + 1] < 0) : (j != 0 && b[i + 1][j + 1] > 0)) {
		test_pos.x = is_white(b, i, j) ? i - 1 : i + 1;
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
    list.push_back(list_piece);
}

void Chess::check_king(const Board& b, int i, int j, std::vector<pos>& list) {
	pos list_piece;
	pos_xy test_pos;
    std::vector<pos_xy> pos_king;

    for (int s = -1; s < 2; s++) {
		if (j + s >= 0 && j + s < 8 && i != 0 &&
			(is_white(b, i, j) ? b[i - 1][j + s] <= 0
             : b[i - 1][j + s] >= 0)) {
			test_pos.x = i - 1;
			test_pos.y = j + s;
			pos_king.push_back(test_pos);
		}
		if (j + s >= 0 && j + s < 8 && i != 7 &&
			(is_white(b, i, j) ? b[i + 1][j + s] <= 0
             : b[i + 1][j + s] >= 0)) {
			test_pos.x = i + 1;
			test_pos.y = j + s;
			pos_king.push_back(test_pos);
        }
        if (s != 0 && j + s < 8 && j + s >= 0 &&
            (is_white(b, i, j) ? b[i][j + s] <= 0 : b[i][j + s] >= 0)) {
			test_pos.x = i;
			test_pos.y = j + s;
			pos_king.push_back(test_pos);
        }
    }

    if (i == (is_white(b, i, j) ? 7 : 0) && j == 4) {
        const bool white_king = is_white(b, i, j);
        const int rook_value = white_king ? 6 : -6;

        if ((white_king ? is_castle_white : is_castle_black) &&
            b[i][7] == rook_value &&
            b[i][5] == 0 && b[i][6] == 0) {
            test_pos.x = i;
            test_pos.y = j + 2;
            pos_king.push_back(test_pos);
        }

        if ((white_king ? is_castle_L_white : is_castle_L_black) &&
            b[i][0] == rook_value &&
            b[i][1] == 0 && b[i][2] == 0 && b[i][3] == 0) {
            test_pos.x = i;
            test_pos.y = j - 2;
            pos_king.push_back(test_pos);
        }
    }


	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_king;
    list.push_back(list_piece);
}

std::vector<pos_xy> Chess::list_direction(const Board& b, int i, int j, int dir) {
	// dir = 0 -> diagonale || dir = 1 -> ortogonale || dir = 2 -> entrambi

	std::vector<pos_xy> pos_piece;
    pos_xy test_pos;
    if (dir == 1 || dir == 2) {
		for (int s = i + 1; s < 8; s++) {
			if (b[s][j] == 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(b, i, j) ? b[s][j] > 0 : b[s][j] < 0) {
				break;
			}
			if (is_white(b, i, j) ? b[s][j] < 0 : b[s][j] > 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				break;
			}
        }
        for (int s = i - 1; s >= 0; s--) {
			if (b[s][j] == 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(b, i, j) ? b[s][j] > 0 : b[s][j] < 0) {
				break;
			}
			if (is_white(b, i, j) ? b[s][j] < 0 : b[s][j] > 0) {
				test_pos.x = s;
				test_pos.y = j;
				pos_piece.push_back(test_pos);
				break;
			}
        }
        for (int s = j + 1; s < 8; s++) {
			if (b[i][s] == 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(b, i, j) ? b[i][s] > 0 : b[i][s] < 0) {
				break;
			}
			if (is_white(b, i, j) ? b[i][s] < 0 : b[i][s] > 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				break;
			}
        }
        for (int s = j - 1; s >= 0; s--) {
			if (b[i][s] == 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				continue;
			}
			if (is_white(b, i, j) ? b[i][s] > 0 : b[i][s] < 0) {
				break;
			}
			if (is_white(b, i, j) ? b[i][s] < 0 : b[i][s] > 0) {
				test_pos.x = i;
				test_pos.y = s;
				pos_piece.push_back(test_pos);
				break;
			}
        }
    }
    if (dir == 0 || dir == 2) {
		for (int s = 1; s < (j > i ? 8 - j : 8 - i); s++) {
			if (b[i+s][j+s] == 0) {
				test_pos.x = i + s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(b, i, j) ? b[i + s][j + s] > 0 : b[i + s][j + s] < 0) {
				break;
            }
            if (is_white(b, i, j) ? b[i + s][j + s] < 0 : b[i + s][j + s] > 0) {
				test_pos.x = i + s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
        for (int s = 1; s <= (j < i ?  j : i); s++) {
			if (b[i - s][j - s] == 0) {
				test_pos.x = i - s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(b, i, j) ? b[i - s][j - s] > 0 : b[i - s][j - s] < 0) {
				break;
            }
            if (is_white(b, i, j) ? b[i - s][j - s] < 0 : b[i - s][j - s] > 0) {
				test_pos.x = i - s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
        for (int s = 1; s <= (j < 7 - i ? j : 7 - i); s++) {
			if (b[i + s][j - s] == 0) {
				test_pos.x = i + s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(b, i, j) ? b[i + s][j - s] > 0 : b[i + s][j - s] < 0) {
				break;
            }
            if (is_white(b, i, j) ? b[i + s][j - s] < 0 : b[i + s][j - s] > 0) {
				test_pos.x = i + s;
				test_pos.y = j - s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
        for (int s = 1; s <= (i < 7 - j ? i : 7 - j); s++) {
			if (b[i - s][j + s] == 0) {
				test_pos.x = i - s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				continue;
            }
            if (is_white(b, i, j) ? b[i - s][j + s] > 0 : b[i - s][j + s] < 0) {
				break;
            }
            if (is_white(b, i, j) ? b[i - s][j + s] < 0 : b[i - s][j + s] > 0) {
				test_pos.x = i - s;
				test_pos.y = j + s;
				pos_piece.push_back(test_pos);
				break;
            }
        }
    }
	return pos_piece;
}

void Chess::check_knight(const Board& b, int i, int j, std::vector<pos>& list) {
	pos list_piece;
	pos_xy test_pos;
    std::vector<pos_xy> pos_knight;

    if (i + 2 < 8 && j + 1 < 8 &&
        (is_white(b, i, j) ? b[i + 2][j + 1] <= 0
         : b[i + 2][j + 1] >= 0)) {
		test_pos.x = i + 2;
        test_pos.y = j + 1;
		pos_knight.push_back(test_pos);
    }
    if (i + 2 < 8 && j - 1 > -1 &&
        (is_white(b, i, j) ? b[i + 2][j - 1] <= 0
         : b[i + 2][j - 1] >= 0)) {
		test_pos.x = i + 2;
        test_pos.y = j - 1;
		pos_knight.push_back(test_pos);
    }
    if (i - 2 > -1 && j + 1 < 8 &&
        (is_white(b, i, j) ? b[i - 2][j + 1] <= 0
         : b[i - 2][j + 1] >= 0)) {
		test_pos.x = i - 2;
        test_pos.y = j + 1;
		pos_knight.push_back(test_pos);
    }
    if (i - 2 > -1 && j - 1 > -1 &&
        (is_white(b, i, j) ? b[i - 2][j - 1] <= 0
         : b[i - 2][j - 1] >= 0)) {
		test_pos.x = i - 2;
        test_pos.y = j - 1;
		pos_knight.push_back(test_pos);
    }
    if (i + 1 < 8 && j + 2 < 8 &&
        (is_white(b, i, j) ? b[i + 1][j + 2] <= 0
         : b[i + 1][j + 2] >= 0)) {
		test_pos.x = i + 1;
        test_pos.y = j + 2;
		pos_knight.push_back(test_pos);
    }
    if (i - 1 > -1 && j + 2 < 8 &&
        (is_white(b, i, j) ? b[i - 1][j + 2] <= 0
         : b[i - 1][j + 2] >= 0)) {
		test_pos.x = i - 1;
        test_pos.y = j + 2;
		pos_knight.push_back(test_pos);
    }
    if (i + 1 < 8 && j - 2 > -1 &&
        (is_white(b, i, j) ? b[i + 1][j - 2] <= 0
         : b[i + 1][j - 2] >= 0)) {
		test_pos.x = i + 1;
        test_pos.y = j - 2;
		pos_knight.push_back(test_pos);
    }
    if (i - 1 > -1 && j - 2 > -1 &&
        (is_white(b, i, j) ? b[i - 1][j - 2] <= 0
         : b[i - 1][j - 2] >= 0)) {
		test_pos.x = i - 1;
        test_pos.y = j - 2;
		pos_knight.push_back(test_pos);
    }

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_knight;
    list.push_back(list_piece);
}

void Chess::check_rock(const Board& b, int i, int j, std::vector<pos>& list) {
	pos list_piece;
    std::vector<pos_xy> pos_rock = list_direction(b, i, j, 1);

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_rock;
    list.push_back(list_piece);
}

void Chess::check_bishop(const Board& b, int i, int j, std::vector<pos>& list) {
	pos list_piece;
    std::vector<pos_xy> pos_bishop = list_direction(b, i, j, 0);

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_bishop;
    list.push_back(list_piece);
}

void Chess::check_queen(const Board& b, int i, int j, std::vector<pos>& list) {
	pos list_piece;
    std::vector<pos_xy> pos_queen = list_direction(b, i, j, 2);

	list_piece.x = i;
	list_piece.y = j;
    list_piece.list = pos_queen;
    list.push_back(list_piece);
}


void Chess::test_move(int ix, int iy, int fx, int fy) {
	const int moved_piece = state_test[ix][iy];

	state_test[fx][fy] = moved_piece;
    state_test[ix][iy] = 0;


	if ((moved_piece == 2 || moved_piece == -2) &&
	    ix == fx && (fy - iy == 2 || iy - fy == 2)) {
		const int rook_from = fy > iy ? 7 : 0;
		const int rook_to = fy > iy ? 5 : 3;

		state_test[ix][rook_to] = state_test[ix][rook_from];
		state_test[ix][rook_from] = 0;
	}

    if (is_en_passant && fx == en_passant_loc.x &&
        fy == en_passant_loc.y) {
		if (fx > 0 && state_test[fx - 1][fy] == 1)
            state_test[fx - 1][fy] = 0;
        if (fx < 7 && state_test[fx + 1][fy] == -1)
            state_test[fx + 1][fy] = 0;
    }
}

bool Chess::is_king_attacked_on_test(bool mover) {
	const int king_value = mover ? 2 : -2;
	pos_xy king{-1, -1};

	for (int i = 0; i < 8 && king.x == -1; ++i) {
		for (int j = 0; j < 8; ++j) {
			if (state_test[i][j] == king_value) {
				king = {i, j};
				break;
			}
		}
    }

	if (king.x == -1) {
		return false;
	}

	const int saved_turn = turn;
	turn = mover ? 1 : 0;
	check_move(false);
	turn = saved_turn;

	const auto& opponent_moves =
		mover ? black_list_test : white_list_test;

	for (const auto& piece : opponent_moves) {
		for (const auto& mv : piece.list) {
			if (mv.x == king.x && mv.y == king.y) {
				return true;
			}
		}
	}

	return false;
}

bool Chess::castle_traversed_squares_safe(int ix, int iy, int fy) {
	const bool mover_white = state[ix][iy] > 0;
	const int step = (fy > iy) ? 1 : -1;

	copy_state_test();
	if (is_king_attacked_on_test(mover_white)) {
		return false;
	}

	copy_state_test();
	test_move(ix, iy, ix, iy + step);
	if (is_king_attacked_on_test(mover_white)) {
		return false;
	}

	return true;
}

void Chess::erase_not_legal() {

	std::vector<pos>& l = (turn ? black_list : white_list);
	for (auto &a : l) {
        for (auto i = a.list.begin(); i != a.list.end();) {
			const bool castling_move =
				i->x == a.x &&
				(state[a.x][a.y] == 2 || state[a.x][a.y] == -2) &&
				(i->y == a.y + 2 || i->y == a.y - 2);

			if (castling_move &&
			    !castle_traversed_squares_safe(a.x, a.y, i->y)) {
				i = a.list.erase(i);
				continue;
			}

            copy_state_test();
            test_move(a.x, a.y, i->x, i->y);
            if (is_king_attacked_on_test(turn == 0)) {
				i = a.list.erase(i);
            } else {
				i++;
            }
        }
	}
}

void Chess::check_move(bool x) {
	// x = true -> check state || x = false -> check state_test

    const Board& b = x ? state : state_test;

    auto& wl = x ? white_list : white_list_test;
    auto& bl = x ? black_list : black_list_test;


	bl.clear();
    wl.clear();

    auto& list = turn ? bl : wl;
	for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
			if (b[i][j] == 0)
				continue;
            if (turn ? b[i][j] == -1 : b[i][j] == 1) {
				check_pawn(b, i, j, list);
				continue;
            }
            if (turn ? b[i][j] == -6 : b[i][j] == 6) {
				check_rock(b, i, j, list);
				continue;
            }
            if (turn ? b[i][j] == -5 : b[i][j] == 5) {
				check_knight(b, i, j, list);
				continue;
            }
            if (turn ? b[i][j] == -4 : b[i][j] == 4) {
				check_bishop(b, i, j, list);
				continue;
            }
            if (turn ? b[i][j] == -3 : b[i][j] == 3) {
				check_queen(b, i, j, list);
				continue;
            }
            if (turn ? b[i][j] == -2 : b[i][j] == 2) {
				check_king(b, i, j, list);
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

	if (is_castle_white && state[selected.x][selected.y] == 2 && poss.y - selected.y == 2) {
        state[7][5] = 6;
        state[7][7] = 0;
    }
    if (is_castle_L_white && state[selected.x][selected.y] == 2 && selected.y - poss.y == 2) {
        state[7][3] = 6;
        state[7][0] = 0;
    }
    if (is_castle_black && state[selected.x][selected.y] == -2 && poss.y - selected.y == 2) {
        state[0][5] = -6;
        state[0][7] = 0;
    }
    if (is_castle_L_black && state[selected.x][selected.y] == -2 && selected.y - poss.y == 2) {
        state[0][3] = -6;
        state[0][0] = 0;
	}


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
    if (is_castle_white && is_castle_L_white && state[poss.x][poss.y] == 2) {
		is_castle_L_white = is_castle_white = false;
    }
    if (is_castle_black && is_castle_L_black && state[poss.x][poss.y] == -2) {
		is_castle_L_black = is_castle_black = false;
    }
    if (is_castle_white && state[poss.x][poss.y] == 6 && selected.y == 7) {
		is_castle_white = false;
    }
    if (is_castle_L_white && state[poss.x][poss.y] == 6 && selected.y == 0) {
		is_castle_L_white = false;
    }
    if (is_castle_black && state[poss.x][poss.y] == -6 && selected.y == 7) {
		is_castle_black = false;
    }
    if (is_castle_L_black && state[poss.x][poss.y] == -6 && selected.y == 0) {
		is_castle_L_black = false;
    }
    turn ^= 1;
    check_move(true);
    erase_not_legal();
}

bool Chess::move(pos_xy selected, pos_xy poss) {
	for (auto& a : (turn ? black_list : white_list)) {
		if (a.x == selected.x && a.y == selected.y) {
			for (auto& b : a.list) {
				if (b.x == poss.x && b.y == poss.y) {
					return true;
				}
			}
			return false;
		}
	}
	return false;
}
