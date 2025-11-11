#ifndef STEGANOGRAPHY_CPPHELPERS_H
#define STEGANOGRAPHY_CPPHELPERS_H

#pragma once

#include <algorithm>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <map>
#include <unordered_map>
#include <utility>
#include <vector>

#include <spdlog/spdlog.h>
#include "constants.h"

/**
 * Attempts to open any file as a stream in binary mode and loads it into a vector containing unsigned chars.
 * @param {std::allocator<char>>&} filename
 * @return
 */
static std::vector<constants::BYTE> binaryFileToVector(
    const std::basic_string<char, std::char_traits<char>, std::allocator<char>>& filename) {
  // open the file:
  std::streampos size = 0;

  std::ifstream file(filename, std::ios::binary);

  // Stop eating new lines in binary mode!!!
  file.unsetf(std::ios::skipws);

  file.seekg(0, std::ios::end);
  size = file.tellg();
  file.seekg(0, std::ios::beg);

  if (!file.is_open()) {
    throw std::invalid_argument("Could not process. File is empty.");
  }

  std::vector<constants::BYTE> inputBuffer;
  inputBuffer.reserve(size);

  inputBuffer.insert(inputBuffer.begin(),
                     std::istream_iterator<constants::BYTE>(file),
                     std::istream_iterator<constants::BYTE>());

  return inputBuffer;
}

static void byteToBinary(const constants::BYTE& str, int binary[8]) {
  for(int n = 0; n < 8; n++)
    binary[7-n] = (str >> n) & 1;

}

static bool endsWith(std::string_view str, std::string_view suffix) {
  return str.size() >= suffix.size() && 0 == str.compare(str.size() - suffix.size(), suffix.size(), suffix);
}

static bool startsWith( std::string_view str, std::string_view prefix ) {
  return str.size() >= prefix.size() && 0 == str.compare(0, prefix.size(), prefix);
}

#endif //STEGANOGRAPHY_HELPERS_H
