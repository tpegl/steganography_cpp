//
// Created by countzero on 28/11/2020.
//

#ifndef STEGANOGRAPHY_CPPSTEGANOGRAPHY_H
#define STEGANOGRAPHY_CPPSTEGANOGRAPHY_H

#include <execinfo.h>
#include <signal.h>
#include <unistd.h>

#include <iostream>
#include <fstream>
#include <cmath>
#include <filesystem>
#include <chrono>
#include <bitset>
#include <cstdlib>
#include <stdexcept>
#include <vector>
#include <string>

#include "../deps/png++/png.hpp"
#include "PSD.h"
#include "PNG.h"
#include "JPEG.h"
#include "PDF.h"
#include "MOV.h"

typedef unsigned char BYTE;

// The encoding process
std::string encode(std::string file, std::string text, std::string output, double ratio, int bitDepth, int channels);
std::string decode(std::string file, int bitDepth, int channels);

#endif //STEGANOGRAPHY_STEGANOGRAPHY_H
