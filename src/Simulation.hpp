#pragma once
#include <memory>
#include <thread>

#include "Buffer.hpp"


class Simulation {
private:
	std::unique_ptr<Buffer> src_buffer;
	std::unique_ptr<Buffer> target_buffer;

	std::vector<std::thread> workers;
	size_t strip_size;
	size_t last_strip_size;
	size_t num_threads;
public:
	Simulation(Position size);
	[[nodiscard]] Buffer& state();
	void step();
};