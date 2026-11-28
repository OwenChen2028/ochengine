#pragma once

namespace ochengine {

template <typename T> struct Container {
  T *values;

  int size;
  int capacity;

  Container()
      : values(new T[10]),
        size(0),
        capacity(10) {}

  ~Container() {
    delete[] values;
  }

  Container(const Container &other)
      : values(new T[other.capacity]),
        size(other.size),
        capacity(other.capacity) {
    for (int i = 0; i < size; i++) {
      values[i] = other.values[i];
    }
  }

  Container &operator=(const Container &other) {
    if (this != &other) {
      T *const newValues = new T[other.capacity];

      for (int i = 0; i < other.size; ++i) {
        newValues[i] = other.values[i];
      }

      delete[] values;

      values = newValues;
      size = other.size;
      capacity = other.capacity;
    }

    return *this;
  }

  void addValue(T value) {
    if (size == capacity) {
      const int newCapacity = capacity * 2;
      T *const newValues = new T[newCapacity];

      for (int i = 0; i < size; i++) {
        newValues[i] = values[i];
      }

      delete[] values;

      values = newValues;
      capacity = newCapacity;
    }

    values[size] = value;
    size++;
  }

  void setValue(T value, int index) {
    if (index >= 0 && index < size) {
      values[index] = value;
    } else if (index == size) {
      addValue(value);
    }
  }

  T getValue(int index) const {
    if (index >= 0 && index < size) {
      return values[index];
    } else {
      return T(); // default value
    }
  }

  int getSize() const {
    return size;
  }

  int getCapacity() const {
    return capacity;
  }
};

} // namespace ochengine
