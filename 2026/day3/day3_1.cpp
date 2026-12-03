#include <endian.h>
#include <fstream>
#include <iostream>
#include <vector>

std::vector<std::vector<char>> parseInput(const std::string &filePath) {
  std::ifstream input(filePath);
  std::vector<std::vector<char>> values;
  std::string line;
  while (std::getline(input, line)) {
    values.push_back(std::vector<char>(line.begin(), line.end()));
  }
  return values;
}

void printMap(const std::vector<std::vector<char>> &vec) {
  for (const auto &i : vec) {
    for (const auto &j : i) {
      std::cout << j << " ";
    }
    std::cout << std::endl;
  }
}

int main() {
  std::vector<std::vector<char>> forest = parseInput("./input.txt");
  // printMap(forest);
  int len = forest.size();

  int count = 0;
  for (int offset = 1; offset < len; ++offset) {
    for (int row = 0; row < len - offset; ++row) {
      for (int tree = 0; tree < len - offset; ++tree) {
        if (forest[row][tree] == '#' &&                // a
            forest[row][tree + offset] == '#' &&       // b
            forest[row + offset][tree] == '#' &&       // c
            forest[row + offset][tree + offset] == '#' // d
        ) {
          count++;
        }
      }
    }
  }

  std::cout << count << std::endl;

  return 0;
}
