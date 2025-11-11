//
// Created by Thomas Pegler on 23/08/2021.
//

#ifndef STEGANOGRAPHY_CPPPDF_H
#define STEGANOGRAPHY_CPPPDF_H

#include <cmath>
#include <bitset>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <iterator>
#include <iostream>
#include <vector>
#include <spdlog/spdlog.h>

#include "helpers.h"
#include "constants.h"

std::string pdf_encode(const char *input_file, const char *output_file, std::vector<char> data);
std::string pdf_decode(const char *input_file);

#endif //STEGANOGRAPHY_PDF_H
