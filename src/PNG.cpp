//
// Created by Thomas Pegler on 30/12/2022.
//

#include "../include/PNG.h"

// -----------------------------------------------------------------------------
// RGB and RGBA pixels
// -----------------------------------------------------------------------------
void set_pixel_value(png::rgb_pixel_16 &pixel, char ch) {
  std::string s = std::bitset<8>(pixel.red / 257).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel.red = binaryInt * 257;
}

void set_pixel_value(png::rgb_pixel &pixel, char ch) {
  std::string s = std::bitset<8>(pixel.red).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel.red = binaryInt;
}

void set_pixel_value(png::rgba_pixel_16 &pixel, char ch) {
  std::string s = std::bitset<8>(pixel.red / 257).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel.red = binaryInt * 257;
}

void set_pixel_value(png::rgba_pixel &pixel, char ch) {
  std::string s = std::bitset<8>(pixel.red).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel.red = binaryInt;
}

// -----------------------------------------------------------------------------
// Greyscale pixels
// -----------------------------------------------------------------------------
void set_pixel_value(png::ga_pixel_16 &pixel, char ch) {
  std::string s = std::bitset<8>(pixel.value / 257).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel.value = binaryInt * 257;
}

void set_pixel_value(png::ga_pixel &pixel, char ch) {
  std::string s = std::bitset<8>(pixel.value).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel.value = binaryInt;
}

void set_pixel_value(png::gray_pixel_16 &pixel, char ch) {
  std::string s = std::bitset<8>(pixel / 257).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel = binaryInt * 257;
}

void set_pixel_value(png::gray_pixel &pixel, char ch) {
  std::string s = std::bitset<8>(pixel).to_string();
  s[7] = ch;
  std::bitset<8> b3(s);
  auto binaryInt = (b3.to_ulong());
  pixel = binaryInt;
}

// Get pixel values

// -----------------------------------------------------------------------------
// RGB and RGBA
// -----------------------------------------------------------------------------
std::string get_pixel_value(png::rgb_pixel_16 pixel) {
  return std::bitset<8>(pixel.red / 257).to_string();
}

std::string get_pixel_value(png::rgb_pixel pixel) {
  return std::bitset<8>(pixel.red).to_string();
}

std::string get_pixel_value(png::rgba_pixel_16 pixel) {
  return std::bitset<8>(pixel.red / 257).to_string();
}

std::string get_pixel_value(png::rgba_pixel pixel) {
  return std::bitset<8>(pixel.red).to_string();
}

// -----------------------------------------------------------------------------
// Greyscale pixels
// -----------------------------------------------------------------------------
std::string get_pixel_value(png::ga_pixel_16 pixel) {
  return std::bitset<8>(pixel.value / 257).to_string();
}

std::string get_pixel_value(png::ga_pixel pixel) {
  return std::bitset<8>(pixel.value).to_string();
}

std::string get_pixel_value(png::gray_pixel_16 pixel) {
  return std::bitset<8>(pixel / 257).to_string();
}

std::string get_pixel_value(png::gray_pixel pixel) {
  return std::bitset<8>(pixel).to_string();
}

// -----------------------------------------------------------------------------

template <typename PixelType>
void png_encode_process(const std::string &image, const std::string &outputFile,
                        const std::string &text, const double &ratio,
                        const int &bitDepth, const bool &greyscale) {
  png::image<PixelType> img(image);
  // char to work on
  char ch;
  // Counter for iterating over fullText
  int count{0};
  // to check if the whole message is encoded or not
  bool encoded{false};

  std::string binary_text;

  for (std::size_t j = 0; j < text.size(); ++j) {
    binary_text += std::bitset<8>(text.c_str()[j]).to_string();
  }

  png::uint_32 width{img.get_width()};
  png::uint_32 height{img.get_height()};

  auto block_rows = height / 16;
  auto block_cols = width / 16;
  auto total_blocks = std::floor(block_rows * block_cols);
  auto used_blocks = std::floor(total_blocks * ratio);

  // We'll iterate through blocks and want to keep a count of how many we have
  // left to encode into.
  double encoded_blocks = 0;
  int min_block_size = ceil(sqrt(binary_text.length()));
  auto ignored_x = width % min_block_size;
  auto ignored_y = height % min_block_size;

  for (int x = 0; x < height - (ignored_y - min_block_size);
       x += min_block_size) {
    for (int y = 0; y < width - (ignored_x - min_block_size);
         y += min_block_size) {

      // Loop through an block of size min_block_size * min_block_size
      for (int j = x; j < x + min_block_size; j++) {
        for (int k = y; k < y + min_block_size; k++) {
          // If we reach the final block, stop.
          if (k == width - (ignored_x + min_block_size) &&
                  j == height - (ignored_y + min_block_size) ||
              encoded_blocks >= used_blocks) {
            encoded = true;
            goto OUT;
          }

          if (count >= binary_text.length()) {
            count = 0;
          }

          ch = binary_text.at(count);

          // update the file with the changed pixel values
          set_pixel_value(img[j][k], ch);

          ++count;
        }
      }

      encoded_blocks++;
    }
  }
OUT:;

  // whole message was not encoded
  if (!encoded) {
    SPDLOG_ERROR("Message too big. Try with larger file.");
    exit(-1);
  }

  SPDLOG_INFO("Encoded {} blocks out of a total {}", encoded_blocks,
              total_blocks);

  img.write(outputFile);

  std::cout << "Wrote file to " << outputFile << std::endl;
}

