#pragma once

#include <SDL3/SDL_render.h>
#include <string>

struct TTF_Font;

namespace render {

// Inizializza SDL_ttf. Da chiamare dopo SDL_Init.
// Idempotente: più chiamate non causano problemi.
bool init();

// Chiude i font in cache e deinizializza SDL_ttf.
void shutdown();

// Percorso di un file dentro assets/ (es. "Montserrat/static/Montserrat-Regular.ttf").
// Se il percorso esiste già così com'è (assoluto o relativo alla cwd) viene
// usato direttamente.
std::string asset_path(const std::string& relative);

// Carica un font (o lo recupera dalla cache).
// `font` è il nome del file dentro assets/ oppure un percorso esplicito.
// Ritorna nullptr in caso di errore.
TTF_Font* load_font(const std::string& font, float size);

// Disegna testo. `x`, `y` sono l'angolo in alto a sinistra del testo.
bool draw_text(SDL_Renderer* renderer,
               const std::string& text,
               const std::string& font,
               float size,
               float x, float y,
               SDL_Color color = {255, 255, 255, 255});

// Come draw_text, ma centrato orizzontalmente attorno a center_x.
bool draw_text_centered(SDL_Renderer* renderer,
                        const std::string& text,
                        const std::string& font,
                        float size,
                        float center_x, float y,
                        SDL_Color color = {255, 255, 255, 255});

// Dimensioni in pixel del testo renderizzato con il font dato.
bool text_size(const std::string& font,
               float size,
               const std::string& text,
               int* w, int* h);

// Carica (o recupera dalla cache) una texture da un'immagine dentro assets/.
// `sprite` è il nome del file dentro assets/ (es.
// "pieces/pixel chess_v1.2/16x32 pieces/W_Pawn.png") oppure un percorso
// esplicito. La texture appartiene a render: non va distrutta dal chiamante.
// Ritorna nullptr in caso di errore.
SDL_Texture* load_sprite(SDL_Renderer* renderer, const std::string& sprite);

// Dimensioni native in pixel dello sprite.
bool sprite_size(SDL_Renderer* renderer,
                 const std::string& sprite,
                 int* w, int* h);

// Disegna uno sprite con l'angolo in alto a sinistra in (x, y).
// Se `w` e `h` sono <= 0 usa le dimensioni native dell'immagine; se solo uno
// dei due è <= 0, l'altro viene calcolato mantenendo le proporzioni.
bool draw_sprite(SDL_Renderer* renderer,
                 const std::string& sprite,
                 float x, float y,
                 float w = 0.0f, float h = 0.0f);

// Come draw_sprite, ma centrato nel punto (center_x, center_y).
bool draw_sprite_centered(SDL_Renderer* renderer,
                          const std::string& sprite,
                          float center_x, float center_y,
                          float w = 0.0f, float h = 0.0f);

// Come draw_sprite, ma disegna solo la regione `src` dello sprite
// (utile per gli sprite sheet). Se `w`/`h` sono <= 0 usa la dimensione
// della regione sorgente.
bool draw_sprite_region(SDL_Renderer* renderer,
                        const std::string& sprite,
                        const SDL_FRect& src,
                        float x, float y,
                        float w = 0.0f, float h = 0.0f);

// Disegna un cerchio pieno di centro (cx, cy) e raggio `radius`.
// `color` supporta RGBA: con alpha < 255 il cerchio viene sfumato
// sulla scena sottostante (richiede SDL_BLENDMODE_BLEND, impostato qui).
void draw_circle(SDL_Renderer* renderer,
                 float cx, float cy, float radius,
                 SDL_Color color = {255, 255, 255, 255});

}
