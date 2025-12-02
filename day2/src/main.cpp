// Advent of Code: Day 2
// Author: Richard Jacklin
// Date: 12-02-25

#include <fstream>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

std::vector<long long> getRange(long long start, long long end);
bool isRepeating(long long num);
bool isRepeatingPART2(long long num);

int main() {
  // open file for reading
  std::ifstream file("src/input.txt");

  // error handling: exit gracefully if file not open
  if (!file.is_open()) {
    std::cerr << "ERROR: File not opened." << std::endl;
  }

  // initialize empty string to hold file line buffer
  std::string buffer;

  // initialize empty vector to store invalid ids
  std::vector<long long> invalidIds;

  // read each line of file
  while (std::getline(file, buffer, ',')) {
    // create a string buffer from the line in the file
    std::stringstream segment(buffer);

    // initialize strings to hold destructured ID segments from buffer
    std::string first;
    std::string last;

    if (std::getline(segment, first, '-')) {
      // read rest of segment into last string
      std::getline(segment, last);

      // get the (inclusive) range of numbers in the ID
      std::vector<long long> numbers =
          getRange(std::stoll(first), std::stoll(last));

      // iterate over the values in the range and store only the invalid IDs
      for (const long long &num : numbers) {
        if (isRepeatingPART2(num)) {
          invalidIds.push_back(num);
        }
      }
    }
  }

  // close file after reading
  file.close();

  // get the sum of the invali IDs and print to console
  long long sum = std::accumulate(invalidIds.begin(), invalidIds.end(), 0LL);
  std::cout << "Invalid sum = " << sum << std::endl;

  return 0;
}

// get the (inclusive) range of ids
std::vector<long long> getRange(long long start, long long end) {
  // calculate the (inclusive) size of the needed range
  size_t size = end - start + 1;

  // create a vector of the needed range size
  std::vector<long long> vec(size);

  // fill the vector with the values in the ranage
  std::iota(vec.begin(), vec.end(), start);

  return vec;
}

// part 1 of problem
bool isRepeating(long long num) {
  // convert number back to string and get its length (number of digits)
  std::string s = std::to_string(num);
  int length = s.length();

  // factor in odd length
  if (length % 2 != 0) {
    return false;
  }

  // calculate half (middle) of number
  int half = length / 2;

  // Compare first half vs second half
  std::string part1 = s.substr(0, half);
  std::string part2 = s.substr(half);

  // if halfs are equal, ID is invalid
  return part1 == part2;
}

// part 2 of problem
bool isRepeatingPART2(long long num) {
  // convert number back to string and get its length (number of digits)
  std::string s = std::to_string(num);
  int len = s.length();

  // Try every possible pattern length
  for (int i = 1; i <= len / 2; ++i) {
    // A valid pattern length must divide the total length evenly.
    if (len % i != 0) {
      continue;
    }

    bool matchesPattern = true;

    // Check if the string repeats
    for (int j = i; j < len; ++j) {
      if (s[j] != s[j - i]) {
        matchesPattern = false;
        break;
      }
    }

    // If an ID matches the pattern, the ID is invalid
    if (matchesPattern) {
      return true;
    }
  }

  return false;
}