template <typename PixelType>
std::string png_decode_process(const std::string &image, const int &bitDepth,
                               const bool &greyscale) {
  png::image<PixelType> img(image);

  int bit_count{0}, i{0}, j{0}, letters_found{0};
  bool decoded{false};
  bool cleared{false};
  bool start_found{false};
  png::uint_32 width{img.get_width()};
  png::uint_32 height{img.get_height()};

  auto available_rows = std::floor(width / 16);
  auto available_cols = std::floor(height / 16);

  // We'll iterate through blocks and want to keep a count of how many we have
  // left to encode into.
  auto remaining_blocks = available_cols * available_rows;
  int min_block_size = 16;
  auto ignored_x = width % min_block_size;
  auto ignored_y = height % min_block_size;

  // When looking for possible encoded blocks, we want to try and find
  // _complete_ blocks. So we'll search for blocks from a start X and Y
  // coordinate and check X + 16 and Y + 16.
  int block_start_x{0};
  int block_start_y{0};

  std::string decoded_string;
  std::string binary_text;

  /*
  To extract the message from the file, we will iterate through the pixels and
  extract the LSB of the pixel values (RGB) and this way we can get our message.

  Due to the fact that we're expecting cropping to have been performed, we start
  looking `min_block_size / 2` in from the edge of the image. The process will
  attempt to find the start by going one pixel at a time so combined with this
  start point, we handle the majority of cropping cases in the lowest amount of
  time while eliminating false positive starts as much as possible.

  In order to properly handle cropped images, we need to search for full encoded
  blocks. We do this by searching for the START_SEQUENCE , which should occupy
  the first 8 pixels, wrap around and then a further 8 pixels in a horizontal
  row, left-to-right. We then mark where the final pixel for this letter is in X
  and Y coordinates, remove 8 from the X coordinate (to the start of the bit
  array for that letter) and remove 1 from the Y to take us to the above row.
  This should be the exact starting location of the encoded block.

  From there we can attempt to find the points 16 pixels right and down in order
  to determine if this is a full encoded block that we can parse. If not, reset
  all variables and begin the search again.
  */
  for (i = 0; i < height - (min_block_size + 0); i++) {
    for (j = 0; j < width - (min_block_size + 0); j++) {
      if (i == height - (min_block_size + ignored_y)) {
        goto OUT;
      }

      if (decoded_string.length() > 3 && start_found) {
        if (!endsWith(decoded_string, constants::END_SEQUENCE) == 1) {
          letters_found = 0;
          bit_count = 0;
          start_found = false;
          j++;
          decoded_string.erase(decoded_string.begin(), decoded_string.end());
        } else {
          goto OUT;
        }
      }

      // Loop through a block of size min_block_size * min_block_size
      for (int k = i + 1; k < i + min_block_size + 1; k++) {
        for (int l = j + 1; l < j + min_block_size + 1; l++) {
          if (bit_count != 0 and bit_count % 8 == 0) {
            // Convert the binary representation to a long and then use this to
            // attempt to get an ascii char
            char letter = char(std::bitset<8>(binary_text).to_ulong());

            if (isprint(letter)) {
              // If this char is a printable character, append it to
              // decoded_string, clear the 8-bit binary string and reset the bit
              // count

              if (decoded_string.length() > 0 &&
                  decoded_string.length() <
                      constants::START_SEQUENCE.length() &&
                  letter != constants::START_SEQUENCE[0]) {
                // If we have found several START_SEQUENCE chars but not the
                // required amount and find another letter, we need to empty the
                // string and start again. The encoded sequence will always
                // start with the same START_SEQUENCE in order.
                decoded_string.erase(decoded_string.begin(),
                                     decoded_string.end());
              }

              if (decoded_string.length() <=
                  constants::START_SEQUENCE.length()) {
                if (letter == constants::START_SEQUENCE[0]) {
                  decoded_string.push_back(letter);
                  binary_text.clear();
                  bit_count = 0;

                  // We've found the full START_SEQUENCE. Now let's try to find
                  // a full encoded block of 16 x 16
                  if (decoded_string.length() == 3) {
                    block_start_x = l - 8;
                    block_start_y = k - 1;

                    if (block_start_y + 15 < height && block_start_x < width) {
                      cleared = true;
                    }

                    if (cleared) {
                      // Reset block to the expected start
                      l = j + min_block_size;
                      k = i + min_block_size;

                      j = block_start_x;
                      i = block_start_y;

                      cleared = false;
                      binary_text.clear();
                      bit_count = 0;
                      start_found = true;
                    }
                  }

                } else if (letter == constants::START_SEQUENCE[0] &&
                           start_found) {
                  binary_text.clear();
                  bit_count = 0;
                } else {
                  binary_text.erase(binary_text.begin());
                  bit_count -= 1;
                }
              }
            } else {
              // If the char is _not_ printable, remove the first bit from
              // binaryText and begin the loop again until a printable char is
              // found.
              binary_text.erase(binary_text.begin());
              bit_count -= 1;
            }
          }

          auto pixel = img[k][l];

          binary_text.push_back(get_pixel_value(pixel)[7]);

          bit_count++;
        }
      }

      binary_text.clear();
      decoded_string.clear();
      bit_count = 0;

      if (start_found) {
        SPDLOG_INFO("Start found");
        // Loop through an block of size min_block_size * min_block_size
        for (int k = block_start_y; k < block_start_y + min_block_size; k++) {
          for (int l = block_start_x; l < block_start_x + min_block_size; l++) {

            if (endsWith(decoded_string, constants::END_SEQUENCE) == 1) {
              // If END_SEQUENCE found but block not fully exhausted, we have
              // not found a complete block of data.
              if (k < (block_start_y + min_block_size) - 1) {
                k = block_start_y + min_block_size;
                decoded_string.clear();
                start_found = false;
                goto OUTINNER;
              } else {
                SPDLOG_INFO("Found END_SEQUENCE in {}", decoded_string.c_str());
                decoded = true;
                decoded_string.erase((decoded_string.length() -
                                      constants::END_SEQUENCE.length()),
                                     constants::END_SEQUENCE.length());
                decoded_string.erase(0, constants::START_SEQUENCE.length());
                goto OUT;
              }
            }

            auto pixel = img[k][l];

            binary_text.push_back(get_pixel_value(pixel)[7]);

            bit_count++;

            if (bit_count != 0 and bit_count % 8 == 0) {
              // Convert the binary representation to a long and then use this
              // to attempt to get an ascii char
              char letter = char(std::bitset<8>(binary_text).to_ulong());
              letters_found += 1;

              if (isprint(letter)) {
                // If this char is a printable character, append it to
                // decoded_string, clear the 8-bit binary string and reset the
                // bit count

                if (decoded_string.length() > 0 &&
                    decoded_string.length() <
                        constants::START_SEQUENCE.length() &&
                    letter != constants::START_SEQUENCE[0]) {
                  // If we have found several START_SEQUENCE chars but not the
                  // required amount and find another letter, we need to empty
                  // the string and start again. The encoded sequence will
                  // always start with the same START_SEQUENCE in order.
                  decoded_string.erase(decoded_string.begin(),
                                       decoded_string.end());
                }

                decoded_string.push_back(letter);
                binary_text.clear();
                bit_count = 0;
              } else {
                // If the char is _not_ printable, remove the first bit from
                // binaryText and begin the loop again until a printable char is
                // found.
                binary_text.erase(binary_text.begin());
                bit_count -= 1;
              }
            }
          }
        }
      } else {
        j += 1;
      }

    OUTINNER:;
    }
  }

OUT:;

  // Check for extra START_SEQUENCE and END_SEQUENCE characters that could be
  // left over after a cropped image is scanned
  for (int index = 0; index < decoded_string.length(); index++) {
    if (decoded_string[index] == constants::START_SEQUENCE[0] ||
        decoded_string[index] == constants::END_SEQUENCE[0]) {
      decoded_string.erase(decoded_string.begin() + index,
                           decoded_string.begin() + index + 1);
      index -= 1;
    }
  }

  return decoded_string;
};

