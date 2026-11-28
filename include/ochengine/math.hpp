#pragma once

namespace ochengine {

constexpr float FindSquare(float x) {
  return x * x;
}

constexpr float FindDot(float x1, float y1, float x2, float y2) {
  return x1 * x2 + y1 * y2;
}

constexpr float FindMin(float x, float y) {
  return (x < y) ? x : y;
}

constexpr float FindMax(float x, float y) {
  return (x > y) ? x : y;
}

constexpr float FindClamp(float x, float minX, float maxX) {
  return FindMax(minX, FindMin(x, maxX));
}

constexpr float FindSign(float x) {
  return (x >= 0) ? 1.0f : -1.0f;
}

constexpr float FindAbs(float x) {
  return (x >= 0) ? x : -x;
}

inline float FindSqrt(float x) {
  if (x == 0 || x == 1) {
    return x;
  }

  float y = x;
  float z = (y + (x / y)) / 2;

  while (FindAbs(y - z) >= 0.000001f) { // 6 digits
    y = z;
    z = (y + (x / y)) / 2;
  }

  return z;
}

} // namespace ochengine
