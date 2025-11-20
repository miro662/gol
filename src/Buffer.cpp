#include <random>
using namespace std;

#include "Buffer.hpp"

Buffer::Buffer(Position size) : size(size) {
	data = std::vector<uint8_t>(size.x * size.y, false);
}

void Buffer::set(Position position, bool value) {
	auto pos = position_to_index(position);
	data[pos] = value;
}

bool Buffer::get(Position position) const {
	auto pos = position_to_index(position);
	return data[pos];
}

bool Buffer::get_safe(Position position) const {
	if (position.x >= size.x || position.y >= size.y || position.x < 0 || position.y < 0) {
		return false;
	}
	return get(position);
}

Position Buffer::get_size() const {
	return size;
}

size_t Buffer::position_to_index(Position position) const {
	assert(position.x < size.x && position.y < size.y);
	return position.y * size.x + position.x;
}

void random_init(Buffer& buffer, float density) {
	random_device rd;
	mt19937 gen(rd());
	uniform_real_distribution<> dis(0.0, 1.0);

	for (Position pos : buffer.positions()) {
		buffer.set(pos, dis(gen) < density);
	}
}