/**
 * @brief Encode given data into the provided PNG file.
 *
 * In order to best preserve the encoded data it should be split across as many
 * chunks (X by Y blocks) as possible. This can be best achieved by finding the
 * square root of the length of the data to be encoded and using that as the
 * width and height of the encoding block. e.g. The encoding data is binary
 * string of 256 characters, this would mean we need blocks of 16x16 pixels to
 * store this entire sequence in one block at a time.
 *
 * In order to better facilitate these blocks we figure out the maximum number
 * of blocks that can fit in a grid within the image and ignore the extra rows
 * and columns. For the above example, if the image were 1000x1000, this would
 * mean we can store 62x62 blocks and are ignoring 8 columns and 8 rows.
 *
 * @param image
 * @param outputFile
 * @param text
 * @return std::string
 */
std::string png_encode(const std::string &image, const std::string &outputFile,
                       const std::string &text, const double &ratio,
                       const int &channels, const int &bitDepth) {
  std::string output = outputFile;
  try {
    if (channels == 4) {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as rgba_pixel_16");
        png_encode_process<png::rgba_pixel_16>(image, outputFile, text, ratio,
                                               bitDepth, false);
      } else if (bitDepth == 8) {
        SPDLOG_INFO("Processing as rgba_pixel");
        png_encode_process<png::rgba_pixel>(image, outputFile, text, ratio,
                                            bitDepth, false);
      }
    } else if (channels == 3) {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as rgb_pixel_16");
        png_encode_process<png::rgb_pixel_16>(image, outputFile, text, ratio,
                                              bitDepth, false);
      } else if (bitDepth == 8) {
        SPDLOG_INFO("Processing as rgb_pixel");
        png_encode_process<png::rgb_pixel>(image, outputFile, text, ratio,
                                           bitDepth, false);
      }
    } else if (channels == 2) {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as ga_pixel_16");
        png_encode_process<png::ga_pixel_16>(image, outputFile, text, ratio,
                                             bitDepth, true);
      } else if (bitDepth == 8) {
        SPDLOG_INFO("Processing as ga_pixel");
        png_encode_process<png::ga_pixel>(image, outputFile, text, ratio,
                                          bitDepth, true);
      }
    } else {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as gray_pixel_16");
        png_encode_process<png::gray_pixel_16>(image, outputFile, text, ratio,
                                               bitDepth, true);
      } else {
        SPDLOG_INFO("Processing as gray_pixel");
        png_encode_process<png::gray_pixel>(image, outputFile, text, ratio,
                                            bitDepth, true);
      }
    }
  } catch (const std::exception &e) {
    SPDLOG_ERROR("Failed to encode due to {}", e.what());
    output = "FAILED";
  }

  std::cout << "Finished processing PNG" << std::endl;

  return output;
};

