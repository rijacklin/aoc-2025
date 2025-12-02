// Advent of Code: Day 1
// Author: Richard Jacklin
// Date: 12-01-25

/*
 * NOTES
 * ===
 * This is clearly a modulo math problem.
 *
 * DIAL VALUES: 0-99
 *
 * Equation: END = (START +/- DISTANCE) % 100, where:
 *  Distance L = -
 *  Distance R = +
 *
 * Example: Dial at 5, then turn distance L10:
 *  End = (5 - 10) % 100
 *  95 = (5 - 10) % 100
 *  Therefore, END is 95
 */

#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

#define START_POSITION 50

int calcEndPosition(int startPosition, char direction, int distance);
int calcClicks(int startPosition, char direction, int distance);

int main() {
  // open file for reading
  std::ifstream file("src/input.txt");

  // error handling: exit gracefully if file not open
  if (!file.is_open()) {
    std::cerr << "ERROR: File not opened." << std::endl;
  }

  // initialize empty string to hold file line buffer
  std::string line;

  // hold dial starting and ending positions
  int start = START_POSITION;
  int end = 0;

  // holds value of actual password
  int actualPassword = 0;

  // holds password for CLICK (0x434C49434B) method
  int clickPassword = 0;

  // read each line of file
  while (std::getline(file, line)) {
    // create a string buffer from the line in the file
    std::stringstream ss(line);

    // initialize character and integer for destructuring rotation from buffer
    char direction;
    int distance;

    // initialize wrap around count
    int wrapAround = 0;

    // if we can succesfully parse a direction and a distance from the buffer
    if (ss >> direction >> distance) {
      // calculate new end position for dial
      end = calcEndPosition(start, direction, distance);

      // increment actual password when dial is at 0
      if (end == 0) {
        actualPassword++;
      }

      // calculate how many times dial "wraps around" (crosses 0 or ends at 0)
      wrapAround = calcClicks(start, direction, distance);
      clickPassword += wrapAround;

      // update start position of dial with new end position
      start = end;
    }
  }

  // close file after reading
  file.close();

  // print actual password to console
  std::cout << "ACTUAL_PASSWORD = " << actualPassword << std::endl;

  // print the "CLICK (0x434C49434B)" password
  std::cout << "CLICK_PASSWORD = " << clickPassword << std::endl;

  return 0;
}

// Calculate the end position of the dial
int calcEndPosition(int startPosition, char direction, int distance) {
  if (direction == 'L') {
    return (startPosition - distance) % 100;
  }
  return (startPosition + distance) % 100;
}

// Calculate the number of "clicks" (when the dial crosses or ends at 0)
int calcClicks(int startPosition, char direction, int distance) {
  if (direction == 'R') {
    // calculate the end position (going right)
    int end = startPosition + distance;

    // Count multiples of 100 reached in traversing around dial
    return (int)(std::floor(end / 100.0) - std::floor(startPosition / 100.0));
  } else {
    // calculate the end position (going left)
    int end = startPosition - distance;

    // Count multiples of 100 reached in traversing around dial (subtract 1 for
    // inclusive range)
    return (int)(std::floor((startPosition - 1) / 100.0) -
                 std::floor((end - 1) / 100.0));
  }
}
