#include "render.hpp"

#include <SDL3/SDL_error.h>
#include <SDL3/SDL_surface.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3_image/SDL_image.h>

#include <algorithm>
#include <cmath>
#include <filesystem>
#include <iostream>
#include <unordered_map>
#include <vector>

// Definito da CMake: percorso assoluto della cartella assets/.
#ifndef CHESS_ASSETS_DIR
#define CHESS_ASSETS_DIR "assets"
#endif

namespace {

std::unordered_map<std::string, TTF_Font*> g_fonts;
std::unordered_map<std::string, SDL_Texture*> g_textures;
bool g_ttf_initialized = false;

std::string make_font_key(const std::string& path, float size) {
	return path + "#" + std::to_string(size);
}

// Calcola il rettangolo di destinazione a partire dalle dimensioni base
// dell'immagine (o della regione da disegnare). Se w o h non sono validi
// vengono ricavati mantenendo le proporzioni.
bool make_dest_rect(float base_w, float base_h,
                    float x, float y, float w, float h,
                    SDL_FRect* out) {
	if (!out || base_w <= 0.0f || base_h <= 0.0f) {
		return false;
	}

	if (w <= 0.0f && h <= 0.0f) {
		w = base_w;
		h = base_h;
	} else if (w <= 0.0f) {
		w = h * (base_w / base_h);
	} else if (h <= 0.0f) {
		h = w * (base_h / base_w);
	}

	*out = SDL_FRect{x, y, w, h};
	return true;
}

}

