#include "play_state.hpp"
#include "chess_game.hpp"
#include "game.hpp"
#include "menu_state.hpp"
#include "render.hpp"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_keycode.h>
#include <SDL3/SDL_pixels.h>
#include <SDL3/SDL_render.h>
#include <algorithm>
#include <cmath>
#include <memory>
#include <string>

namespace {

constexpr const char* kBoardFont = "Montserrat/static/Montserrat-Bold.ttf";
constexpr const char* kPieceSpriteDir = "pieces/pixel chess_v1.2/16x32 pieces/";


const char* piece_sprite_name(int value) {
	static constexpr const char* kNames[] = {
		nullptr, "Pawn", "King", "Queen", "Bishop", "Knight", "Rook"
	};
	const int type = std::abs(value);
	if (type < 1 || type > 6) {
		return nullptr;
	}
	return kNames[type];
}

bool is_light_square(int row, int col) {
	return ((row + col) % 2) == 0;
}
} // namespace

void play_state::enter() {
	chess.check_move(true);
	chess.erase_not_legal();
}

SDL_AppResult play_state::handle_event(const SDL_Event &e) {
	switch (e.type) {
		case SDL_EVENT_QUIT:
			return SDL_APP_SUCCESS;

		case SDL_EVENT_KEY_DOWN:
			if (!e.key.repeat && e.key.key == SDLK_Q) {
				return SDL_APP_SUCCESS;
            }
            break;
        case SDL_EVENT_MOUSE_BUTTON_DOWN:
			if (e.button.button == SDL_BUTTON_LEFT) {
				handle_mouse_down(e.button.x, e.button.y);
			}
			break;

		case SDL_EVENT_MOUSE_BUTTON_UP:
			if (e.button.button == SDL_BUTTON_LEFT) {
				handle_mouse_up(e.button.x, e.button.y);
			}
			break;

		default:
			break;
		}

		return SDL_APP_CONTINUE;
}

bool play_state::pixel_to_grid(float x, float y, pos_xy* out) const {
	if (x < board_x_ || y < board_y_ ||
	    x >= board_x_ + board_size_ ||
	    y >= board_y_ + board_size_) {
		return false;
	}

	// Convenzione attuale: x = riga (i), y = colonna (j)
	out->x = static_cast<int>((y - board_y_) / cell_);
	out->y = static_cast<int>((x - board_x_) / cell_);
	return true;
}

void play_state::handle_mouse_down(float x, float y) {
	pos_xy cell;
	if (!pixel_to_grid(x, y, &cell)) {
		is_selected_ = 0;
		mouse_down_ = false;
		deselect_on_release_ = false;
		return;
	}

	// Click-click: seconda pressione su una destinazione valida -> mossa
	// immediata, senza aspettare il rilascio.
	if (is_selected_ &&
	    (cell.x != selected_.x || cell.y != selected_.y) &&
	    chess.move(selected_, cell)) {
		chess.make_move(selected_, cell);
		is_selected_ = 0;
		mouse_down_ = false;
		deselect_on_release_ = false;
		return;
	}

	mouse_down_ = true;
	deselect_on_release_ = false;

	if (!is_selected_) {
		selected_ = cell;
		is_selected_ = 1;
		return;
	}

	if (selected_.x == cell.x && selected_.y == cell.y) {
		// Premuto sul pezzo già selezionato: se rilasciato qui senza
		// trascinare, lo deseleziona (toggle).
		deselect_on_release_ = true;
		return;
	}

	// Casella non valida come destinazione: seleziona la nuova casella.
	selected_ = cell;
	is_selected_ = 1;
}

void play_state::handle_mouse_up(float x, float y) {
	if (!mouse_down_) {
		return;
	}
	mouse_down_ = false;

	pos_xy target;
	const bool inside = pixel_to_grid(x, y, &target);

	if (!is_selected_) {
		deselect_on_release_ = false;
		return;
	}

	if (!inside) {
		// Rilascio fuori dalla scacchiera: annulla la selezione.
		is_selected_ = 0;
		deselect_on_release_ = false;
		return;
	}

	if ((target.x != selected_.x || target.y != selected_.y) &&
	    chess.move(selected_, target)) {
		chess.make_move(selected_, target);
		is_selected_ = 0;
		deselect_on_release_ = false;
		return;
	}

	if (deselect_on_release_ &&
	    target.x == selected_.x && target.y == selected_.y) {
		is_selected_ = 0;
	}
	deselect_on_release_ = false;
}

void play_state::update(float dt) {
	time += dt;
}

void play_state::update_board_layout(int w, int h) {
	cell_ = std::floor(std::min(static_cast<float>(w), static_cast<float>(h)) * 0.70f / 8.0f);
	board_size_ = cell_ * 8.0f;
	board_x_ = static_cast<float>(w) * 0.05f;
	board_y_ = (static_cast<float>(h) - board_size_) * 0.5f;
}

