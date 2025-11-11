#include "../include/JPEG.h"
#include <spdlog/spdlog.h>
#include "../include/helpers.h"

#include <bitset>
#include <cmath>
#include <iostream> // std::cout
#include <utility>
#include <vector>   // std::vector
#include <type_traits>

#ifndef NUM
#define NUM 8
#endif

#ifndef PI
#define PI 3.1415926
#endif

/*
 * ---------------------------
 * Maintainer: Thomas Pegler
 * Current version: 1.0
 * ---------------------------
 * The below is incredibly verbose as of version 1.0.
 * I realise that I could just use the libjpeg-turbo library and handle some of this work but I want to get a better
 * understanding of the processes that I require and learn to optimise them as I go. I might not need the entire
 * suite of tools from libjpeg-turbo and I might require different steps be available later on. I'm not sure of the
 * best implementation of JPEG steganography.
 */

int around(double a)
{
    if(a >= 0)
    {
        return int(a+0.5);
    }
    else
    {
        return int(a-0.5);
    }

}

/**
 * Takes a filepath to a JPEG and encodes the supplied text into the data using LSB Steganography on the Huffman tables
 * then saves the data into a file at the supplied filepath.
 *
 * @param image - The filepath to the image that will be encoded
 * @param outputFile - The filepath where the encoded image will be created
 * @param text - The encrypted text that will be encoded into the image
 *
 * @return The filepath to the output image if successful
 */
std::string jpeg_encode(const std::string& image, const std::string& outputFile, const std::string &text) {
  std::vector<constants::BYTE> buffer { binaryFileToVector(image) };

  SPDLOG_INFO("Started JPEG processing on file: {}", image.c_str());

  uint32_t i { 0 }, j { 0 }, k { 0 };
  uint32_t dataSize { 0 };

  auto size { buffer.size() };
  auto textSize { text.size() };
  std::vector<constants::BYTE>::iterator quantIter, exifItr;
  bool exifFound {false}, initialQuantFound {false}, quantFound {false}, isExif {false};

  std::string binaryText;

  for ( k = 0; k < textSize; ++k ) {
    binaryText += std::bitset<8>(text.c_str()[k]).to_string();
  }

  if( buffer[i] == 0xFF && buffer[i + 1] == 0xD8 ) {

    i += 2;  // File start is correct, begin looking for valid JFIF or Exif marker


    /* Check for null terminated EXIF */

    if ( buffer[i] == 0xFF && buffer[i+1] == 0xE1 || buffer[i] == 0xFF && buffer[i+1] == 0xE0 ) {
      exifItr = std::search(buffer.begin(), buffer.end(),
                            constants::EXIF.begin(), constants::EXIF.end());
      isExif = true;
    }

    if ( exifItr != buffer.end() and isExif ) {
      exifFound = true;
      i = int(exifItr - buffer.begin() + constants::EXIF.size());
    }

    // Valid JFIF files aren't capable of being processed through this method so are filtered out beforehand. Only Exif
    // JPEG files can be processed.
    if ( exifFound ) {
      quantIter = std::search((buffer.begin() + i), buffer.end(),
                              constants::QUANT.begin(), constants::QUANT.end());

      if ( quantIter != buffer.end() ) {
        initialQuantFound = true;
        quantFound = true;
        i = int(quantIter - buffer.begin() - 1);
      }

      if ( initialQuantFound ) {

        while ( i < size )
        {
          if ( buffer[i + 1] == 0xFF ) {
            if ( buffer[i + 2] == 0xDB ) {
              quantFound = true;
              i += 3;
            } else {
              quantFound = false;
            }
          } else {
            if ( quantFound ) {
              if ( j < binaryText.size() ) {
                // We only want to jpeg_encode the data once and only if the result wouldn't make the number 1 or 0 since that
                // would alter the resulting image far too much. We only want to change the larger values

                std::string s = std::bitset<8>((int) buffer[i]).to_string();
                s[7] = binaryText[j];
                std::bitset<8> b3(s);
                buffer[i] = static_cast<constants::BYTE>(b3.to_ulong());
                j++;

                dataSize++;
              }

            }
          }

          i++;

        }

      }

      if ( dataSize < binaryText.size() ) {
        SPDLOG_INFO("DATA SIZE: {} - BINARY SIZE: {}", dataSize, binaryText.size());
        throw std::invalid_argument("Could not store encoded string in this file as the string is too large.");
      } else {
        std::ofstream outputImageData(outputFile, std::ios::binary);
        outputImageData.write(reinterpret_cast<const char *>(buffer.data()), buffer.size());
        outputImageData.close();
      }

      return outputFile;

    } else {
      SPDLOG_INFO("No EXIF found.");
      throw std::invalid_argument("Did not find a valid JFIF or Exif header, check the file is correct and not corrupt");
    };
  } else {
    SPDLOG_INFO("Incorrect file. buffer[i] and buffer[i+1] = {}{}", buffer[i], buffer[i+1]);
    throw std::invalid_argument("Did not find a valid start tag, check the file is correct and not corrupt");
  };

}

