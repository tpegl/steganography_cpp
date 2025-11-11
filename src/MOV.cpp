//
// Created by Thomas Pegler on 03/01/2023.
//

#include "../include/MOV.h"

// MP4 File structure boxes.
//  - `ftyp` - FileType box. Containing information about, you guessed it, the filetype.
//  - `mdat` - Movie data box.
//  - `moov` - Movie boxes
//    - `trak` - Track box
//      - `tkhd` - Track header box
//	    - `mdia` - Media box
//        - `mdhd` - Media header
//        - `mdat` - Media data
//        - `soun` - Sound data. The audio counterpart to `mdat`
//        - `smhd` - Sound media header.

/**
 * Encode provided text data into a given file and save to the output.
 * @param {std::string} file
 * @param {std::string} output
 * @param {std::string} text
 * @return {std::string}
 */
std::string mov_encode(const std::string& file, const std::string& output, const std::string& text) {
  std::vector<constants::BYTE> buffer { binaryFileToVector( file ) };
  uint32_t i { 0 }, j { 0 }, k { 0 }, moovFound { 0 };
  uint32_t dataSize { 0 };

  auto size { buffer.size() };
  auto textSize { text.size() };
  std::vector<constants::BYTE>::iterator ftypItr, mdatItr, moovItr, sttsItr, stscItr;

  std::string binaryText;

  for ( k = 0; k < textSize; ++k ) {
    binaryText += std::bitset<8>(text.c_str()[k]).to_string();
  }

  // All valid MP4/MOV files should contain an FTYP box, specifying the filetype
  ftypItr = std::search(buffer.begin(), buffer.end(),
                      constants::FTYP.begin(), constants::FTYP.end());

  if ( ftypItr != buffer.end() ) {
    i = int(ftypItr - buffer.begin() - 1);

    while ( i < size ) {

      moovItr = std::search(buffer.begin(), buffer.end(),
                            constants::MOOV.begin(), constants::MOOV.end());

      if ( moovItr != buffer.end() ) {
        // Found a MOOV block contain video data.
        moovFound += 1;
      } else {
        if ( moovFound == 0 ) {
          // If no MOOV blocks have been found the file might be correct but just without any video data.
          throw std::invalid_argument("Did not find a valid MOOV tag, check the file is correct and has video data.");
        }
      }
      i++;
    }
  } else {
    throw std::invalid_argument("Did not find a valid FTYP tag, check the file is correct and not corrupt.");
  }

  return output;
}


std::string mov_decode(std::string file) {
  std::string found;
  return found;
}
