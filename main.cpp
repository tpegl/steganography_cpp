//
// Created by Thomas Pegler on 14/03/2022.
//

#include <__clang_hip_stdlib.h>
#include <spdlog/spdlog.h>
#include <string.h>
#include <string>

#include "./include/ExifTool.h"
#include "./include/Steganography.h"

int main(int argc, char *argv[]) {
  char *method = argv[1];
  std::vector<int> bitDepths = {1, 2, 4, 8, 16, 24, 48};

  if (argc < 3) {
    return -1;
  }

  if (strcmp(method, "encode") == 0) {
    if (argc < 5) {
      SPDLOG_ERROR("Attempting to encode but not all args were passed. Minimum "
                   "required are: file text output");
      return -1;
    };

    double ratio{1};
    int bitDepth{8}, channels{1};

    if (argc >= 6) {
      ratio = std::stod(argv[5]);
    };

    if (argc >= 7) {
      bitDepth = std::stoi(argv[6]);
    };

    if (argc >= 8) {
      channels = std::stoi(argv[7]);
    };

    if (std::find(bitDepths.begin(), bitDepths.end(), bitDepth) ==
        bitDepths.end()) {
      std::cout << "Bit depth " << bitDepth << std::endl;
      SPDLOG_ERROR("bitDepth must be one of %i, %i, %i, %i, %i, %i, %i, ",
                   bitDepths[0], bitDepths[1], bitDepths[2], bitDepths[3],
                   bitDepths[4], bitDepths[5], bitDepths[6]);
      return -1;
    }

    std::cout << "Calling encode with: " << argv[2] << argv[3] << argv[4]
              << ratio << bitDepth << channels << std::endl;

    std::string encoded =
        encode(argv[2], argv[3], argv[4], ratio, bitDepth, channels);

    if (encoded != "FAILED") {
      SPDLOG_INFO("Encoded: %s", encoded);
    } else {
      SPDLOG_ERROR("Failed to encode. Check other logs");
      return -1;
    }
  } else if (strcmp(method, "decode") == 0) {
    if (argc < 2) {
      SPDLOG_ERROR("Attempting to decode but not all args were passed. Minimum "
                   "required are: file");
      return -1;
    };

    int bitDepth{8}, channels{1};

    if (argc >= 4) {
      bitDepth = std::stoi(argv[3]);
    };

    if (argc >= 5) {
      channels = std::stoi(argv[4]);
    };

    if (std::find(bitDepths.begin(), bitDepths.end(), bitDepth) ==
        bitDepths.end()) {
      SPDLOG_ERROR("bitDepth must be one of %i, %i, %i, %i, %i, %i, %i, ",
                   bitDepths[0], bitDepths[1], bitDepths[2], bitDepths[3],
                   bitDepths[4], bitDepths[5], bitDepths[6]);
      return -1;
    }

    std::string decoded = decode(argv[2], bitDepth, channels);

    if (decoded != "FAILED") {
      std::cout << "Decoded: " << decoded << std::endl;
      SPDLOG_INFO("Decoded: %s", decoded);
    } else {
      SPDLOG_ERROR("Failed to decode. Check other logs");
      return -1;
    }

    return 0;
  }
}