/**
 * Takes a filepath to a JPEG and attempts to jpeg_decode text from the Huffman tables as inserted by the above encodeBinary
 * function.
 *
 * @param image - The filepath to the image that will be encoded.
 *
 * @return The extracted text if any was found.
 */
std::string jpeg_decode(const std::string &image) {
  std::vector<constants::BYTE> buffer = binaryFileToVector(image);

  std::vector<int> binaryTextBuffer;
  std::string decodedString;
  std::string binaryText;

  bool decoded { false };

  uint32_t i { 0 };
  uint32_t bitCount { 0 };

  auto size { buffer.size() };
  std::vector<constants::BYTE>::iterator quantIter, jfifItr, exifItr;
  bool jfifFound {false}, exifFound = {false}, initialQuantFound = {false}, quantFound = {false};

  if ( buffer[i] == 0xFF && buffer[i + 1] == 0xD8 ) {

    i += 2;  // File start is correct, begin looking for valid JFIF or Exif marker

    /* Check for null terminated JFIF or EXIF */

    if ( buffer[i] == 0xFF && buffer[i+1] == 0xE1 ) {
      exifItr = std::search(buffer.begin(), buffer.end(),
                            constants::EXIF.begin(), constants::EXIF.end());
    } else if ( buffer[i] == 0xFF && buffer[i + 1] == 0xE0 ) {
      jfifItr = std::search(buffer.begin(), buffer.end(),
                            constants::JFIF.begin(), constants::JFIF.end());
    }

    if ( exifItr != buffer.end() ) {
      exifFound = true;
      i = int(exifItr - buffer.begin() + constants::EXIF.size());
    }

    if ( !exifFound ) {
      if ( jfifItr != buffer.end() ) {
        jfifFound = true;
        i = int(jfifItr - buffer.begin() + constants::JFIF.size());
      }
    }

    // Not all valid JFIF files will have the JFIF header (although they should) but they might have the Exif header
    if ( jfifFound || exifFound ) {
      quantIter = std::search((buffer.begin() + i), buffer.end(),
                              constants::QUANT.begin(), constants::QUANT.end());

      if ( quantIter != buffer.end() ) {
        initialQuantFound = true;
        quantFound = true;
        i = int(quantIter - buffer.begin() + constants::QUANT.size());
      }


      if ( initialQuantFound ) {

        while ( i < size )
        {
          if ( buffer[i + 1] == 0xFF ) {
            if ( buffer[i + 2] == 0xDB ) {
              quantFound = true;
              i += 3;
            } else {
              quantFound = false;
            }
          } else {
            if ( quantFound ) {
              if (bitCount != 0 and bitCount % 8 == 0) {
                // Convert the binary representation to a long and then use this to attempt to get an ascii char
                char letter = char(std::bitset<8>(binaryText).to_ulong());

                if (isprint(letter)) {
                  // If this char is a printable character, append it to decodedString, clear the 8-bit binary string
                  // and reset the bit count
                  decodedString.push_back(letter);
                  binaryText.clear();
                  bitCount = 0;
                } else {
                  // If the char is _not_ printable, remove the first bit from binaryText and begin the loop again
                  // until a printable char is found.
                  binaryText.erase(binaryText.begin());
                  bitCount = 7;
                }
              }

              std::string s = std::bitset<8>((int) buffer[i]).to_string();

              binaryText.push_back(s[7]);

              if ( endsWith( decodedString, constants::END_SEQUENCE ) == 1 ) {
                SPDLOG_INFO("SUCCESS: Found a string");
                decoded = true;
                goto OUT;
              }

              bitCount++;

            }
          }

          i++;

        }

      }

      OUT:;

      if ( decodedString.length() > 0 ) {
        SPDLOG_INFO("Decoded string: {}", decodedString.c_str());
        // V1.3
        // ----
        // Previously used the old startSequence and endSequence however this adds a little too much padding for the JPEG
        // Huffman steganography however older images will still have the old values encoded.
        if ( endsWith(decodedString, constants::END_SEQUENCE ) == 1 ) {
          decoded = true;
          decodedString.erase((decodedString.length() - constants::END_SEQUENCE.length()), constants::END_SEQUENCE.length());
          if ( startsWith(decodedString, constants::START_SEQUENCE) ) {
            decodedString.erase(0, constants::START_SEQUENCE.length());
          }
        } else {
          decodedString = "FAILED";
        }

        return decodedString;
      } else {
        throw std::invalid_argument("Could not find an encoded string in this file.");
      }

    } else {
      throw std::invalid_argument("Did not found a valid JFIF or Exif header, check the file is correct and not corrupt");
    };
  } else {
    throw std::invalid_argument("Did not found a valid start tag, check the file is correct and not corrupt");
  };
}

