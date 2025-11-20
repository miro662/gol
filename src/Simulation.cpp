#include <array>
using namespace std;

#include "Simulation.hpp"

Simulation::Simulation(Position size)
	: src_buffer(make_unique<Buffer>(size))
	, target_buffer(make_unique<Buffer>(size))
{
	num_threads = std::thread::hardware_concurrency();
	workers = vector<thread>(num_threads);
	strip_size = size.y / num_threads;
	last_strip_size = size.y - strip_size * (num_threads - 1);
}

Buffer& Simulation::state() {
	return *src_buffer;
}

int8_t alive_neighbors(Position position, const Buffer& buffer) {
	static constexpr std::array<Position, 8> offsets = { {
		{-1, -1}, {0, -1}, {1, -1},
		{-1,  0},          {1,  0},
		{-1,  1}, {0,  1}, {1,  1},
	} };

	auto count = 0;
	for (const auto& offset : offsets) {
		if (buffer.get_safe(position + offset)) {
			count++;
		}
	}
	return count;
}

void Simulation::step() {
	for (size_t t = 0; t < num_threads; t++) {
		workers[t] = thread([this, t]() {
			auto local_ss = (t == num_threads - 1) ? last_strip_size : strip_size;
			for (size_t y = t * local_ss; y < (t + 1) * local_ss; y++) {
				for (size_t x = 0; x < src_buffer->get_size().x; x++) {
					Position pos(x, y);
					int8_t neighbors = alive_neighbors(pos, *src_buffer);
					bool alive = src_buffer->get(pos);
					target_buffer->set(pos, alive ? (neighbors == 2 || neighbors == 3) : (neighbors == 3));
				}
			}
			});
	}

	for (auto& worker : workers) {
		worker.join();
	}

	swap(src_buffer, target_buffer);
}