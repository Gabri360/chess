#include "chess_game.hpp"



void Chess::check_move() {
	for (int i = 0; i < 8; i++) {
        for (int j = 0; j < 8; j++) {
            pos list_piece;
			if (state[i][j] == 0)
				continue;
			if (state[i][j] == 1) {
				if(i!=0) {
                    if (state[i - 1][j] == 0) {
                        std::vector<pos_xy> pos_pawn;
						pos_xy test_pos;
						test_pos.x = j;
                        test_pos.y = i - 1;
                        pos_pawn.push_back(test_pos);
                        list_piece.x = j;
                        list_piece.y = i;
                        list_piece.list = pos_pawn;
                        total_list.push_back(list_piece);
					}
                }

			}
		}
	}
}
