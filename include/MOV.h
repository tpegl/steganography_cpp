//
// Created by Thomas Pegler on 03/01/2023.
//

#ifndef STEGANOGRAPHY_CPPCPP_INCLUDE_MOV_H_
#define STEGANOGRAPHY_CPPCPP_INCLUDE_MOV_H_

#include <string>

#include "constants.h"
#include "helpers.h"

std::string mov_encode(std::string file, std::string output, const std::string& text);
std::string mov_decode(std::string file);

#endif //STEGANOGRAPHY_CPP_INCLUDE_MOV_H_