void play_state::draw_board(SDL_Renderer *r) {
	const SDL_Color light{240, 217, 181, 255};
	const SDL_Color dark{181, 136, 99, 255};

	for (int row = 0; row < 8; ++row) {
		for (int col = 0; col < 8; ++col) {
			const SDL_Color c = is_light_square(row, col) ? light : dark;
			SDL_SetRenderDrawColor(r, c.r, c.g, c.b, c.a);

			const SDL_FRect square{
				board_x_ + static_cast<float>(col) * cell_,
				board_y_ + static_cast<float>(row) * cell_,
				cell_, cell_
			};
			SDL_RenderFillRect(r, &square);
		}
	}

	const float thickness = 3.0f;
	SDL_SetRenderDrawColor(r, 0, 0, 0, 255);

	const SDL_FRect border_rects[4] = {
		{ board_x_ - thickness,       board_y_ - thickness,       board_size_ + 2.0f * thickness, thickness }, // alto
		{ board_x_ - thickness,       board_y_ + board_size_,     board_size_ + 2.0f * thickness, thickness }, // basso
		{ board_x_ - thickness,       board_y_,                   thickness,                      board_size_ }, // sinistra
		{ board_x_ + board_size_,     board_y_,                   thickness,                      board_size_ }, // destra
	};
	SDL_RenderFillRects(r, border_rects, 4);
}

void play_state::draw_labels(SDL_Renderer *r) {
	const SDL_Color light{240, 217, 181, 255};
	const SDL_Color dark{181, 136, 99, 255};

	const float font_size = std::max(9.0f, cell_ * 0.20f);
	const float padding = cell_ * 0.08f;

	for (int rank = 0; rank < 8; ++rank) {
		const int row = 7 - rank;
		const SDL_Color color = is_light_square(row, 0) ? dark : light;
		const std::string label = std::to_string(rank + 1);

		const float x = board_x_ + padding;
		const float y = board_y_ + static_cast<float>(row) * cell_ + padding * 0.75f;

		render::draw_text(r, label, kBoardFont, font_size, x, y, color);
	}

	for (int col = 0; col < 8; ++col) {
		const SDL_Color color = is_light_square(7, col) ? dark : light;
		const std::string label(1, static_cast<char>('a' + col));

		int tw = 0;
		int th = 0;
		render::text_size(kBoardFont, font_size, label, &tw, &th);

		const float x = board_x_ + static_cast<float>(col + 1) * cell_
		              - static_cast<float>(tw) - padding;
		const float y = board_y_ + 7.0f * cell_ + cell_
		              - static_cast<float>(th) - padding * 0.75f;

		render::draw_text(r, label, kBoardFont, font_size, x, y, color);
	}
}

posf play_state::grid_to_pixel(int i, int j) {
	posf r;
    r.x = board_x_ + static_cast<float>(j) * cell_ + cell_ * 0.5f;
    r.y = board_y_ + static_cast<float>(i) * cell_ + cell_*0.5f;
	return r;
}

void play_state::draw_pieces(SDL_Renderer *r) {

	const float piece_height = cell_ * 1.3f;

	for (int i = 0; i < 8; ++i) {
		for (int j = 0; j < 8; ++j) {
			const int value = chess.state[i][j];
			if (value == 0) {
				continue;
			}

			const char* name = piece_sprite_name(value);
			if (!name) {
				continue;
			}

			const std::string sprite = std::string(kPieceSpriteDir)
				+ (value > 0 ? "W_" : "B_") + name + ".png";
			const posf center = grid_to_pixel(i, j);

			render::draw_sprite_centered(
				r, sprite, center.x, center.y - 0.2f* cell_, 0.0f, piece_height);
		}
	}
}


void play_state::draw_dot(SDL_Renderer *r, int i, int j) {
	posf center = grid_to_pixel(i, j);
	SDL_Color color_dot = {150, 150, 150, 130};
	render::draw_circle(r,center.x,center.y, cell_/3.0f, color_dot);
}

void play_state::draw_poss(SDL_Renderer *r) {
  if (is_selected_) {
      for (auto& a : (chess.turn ? chess.black_list : chess.white_list)) {
      if (a.x == selected_.x && a.y == selected_.y) {
        for (auto& b : a.list) {
			draw_dot(r,b.x,b.y);
        }
      }
    }
  }

}

void play_state::render(SDL_Renderer *r) {
	SDL_SetRenderDrawColor(r, 17, 33, 34, 255);
	SDL_RenderClear(r);

	int w = 0;
	int h = 0;
	SDL_GetCurrentRenderOutputSize(r, &w, &h);

	update_board_layout(w, h);
	draw_board(r);
    draw_labels(r);
    draw_pieces(r);
    draw_poss(r);

	SDL_RenderPresent(r);
}
