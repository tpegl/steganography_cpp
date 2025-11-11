//
// Created by Thomas Pegler on 04/06/2021.
//

#ifndef STEGANOGRAPHY_CPPPSD_H
#define STEGANOGRAPHY_CPPPSD_H

#include <algorithm>
#include <cmath>
#include <bitset>
#include <cstdlib>
#include <stdexcept>
#include <iterator>
#include <fstream>
#include <limits>
#include <iostream>
#include <sstream>
#include <vector>

#include "constants.h"

// Encode/Decode processes
std::string psd_decode(const char *inputFile);
std::string psd_encode(const char *inputFile, std::string outputFile, std::vector<char> data);
void encodeStream(std::vector<constants::BYTE> &data, bool initial);
std::string decodeStream(std::vector<constants::BYTE> &data, bool initial);

#endif //STEGANOGRAPHY_PSD_H
