#include <cstdint>

#include <SDL2/SDL.h>
#pragma comment(lib, "sdl2main")

#include "Position.hpp"
#include "Buffer.hpp"
#include "Window.hpp"
#include "Simulation.hpp"

using namespace std;


int main(int argc, char* argv[]) {
	SDL_Init(SDL_INIT_VIDEO);

	auto size = Position(1024, 1024);
	if (argc > 2) {
		size.x = std::atoi(argv[1]);
		size.y = std::atoi(argv[2]);
	}

	auto simulation = Simulation(size);
	random_init(simulation.state(), 0.3f);

	Window window(size);
	uint32_t time = SDL_GetTicks();

	while (!window.should_close()) {
		if (SDL_GetTicks() - time > 1000 / 120) {
			simulation.step();
			time = SDL_GetTicks();
		}

		window.draw_buffer(simulation.state());
		window.flip();
	}

	return -1;
}