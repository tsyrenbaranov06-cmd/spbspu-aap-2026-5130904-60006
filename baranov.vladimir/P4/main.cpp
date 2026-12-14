#include <iostream>
#include <cstddef>
#include <cctype>
#include <limits>
#include <stdexcept>

namespace baranov {
  char* readLine(std::istream& input)
  {
    const std::size_t initial_capacity = 16;
    std::size_t capacity = initial_capacity;
    std::size_t size = 0;
    char* text = new char[capacity];
    try {
      char symbol = '\0';
      while (input.get(symbol) && symbol != '\n') {
        if (size == capacity - 1) {
          if (capacity > std::numeric_limits< std::size_t >::max() / 2) {
            throw std::length_error("Input is too long");
          }
          const std::size_t new_capacity = capacity * 2;
          char* const expanded = new char[new_capacity];
          for (std::size_t i = 0; i < size; ++i) {
            expanded[i] = text[i];
          }
          delete[] text;
          text = expanded;
          capacity = new_capacity;
        }
        text[size] = symbol;
        ++size;
      }
      if (input.bad() || (input.fail() && !input.eof()) || (input.eof() && size == 0)) {
        throw std::runtime_error("Input error");
      }
      text[size] = '\0';
      return text;
    } catch (...) {
      delete[] text;
      throw;
    }
  }

  char* removeVowels(char* dest, const char* source) noexcept
  {
    std::size_t j = 0;
    for (std::size_t i = 0; source[i] != '\0'; ++i) {
      const unsigned char symbol = source[i];
      const int lower = std::tolower(symbol);
      if (lower != 'a' && lower != 'e' && lower != 'i' && lower != 'o' && lower != 'u') {
        dest[j] = source[i];
        ++j;
      }
    }
    dest[j] = '\0';
    return dest;
  }

  char* removeSpaces(char* dest, const char* source) noexcept
  {
    std::size_t j = 0;
    for (std::size_t i = 0; source[i] != '\0'; ++i) {
      if (source[i] != ' ' || (j != 0 && dest[j - 1] != ' ')) {
        dest[j] = source[i];
        ++j;
      }
    }
    if (j != 0 && dest[j - 1] == ' ') {
      --j;
    }
    dest[j] = '\0';
    return dest;
  }
}

int main()
{
  char* source = nullptr;
  char* result = nullptr;
  int code = 0;
  try {
    source = baranov::readLine(std::cin);
    std::size_t size = 0;
    while (source[size] != '\0') {
      ++size;
    }
    result = new char[size + 1];
    std::cout << baranov::removeVowels(result, source) << '\n';
    std::cout << baranov::removeSpaces(result, source) << '\n';
    if (!std::cout) {
      throw std::runtime_error("Output error");
    }
  } catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    code = 1;
  }
  delete[] result;
  delete[] source;
  return code;
}
