#ifndef STEGANOGRAPHY_CPPJPEG_H
#define STEGANOGRAPHY_CPPJPEG_H

#ifndef NUM
#define NUM 8
#endif

#include <cmath>
#include <bitset>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <csetjmp>
#include <fcntl.h>
#include <cstdio>
#include <sstream>
#include <string>
#include <unistd.h>
#include <sys/stat.h>

#include "constants.h"

std::string jpeg_encode(const std::string& image, const std::string& outputFile, const std::string& text);
std::string jpeg_decode(const std::string& image);

#endif //STEGANOGRAPHY_JPEG_H