// -----------------------------------------------------------------
// Commented as this is not required yet and needs to be refactored.
// TODO: Refactor to remove mention of old class instance and `this`
// -----------------------------------------------------------------

//void encodeStream(std::vector<constants::BYTE> data, bool initial) {
//    int i = 0;
//    std::vector<constants::BYTE> dataCopy;
//    auto size = data.size();
//    bool altered, jfifFound, exifFound, packetHeaderFound, canAlter;
//    auto text = this->getEncodedMessage();
//    std::vector<constants::BYTE>::iterator jfifItr, exifItr, packetHeaderItr;
//
//    /* verify valid JPEG header */
//    if(data[i] == 0xFF && data[i + 1] == 0xD8 && initial)
//    {
//        dataCopy.push_back(data[i]);
//        dataCopy.push_back(data[i + 1]);
//
//        i += 2;
//
//        /* Check for null terminated JFIF or EXIF */
//        if ( data[i] == 0xFF && data[i+1] == 0xE0 ) {
//            jfifItr = std::search(data.begin(), data.end(),
//                                  constants::JFIF.begin(), constants::JFIF.end());
//        }
//
//        if ( data[i] == 0xFF && data[i+1] == 0xE1 ) {
//            exifItr = std::search(data.begin(), data.end(),
//                                  constants::EXIF.begin(), constants::EXIF.end());
//        }
//
//        if ( jfifItr != data.end() ) {
//            for (int k = i; k < int(jfifItr - data.begin() + constants::JFIF.size()); k++) {
//                dataCopy.push_back(data[k]);
//            }
//
//            jfifFound = true;
//            i = int(jfifItr - data.begin() + constants::JFIF.size());
//        }
//
//        if ( exifItr != data.end() ) {
//            for (int k = i; k < int(exifItr - data.begin() + constants::EXIF.size()); k++) {
//                dataCopy.push_back(data[k]);
//            }
//
//            exifFound = true;
//            i = int(exifItr - data.begin() + constants::EXIF.size());
//        }
//
//        while(i < size)
//        {
//            if ( exifFound ) {
//
//                packetHeaderItr = std::search(data.begin(), data.end(),
//                                              constants::PACKETHEADER.begin(), constants::PACKETHEADER.end());
//
//                if ( packetHeaderItr != data.end() ) {
//                    for (int k = i; k < int(packetHeaderItr - data.begin() + constants::PACKETHEADER.size()); k++) {
//                        dataCopy.push_back(data[k]);
//                    }
//
//                    packetHeaderFound = true;
//                    canAlter = true;
//                    i = int(packetHeaderItr - data.begin() + constants::PACKETHEADER.size());
//
//                }
//            } else if ( jfifFound ) {
//
//                if ( data[i + 1] == 0xFF && data[i + 2] == 0xDB ) {
//                    canAlter = true;
//                }
//
//            }
//
//            if (!altered && canAlter) {
//
//                dataCopy.push_back(data[i]);
//                dataCopy.push_back(0xFF);
//                dataCopy.push_back(0xE1);
//                dataCopy.push_back(0x09);
//                dataCopy.push_back(0xD8);
//
//                for (constants::BYTE j : constants::PREFIX) {
//                    dataCopy.push_back(j);
//                }
//
//                dataCopy.push_back(PADDING);
//
//                for (constants::BYTE j : constants::DATAPREFIX) {
//                    dataCopy.push_back(j);
//                }
//
//                for (char j : text) {
//                    dataCopy.push_back(j);
//                }
//
//                dataCopy.push_back(constants::DATASUFFIX);
//
//                for (constants::BYTE j : constants::SUFFIX) {
//                    dataCopy.push_back(j);
//                }
//
//                // I know this looks oddly specific, and it is. This is the padding expected from Photoshop and
//                // we are basically spoofing a photoshop XMP header here.
//                for ( int j = 0; j < 2049; j++ ) {
//                    dataCopy.push_back(0x20);
//                }
//
//                for( constants::BYTE j : constants::PACKETSUFFIX ) {
//                    dataCopy.push_back(j);
//                }
//
//                SPDLOG_INFO("Finished adding new data.");
//
//                dataCopy.push_back(0xFF);
//                dataCopy.push_back(0xDB);
//                i += 2;
//                altered = true;
//            }
//            dataCopy.push_back(data[i]);
//            i++;
//        }
//    } else {
//        SPDLOG_INFO("Data did not contain a valid JPG/JPEG header. Returning supplied data.");
//    }
//
//    data.swap(dataCopy);
//}
