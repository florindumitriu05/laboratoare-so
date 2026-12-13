//
// Created by alex on 12/12/2026.
//

#pragma once

enum class Direction {
  S = 0,
  N = 1
};

inline const char *to_string(Direction e) {
  switch (e) {
    case Direction::S: return "S";
    case Direction::N: return "N";
    default: return "unknown";
  }
}