/**
 * @brief Decode hidden data from given PNG file.
 *
 * @param image
 * @return std::string
 */
std::string png_decode(const std::string &image, const int &channels,
                       const int &bitDepth) {

  std::string output = "FAILED";

  try {
    if (channels == 4) {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as rgba_pixel_16");
        output = png_decode_process<png::rgba_pixel_16>(image, bitDepth, false);
      } else if (bitDepth == 8) {
        SPDLOG_INFO("Processing as rgba_pixel");
        output = png_decode_process<png::rgba_pixel>(image, bitDepth, false);
      }
    } else if (channels == 3) {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as rgb_pixel_16");
        output = png_decode_process<png::rgb_pixel_16>(image, bitDepth, false);
      } else if (bitDepth == 8) {
        SPDLOG_INFO("Processing as rgb_pixel");
        output = png_decode_process<png::rgb_pixel>(image, bitDepth, false);
      }
    } else if (channels == 2) {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as ga_pixel_16");
        output = png_decode_process<png::ga_pixel_16>(image, bitDepth, true);
      } else if (bitDepth == 8) {
        SPDLOG_INFO("Processing as ga_pixel");
        output = png_decode_process<png::ga_pixel>(image, bitDepth, true);
      }
    } else {
      if (bitDepth == 16) {
        SPDLOG_INFO("Processing as gray_pixel_16");
        output = png_decode_process<png::gray_pixel_16>(image, bitDepth, true);
      } else {
        SPDLOG_INFO("Processing as gray_pixel");
        output = png_decode_process<png::gray_pixel>(image, bitDepth, true);
      }
    }
  } catch (const std::exception &e) {
    SPDLOG_ERROR("Failed to encode due to {}", e.what());
  }

  return output;
};
