//
// Created by Thomas Pegler on 04/06/2021.
//
#include "../include/PSD.h"
#include "../include/helpers.h"

#include <algorithm>
#include <utility>
#include <iostream>

std::string psd_decode(const char *inputFile) {
  int i = 0, j = 0;
  bool decoded = false;

  std::streampos size;

  std::ifstream inputImageData(inputFile, std::ios::binary);

  // Stop eating new lines in binary mode!!!
  inputImageData.unsetf(std::ios::skipws);

  inputImageData.seekg(0, std::ios::end);
  size = inputImageData.tellg();
  inputImageData.seekg(0, std::ios::beg);

  std::vector<constants::BYTE> inputBuffer, outputData;
  inputBuffer.reserve(size);

  inputBuffer.insert(inputBuffer.begin(),
                     std::istream_iterator<constants::BYTE>(inputImageData),
                     std::istream_iterator<constants::BYTE>());

  if (!inputBuffer.empty()) {

    /* verify valid PSD header */
    if (inputBuffer[i] == 0x38 && inputBuffer[i + 1] == 0x42 && inputBuffer[i + 2] == 0x50 &&
        inputBuffer[i + 3] == 0x53 && inputBuffer[i + 4] == 0x00) {

      i += 4;

      if (inputBuffer[i] == 0x00 && inputBuffer[i + 1] == 0x01) {
        SPDLOG_INFO("Image type was PSD");
      } else if (inputBuffer[i] == 0x00 && inputBuffer[i + 1] == 0x02) {
        SPDLOG_INFO("Image type was PSB");
      } else {
        SPDLOG_ERROR("File was not a PSD/PSB");
        return "ERROR: File was not a PSD/PSB";
      }

      while (i < size) {

        /* Check for null terminated 8BIM */
        if (inputBuffer[i] == 0x38) {
          std::cout << "i = " << i << std::endl;
        }

        if (inputBuffer[i] == 0x38 && inputBuffer[i + 1] == 0x42 && inputBuffer[i + 2] == 0x49 &&
            inputBuffer[i + 3] == 0x4D && inputBuffer[i + 4] == 0x03 && inputBuffer[i + 5] == 0xFC) {
          SPDLOG_INFO("Found Image Resource Block Marker.");

          while (i < size) {

            if (inputBuffer[i] == 0xFF && inputBuffer[i + 1] == 0xEF) {
              SPDLOG_INFO("FOUND ENCODED MARKER");
              i++;
            } else if (inputBuffer[i] == constants::START_SEQUENCE[0]) {
              while (j < size) {

                std::string checkString(outputData.begin(), outputData.end());

                if (endsWith(checkString, constants::END_SEQUENCE) == 1) {
                  SPDLOG_INFO("SUCCESS: Found a string");
                  decoded = true;
                  goto OUT;
                } else {
                  outputData.push_back(inputBuffer[i + j]);
                }

                j++;
              }
            }

            i++;
          }
        } else {
          i++;
        }
      }
    } else {
      throw std::invalid_argument("Image provided was not a valid JPEG image");
    }
  } else {
    throw std::invalid_argument("Could no read image correctly. Vector is empty.");
  }

  OUT:;

  inputImageData.close();

  if (decoded) {
    std::string decodedString(outputData.begin(), outputData.end());

    decodedString.erase((decodedString.length() - constants::END_SEQUENCE.length()), constants::END_SEQUENCE.length());
    if ( startsWith(decodedString, constants::START_SEQUENCE) ) {
      decodedString.erase(0, constants::START_SEQUENCE.length());
    }

    return decodedString;
  } else {
    return "COULD NOT DECODE A STRING FROM THE SUPPLIED IMAGE";
  }
}

