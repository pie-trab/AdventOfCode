#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <unordered_map>
#include <vector>

std::vector<char> parseInput(const std::string &filePath) {
  std::ifstream input(filePath);
  std::vector<char> values;
  char ch;
  while (input.get(ch)) {
    values.push_back(ch);
  }
  return values;
}

void printVector(const std::vector<char> &vec) {
  for (const auto &i : vec) {
    std::cout << i << " ";
  }
  std::cout << std::endl;
}

std::vector<char> reorderSeq(const std::vector<char> &vec) { return vec; }

int main() {
  std::vector<char> instruction = parseInput("./sample.txt");
  int count_moves = 0;
  int position = 0;
  std::map<char, int> char_pos{{'r', 0}, {'o', 1}, {'y', 2},
                               {'g', 3}, {'b', 4}, {'v', 5}};
  int seq_length = char_pos.size();  
  std::unordered_map<char, int> frequency;

  for (const char c : instruction){
      frequency[c]++;
  }

  std::vector<char> new_instructions(frequency['r'], 'r');
  new_instructions.insert(new_instructions.end(), frequency['v'], 'v');
  new_instructions.insert(new_instructions.end(), frequency['b'], 'b');
  new_instructions.insert(new_instructions.end(), frequency['g'], 'g');
  new_instructions.insert(new_instructions.end(), frequency['y'], 'y');
  new_instructions.insert(new_instructions.end(), frequency['o'], 'o');

  instruction = new_instructions;
  
  for (const char &i : instruction) {
    if (i != 'r' && i != 'o' && i != 'y' && i != 'g' && i != 'b' && i != 'v') {
      break;
    }
    if (position == char_pos[i]) {
      count_moves += seq_length;
    } else {
      count_moves += (char_pos[i] - position + 6) % 6;
    }
    position = char_pos[i];
  }
  std::cout << count_moves << std::endl;
  return 0;
}
