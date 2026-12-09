#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>

namespace baranov {
  const int argument_error = 1;
  const int processing_error = 2;
  const std::size_t fixed_capacity = 10000;
  const char fixed_mode = '1';
  const char dynamic_mode = '2';

  bool isLocalMax(const int* matrix, std::size_t cols, std::size_t row, std::size_t col)
  {
    const std::size_t pos = row * cols + col;
    const int value = matrix[pos];
    return (value > matrix[pos - cols - 1]) && (value > matrix[pos - cols]) && (value > matrix[pos - cols + 1])
        && (value > matrix[pos - 1]) && (value > matrix[pos + 1]) && (value > matrix[pos + cols - 1])
        && (value > matrix[pos + cols]) && (value > matrix[pos + cols + 1]);
  }

  std::size_t countLocalMax(const int* matrix, std::size_t rows, std::size_t cols)
  {
    std::size_t count = 0;
    for (std::size_t row = 1; row + 1 < rows; ++row) {
      for (std::size_t col = 1; col + 1 < cols; ++col) {
        if (isLocalMax(matrix, cols, row, col)) {
          ++count;
        }
      }
    }
    return count;
  }

  long long diagonalSum(const int* matrix, std::size_t rows, std::size_t cols, std::size_t row, std::size_t col)
  {
    long long sum = 0;
    while ((row < rows) && (col < cols)) {
      sum += matrix[row * cols + col];
      ++row;
      ++col;
    }
    return sum;
  }

  long long findMaxDiagonalSum(const int* matrix, std::size_t rows, std::size_t cols)
  {
    if (rows * cols <= 1) {
      return 0;
    }
    long long maximum = std::numeric_limits< long long >::lowest();
    for (std::size_t row = 1; row < rows; ++row) {
      const long long sum = diagonalSum(matrix, rows, cols, row, 0);
      if (sum > maximum) {
        maximum = sum;
      }
    }
    for (std::size_t col = 1; col < cols; ++col) {
      const long long sum = diagonalSum(matrix, rows, cols, 0, col);
      if (sum > maximum) {
        maximum = sum;
      }
    }
    return maximum;
  }

  int process(std::ifstream& input, const char* filename, int* matrix, std::size_t rows, std::size_t cols)
  {
    for (std::size_t i = 0; i < rows * cols; ++i) {
      if (!(input >> matrix[i])) {
        return processing_error;
      }
    }
    input >> std::ws;
    if (!input.eof() || input.bad()) {
      return processing_error;
    }
    input.close();
    std::ofstream output(filename);
    if (!output) {
      return argument_error;
    }
    if (rows * cols == 0) {
      output << "0 0\n";
    } else {
      output << countLocalMax(matrix, rows, cols) << '\n';
    }
    output << findMaxDiagonalSum(matrix, rows, cols) << '\n';
    output.close();
    return output ? 0 : processing_error;
  }

  int processFixed(std::ifstream& input, const char* filename, std::size_t rows, std::size_t cols)
  {
    int matrix[fixed_capacity];
    return process(input, filename, matrix, rows, cols);
  }
}

int main(int argc, char** argv)
{
  const int expected_arguments = 4;
  if ((argc != expected_arguments) || ((argv[1][0] != baranov::fixed_mode) && (argv[1][0] != baranov::dynamic_mode))
      || (argv[1][1] != '\0')) {
    std::cerr << "Usage: lab 1|2 input output\n";
    return baranov::argument_error;
  }
  std::ifstream input(argv[2]);
  if (!input) {
    std::cerr << "Cannot open input file\n";
    return baranov::argument_error;
  }
  int rows_input = 0;
  int cols_input = 0;
  if (!(input >> rows_input >> cols_input) || (rows_input < 0) || (cols_input < 0)
      || ((rows_input == 0) != (cols_input == 0))) {
    std::cerr << "Invalid matrix dimensions\n";
    return baranov::processing_error;
  }
  const std::size_t rows = rows_input;
  const std::size_t cols = cols_input;
  const std::size_t limit = std::numeric_limits< std::size_t >::max() / sizeof(int);
  if ((rows != 0) && (cols > limit / rows)) {
    std::cerr << "Matrix is too large\n";
    return baranov::processing_error;
  }
  if ((argv[1][0] == baranov::fixed_mode) && (rows * cols > baranov::fixed_capacity)) {
    std::cerr << "Fixed array is too small\n";
    return baranov::processing_error;
  }
  int* matrix = nullptr;
  int result = 0;
  try {
    if (argv[1][0] == baranov::fixed_mode) {
      result = baranov::processFixed(input, argv[3], rows, cols);
    } else {
      matrix = new int[rows * cols];
      result = baranov::process(input, argv[3], matrix, rows, cols);
    }
  } catch (...) {
    delete[] matrix;
    std::cerr << "Cannot process matrix\n";
    return baranov::processing_error;
  }
  delete[] matrix;
  if (result != 0) {
    std::cerr << "Cannot read matrix or write result\n";
  }
  return result;
}
