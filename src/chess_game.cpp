#include "chess_game.hpp"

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

void Chess::check_rock(int i, int j) {

}

void Chess::check_move() {
	black_list.clear();
	white_list.clear();
	for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {


			if (state[i][j] == 0)
				continue;
            if (state[i][j] == 1 || state[i][j] == -1) {
				check_pawn(i,j);
            }
            if (state[i][j] == -6 || state[i][j] == 6) {
				check_rock(i,j);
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