namespace render {

bool init() {
	if (g_ttf_initialized) {
		return true;
	}
	if (!TTF_Init()) {
		std::cerr << "TTF_Init fallita: " << SDL_GetError() << std::endl;
		return false;
	}
	g_ttf_initialized = true;
	return true;
}

void shutdown() {
	for (auto& [key, texture] : g_textures) {
		if (texture) {
			SDL_DestroyTexture(texture);
		}
	}
	g_textures.clear();

	for (auto& [key, font] : g_fonts) {
		if (font) {
			TTF_CloseFont(font);
		}
	}
	g_fonts.clear();

	if (g_ttf_initialized) {
		TTF_Quit();
		g_ttf_initialized = false;
	}
}

std::string asset_path(const std::string& relative) {
	std::error_code ec;
	const std::filesystem::path given(relative);
	if (std::filesystem::is_regular_file(given, ec)) {
		return given.string();
	}
	return (std::filesystem::path(CHESS_ASSETS_DIR) / given).string();
}

TTF_Font* load_font(const std::string& font, float size) {
	if (!init()) {
		return nullptr;
	}

	const std::string path = asset_path(font);
	const std::string key = make_font_key(path, size);

	if (auto it = g_fonts.find(key); it != g_fonts.end()) {
		return it->second;
	}

	TTF_Font* loaded = TTF_OpenFont(path.c_str(), size);
	if (!loaded) {
		std::cerr << "Impossibile caricare il font '" << path
		          << "': " << SDL_GetError() << std::endl;
		return nullptr;
	}

	g_fonts.emplace(key, loaded);
	return loaded;
}

bool draw_text(SDL_Renderer* renderer,
               const std::string& text,
               const std::string& font,
               float size,
               float x, float y,
               SDL_Color color) {
	if (!renderer) {
		return false;
	}
	if (text.empty()) {
		return true;
	}

	TTF_Font* f = load_font(font, size);
	if (!f) {
		return false;
	}

	SDL_Surface* surface = TTF_RenderText_Blended(f, text.c_str(), text.size(), color);
	if (!surface) {
		std::cerr << "TTF_RenderText_Blended fallita: " << SDL_GetError() << std::endl;
		return false;
	}

	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
	if (!texture) {
		std::cerr << "SDL_CreateTextureFromSurface fallita: " << SDL_GetError() << std::endl;
		SDL_DestroySurface(surface);
		return false;
	}

	const SDL_FRect dst{
		x,
		y,
		static_cast<float>(surface->w),
		static_cast<float>(surface->h)
	};

	const bool ok = SDL_RenderTexture(renderer, texture, nullptr, &dst);
	if (!ok) {
		std::cerr << "SDL_RenderTexture fallita: " << SDL_GetError() << std::endl;
	}

	SDL_DestroyTexture(texture);
	SDL_DestroySurface(surface);
	return ok;
}

bool text_size(const std::string& font,
               float size,
               const std::string& text,
               int* w, int* h) {
	TTF_Font* f = load_font(font, size);
	if (!f) {
		return false;
	}

	int tw = 0;
	int th = 0;
	if (!TTF_GetStringSize(f, text.c_str(), text.size(), &tw, &th)) {
		std::cerr << "TTF_GetStringSize fallita: " << SDL_GetError() << std::endl;
		return false;
	}

	if (w) *w = tw;
	if (h) *h = th;
	return true;
}

bool draw_text_centered(SDL_Renderer* renderer,
                        const std::string& text,
                        const std::string& font,
                        float size,
                        float center_x, float y,
                        SDL_Color color) {
	int w = 0;
	int h = 0;
	if (!text_size(font, size, text, &w, &h)) {
		return false;
	}
	return draw_text(renderer, text, font, size,
	                 center_x - static_cast<float>(w) * 0.5f, y, color);
}

SDL_Texture* load_sprite(SDL_Renderer* renderer, const std::string& sprite) {
	if (!renderer) {
		return nullptr;
	}

	const std::string path = asset_path(sprite);
	if (auto it = g_textures.find(path); it != g_textures.end()) {
		return it->second;
	}

	SDL_Texture* texture = IMG_LoadTexture(renderer, path.c_str());
	if (!texture) {
		std::cerr << "Impossibile caricare lo sprite '" << path
		          << "': " << SDL_GetError() << std::endl;
		return nullptr;
	}

	// Gli sprite sono pixel art: niente filtro bilineare quando vengono scalati.
	SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

	g_textures.emplace(path, texture);
	return texture;
}

bool sprite_size(SDL_Renderer* renderer,
                 const std::string& sprite,
                 int* w, int* h) {
	SDL_Texture* texture = load_sprite(renderer, sprite);
	if (!texture) {
		return false;
	}

	float tw = 0.0f;
	float th = 0.0f;
	if (!SDL_GetTextureSize(texture, &tw, &th)) {
		std::cerr << "SDL_GetTextureSize fallita: " << SDL_GetError() << std::endl;
		return false;
	}

	if (w) *w = static_cast<int>(tw);
	if (h) *h = static_cast<int>(th);
	return true;
}

bool draw_sprite(SDL_Renderer* renderer,
                 const std::string& sprite,
                 float x, float y,
                 float w, float h) {
	SDL_Texture* texture = load_sprite(renderer, sprite);
	if (!texture) {
		return false;
	}

	float tw = 0.0f;
	float th = 0.0f;
	if (!SDL_GetTextureSize(texture, &tw, &th)) {
		std::cerr << "SDL_GetTextureSize fallita: " << SDL_GetError() << std::endl;
		return false;
	}

	SDL_FRect dst{};
	if (!make_dest_rect(tw, th, x, y, w, h, &dst)) {
		return false;
	}

	if (!SDL_RenderTexture(renderer, texture, nullptr, &dst)) {
		std::cerr << "SDL_RenderTexture fallita: " << SDL_GetError() << std::endl;
		return false;
	}
	return true;
}

bool draw_sprite_centered(SDL_Renderer* renderer,
                          const std::string& sprite,
                          float center_x, float center_y,
                          float w, float h) {
	SDL_Texture* texture = load_sprite(renderer, sprite);
	if (!texture) {
		return false;
	}

	float tw = 0.0f;
	float th = 0.0f;
	if (!SDL_GetTextureSize(texture, &tw, &th)) {
		std::cerr << "SDL_GetTextureSize fallita: " << SDL_GetError() << std::endl;
		return false;
	}

	SDL_FRect dst{};
	if (!make_dest_rect(tw, th, 0.0f, 0.0f, w, h, &dst)) {
		return false;
	}
	dst.x = center_x - dst.w * 0.5f;
	dst.y = center_y - dst.h * 0.5f;

	if (!SDL_RenderTexture(renderer, texture, nullptr, &dst)) {
		std::cerr << "SDL_RenderTexture fallita: " << SDL_GetError() << std::endl;
		return false;
	}
	return true;
}

bool draw_sprite_region(SDL_Renderer* renderer,
                        const std::string& sprite,
                        const SDL_FRect& src,
                        float x, float y,
                        float w, float h) {
	SDL_Texture* texture = load_sprite(renderer, sprite);
	if (!texture) {
		return false;
	}

	SDL_FRect dst{};
	if (!make_dest_rect(src.w, src.h, x, y, w, h, &dst)) {
		return false;
	}

	if (!SDL_RenderTexture(renderer, texture, &src, &dst)) {
		std::cerr << "SDL_RenderTexture fallita: " << SDL_GetError() << std::endl;
		return false;
	}
	return true;
}

void draw_circle(SDL_Renderer* renderer,
                 float cx, float cy, float radius,
                 SDL_Color color) {
	if (!renderer || radius <= 0.0f) {
		return;
	}

	SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
	SDL_SetRenderDrawColor(renderer, color.r, color.g, color.b, color.a);

	const int y0 = static_cast<int>(std::floor(cy - radius));
	const int y1 = static_cast<int>(std::ceil(cy + radius));

	std::vector<SDL_FRect> rects;
	rects.reserve(static_cast<size_t>(std::max(0, y1 - y0 + 1)));

	for (int y = y0; y <= y1; ++y) {
		const float dy = (static_cast<float>(y) + 0.5f) - cy;
		const float rem = radius * radius - dy * dy;
		if (rem <= 0.0f) {
			continue;
		}
		const float dx = std::sqrt(rem);
		rects.push_back(SDL_FRect{cx - dx, static_cast<float>(y), dx * 2.0f, 1.0f});
	}

	if (!rects.empty()) {
		SDL_RenderFillRects(renderer, rects.data(), static_cast<int>(rects.size()));
	}
}

} // namespace render
