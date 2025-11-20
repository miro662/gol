#include "Window.hpp"

Window::Window(Position resolution) : resolution(resolution) {
	window = SDL_CreateWindow("Game of Life", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, resolution.x, resolution.y, SDL_WINDOW_SHOWN);
	screen_surface = SDL_GetWindowSurface(window);
	back_surface = SDL_CreateRGBSurfaceWithFormat(0, resolution.x, resolution.y, 32, screen_surface->format->format);

	black = SDL_MapRGB(back_surface->format, 0, 0, 0);
	white = SDL_MapRGB(back_surface->format, 255, 255, 255);
}

Window::~Window() {
	SDL_FreeSurface(back_surface);
	SDL_DestroyWindow(window);
}

bool Window::should_close() {
	SDL_Event e;
	while (SDL_PollEvent(&e)) {
		if (e.type == SDL_QUIT) {
			return true;
		}
		if (e.type == SDL_KEYDOWN) {
			if (e.key.keysym.sym == SDLK_ESCAPE) {
				SDL_FreeSurface(back_surface);
				SDL_DestroyWindow(window);
				SDL_Quit();
				return true;
			}
		}
	}
	return false;
}

void Window::draw_buffer(Buffer& buffer) {
	auto size = buffer.get_size();
	SDL_FillRect(back_surface, NULL, black);

	if (SDL_MUSTLOCK(back_surface)) {
		SDL_LockSurface(back_surface);
	}

	Uint32* pixels = (Uint32*)back_surface->pixels;
	int pitch = back_surface->pitch / 4; // pitch is in bytes, convert to pixels

	// Draw each cell
	for (ptrdiff_t yy = 0; yy < size.y; yy++) {
		for (ptrdiff_t xx = 0; xx < size.x; xx++) {
			bool is_alive = buffer.get(Position(xx, yy));
			pixels[yy * pitch + xx] = is_alive ? white : black;
		}
	}

	if (SDL_MUSTLOCK(back_surface)) {
		SDL_UnlockSurface(back_surface);
	}

	SDL_BlitSurface(back_surface, NULL, screen_surface, NULL);
}

void Window::flip() {
	SDL_UpdateWindowSurface(window);
}
