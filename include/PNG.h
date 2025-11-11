//
// Created by Thomas Pegler on 30/12/2022.
//

#ifndef STEGANOGRAPHY_CPPCPP_INCLUDE_PNG_H_
#define STEGANOGRAPHY_CPPCPP_INCLUDE_PNG_H_

#include <string>
#include <fstream>
#include <vector>
#include <cmath>

#include "../deps/png++/png.hpp"
#include "constants.h"
#include "helpers.h"


std::string png_encode(
  const std::string& filename,
  const std::string& outputFile,
  const std::string& text,
  const double& ratio,
  const int& channels,
  const int& bitDepth
);
std::string png_decode(const std::string& image, const int& channels, const int& bitDepth);
void png_encode_process(
  const std::string& image,
  const std::string& outputFile,
  const std::string& text,
  const double& ratio,
  const int& bitDepth,
  const bool& greyscale
);
std::string png_decode_process(
  const std::string& image,
  const bool& alpha,
  const int& bitDepth,
  const bool& greyscale
);

#endif //STEGANOGRAPHY_CPP_INCLUDE_PNG_H_
