#pragma once

enum class Direction {
  S = 0,
  N = 1
};

inline Direction opposite_direction(const Direction& d) {
  return d == Direction::S ? Direction::N : Direction::S;
}

inline const char *to_string(Direction e) {
  switch (e) {
    case Direction::S: return "S";
    case Direction::N: return "N";
    default: return "unknown";
  }
}
