#pragma once
#include <cstdint>
#include <SDL2/SDL.h>

#include "Buffer.hpp"
#include "Position.hpp"

class Window {
private:
	Position resolution;
	SDL_Window* window;
	SDL_Surface* screen_surface;
	SDL_Surface* back_surface;

	uint32_t black;
	uint32_t white;
public:
	Window(Position resolution);
	~Window();

	bool should_close();
	void draw_buffer(Buffer& buffer);
	void flip();
};