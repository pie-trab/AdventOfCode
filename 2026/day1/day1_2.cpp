#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>

std::vector<int> parseInput(const std::string &filePath) {
  std::ifstream input(filePath);
  std::vector<int> values;
  std::string line;
  while (std::getline(input, line)) {
    values.push_back(stoi(line));
  }

  return values;
}

void printVector(const std::vector<int> vector){
    for(const auto i : vector){
        std::cout << i << std::endl;
    }
}

int main() {
  std::vector<int> IDs = parseInput("./input.txt");

  int max_value = *std::max_element(IDs.begin(), IDs.end());
  std::vector<int> counters(max_value + 1);
  std::fill(counters.begin(), counters.end(), 0);
  
  for (const int &ID : IDs) {
    counters[ID]++;
  }

  std::replace(counters.begin(), counters.end(), 0, 1000);   
  
  int result = 1;
  for (auto i = 0; i < 3; ++i) {
    result *= std::distance(counters.begin(),
                            std::min_element(counters.begin(), counters.end()));
    *std::min_element(counters.begin(), counters.end()) = 1000;
  }
  
  std::cout << result << std::endl;
  return 0;
}