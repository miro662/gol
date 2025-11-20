#pragma once

#include <cstddef>
#include <cassert>
#include <ranges>

struct Position {
	std::ptrdiff_t x, y;
	constexpr Position(std::ptrdiff_t xx, std::ptrdiff_t yy) : x(xx), y(yy) {}

	auto operator<=>(const Position&) const = default;
	constexpr Position operator+(const Position& other) const {
		return Position(x + other.x, y + other.y);
	}

	auto positions() const {
		using namespace std;
		assert(x >= 0 && y >= 0);
		using namespace std::views;

		return views::iota(ptrdiff_t{ 0 }, x) | views::transform([this](ptrdiff_t xx) {
			return views::iota(ptrdiff_t{ 0 }, y) | views::transform([xx](ptrdiff_t yy) {return Position(xx, yy); });
			}) | join;
	}
};