std::string psd_encode(const char *inputFile, std::string outputFile, std::vector<char> data) {
  int i = 0, j;

  std::streampos size;
  size_t dataSize = data.size();

  std::ifstream inputImageData(inputFile, std::ios::binary);

  // Stop eating new lines in binary mode!!!
  inputImageData.unsetf(std::ios::skipws);

  inputImageData.seekg(0, std::ios::end);
  size = inputImageData.tellg();
  inputImageData.seekg(0, std::ios::beg);

  std::vector<constants::BYTE> inputBuffer;
  inputBuffer.reserve(size);

  inputBuffer.insert(inputBuffer.begin(),
                     std::istream_iterator<constants::BYTE>(inputImageData),
                     std::istream_iterator<constants::BYTE>());

  if (!inputBuffer.empty()) {

    /* Verify valid PSD/PSB file */
    if (inputBuffer[i] == 0x38 && inputBuffer[i + 1] == 0x42 && inputBuffer[i + 2] == 0x50 &&
        inputBuffer[i + 3] == 0x53) {

      i += 4;

      /*
       * Check for file type - 00 01 for PSD and 00 02 for PSB.
       *
       * Doesn't really affect the reading and/or writing but is useful to know as PSB files
       * can be much larger which will be useful for when these files are streamed instead.
       *
       * */
      if (inputBuffer[i] == 0x00 && inputBuffer[i + 1] == 0x01) {
        std::cout << "i = " << i << std::endl;
        SPDLOG_INFO("Image type was PSD");
      } else if (inputBuffer[i] == 0x00 && inputBuffer[i + 1] == 0x02) {
        std::cout << "i = " << i << std::endl;
        SPDLOG_INFO("Image type was PSB");
      } else {
        SPDLOG_ERROR("File was not a PSD/PSB");
        outputFile = "ERROR: File was not a PSD/PSB";
        return outputFile;
      }

      bool found_equal = false;

      while (i <= inputBuffer.size()) {
        /**
         * We're looking for a few specific spots within the PSD here. <?packet as this is the start of the XMP
         * data and then <rdf:Description as this is where we'll put out custom namespace _and_ the data
         */
        auto packet_itr = std::search(inputBuffer.begin(), inputBuffer.end(),
                                      constants::PACKET.begin(), constants::PACKET.end());
        auto desc_itr = std::search(inputBuffer.begin(), inputBuffer.end(),
                                    constants::DESCRIPTION.begin(), constants::DESCRIPTION.end());

        if (packet_itr != inputBuffer.end()) {
          i += int(packet_itr - inputBuffer.begin());
        }

        if (desc_itr != inputBuffer.end()) {
          i += int(desc_itr - inputBuffer.begin());
        }

        if (!found_equal && inputBuffer[i] == 0x22) {
          found_equal = true;
        } else {

          for (j = 0; j < constants::PSD_PADDING.size(); j++) {
            inputBuffer.push_back(constants::PSD_PADDING[j]);
          }

          for (j = 0; j < constants::PREFIX.size(); j++) {
            inputBuffer.push_back(constants::PREFIX[j]);
          }
        }
        i++;
      }

    } else {
      throw std::invalid_argument("Image provided was not a valid PSD/PDB image");
    }
  } else {
    throw std::invalid_argument("Could no read image correctly. Vector is empty.");
  }

  std::stringstream ss;
  ss << std::hex << dataSize;

  const unsigned char preSeg[12] = {0x38, 0x42, 0x49, 0x4D, 0x03, 0xFC, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12};

  std::cout << "preSeg = ";
  for (const auto &seg : preSeg) {
    std::cout << seg;
    inputBuffer.push_back(seg);
  }
  std::cout << std::endl;

  for (j = 0; j < dataSize; j++) {
    inputBuffer.push_back(data[j]);
  }

  std::ofstream outputImageData(outputFile, std::ios::binary);
  outputImageData.write(reinterpret_cast<const char *>(inputBuffer.data()), inputBuffer.size());
  outputImageData.close();

  inputImageData.close();

  return outputFile;
}
