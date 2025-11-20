#pragma once
#include <vector>

#include "Position.hpp"

class Buffer {
private:
	std::vector<uint8_t> data;
	Position size;
	[[nodiscard]] size_t position_to_index(Position position) const;
public:
	Buffer(Position size);

	void set(Position position, bool value);
	[[nodiscard]] bool get(Position position) const;
	[[nodiscard]] bool get_safe(Position position) const;
	[[nodiscard]] auto positions() const {
		return size.positions();
	}
	Position get_size() const;
};

void random_init(Buffer& buffer, float density = 0.5);