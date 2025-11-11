#include "../include/Steganography.h"
#include <cctype>

/**
 * PNG
 * ---
 * If the file is a PNG, we open the file as a png::file, convert the text data
 * to binary, process each pixel and attempt to jpeg_encode it into the pixel
 * value using LSB.
 *
 * JPEG
 * ----
 * If the file is a JPEG, we open it as a binary file, convert it to a
 * std::vector<BYTE>, convert the text to binary, attempt to locate the Huffman
 * tables and then jpeg_encode the data using LSB on the values.
 *
 * @param file - The filepath to the file to be encoded.
 * @param text  - The text to be encoded into the file.
 * @param output - A filepath that the encoded file will be saved to.
 * @return A filepath to the encoded file if processed successfully.
 */
std::string encode(std::string file, std::string text, std::string output,
                   double ratio, int bitDepth, int channels) {

  // Stores original file
  std::string fullText =
      constants::START_SEQUENCE + text + constants::END_SEQUENCE;
  std::string resp;

  if (file.find("jpg") != std::string::npos or
      file.find("jpeg") != std::string::npos or
      file.find("JPG") != std::string::npos or
      file.find("JPEG") != std::string::npos) {
    SPDLOG_WARN("Image is a JPEG.");

    std::vector<char> data(fullText.begin(), fullText.end());
    try {
      std::string filename = jpeg_encode(file, output, fullText);
      return filename;

    } catch (const std::exception &e) {
      SPDLOG_ERROR("JPG Encode error: {}", e.what());
      return "FAILED";
    }
  } else if (file.find("psd") != std::string::npos or
             file.find("psb") != std::string::npos or
             file.find("PSD") != std::string::npos or
             file.find("PSB") != std::string::npos) {
    SPDLOG_WARN("Image was a PSD/PSB.");

    std::vector<char> data(fullText.begin(), fullText.end());

    try {
      std::string filename = psd_encode(file.c_str(), output, data);
      return filename;

    } catch (const std::exception &e) {
      SPDLOG_ERROR("PSD/PSB Encode error: {}", e.what());
      return "FAILED";
    }
  } else if (file.find("pdf") != std::string::npos ||
             file.find(".ai") != std::string::npos or
             file.find("PDF") != std::string::npos ||
             file.find(".AI") != std::string::npos) {
    SPDLOG_WARN("File was a PDF or AI.");

    std::vector<char> data(fullText.begin(), fullText.end());

    try {
      std::string filename = pdf_encode(file.c_str(), output.c_str(), data);
      return filename;

    } catch (const std::exception &e) {
      SPDLOG_ERROR("PDF Encode error: {}", e.what());
      return "FAILED";
    }
  } else if (file.find(".mov") != std::string::npos ||
             file.find(".MOV") != std::string::npos or
             file.find(".mp4") != std::string::npos ||
             file.find(".MP4") != std::string::npos) {
    SPDLOG_WARN("File was a video. Can't yet process...");
    return "FAILED";
  } else if (file.find(".png") != std::string::npos ||
             file.find(".PNG") != std::string::npos) {
    SPDLOG_WARN("File was a PNG. Trying to process...");
    try {
      std::string filename =
          png_encode(file, output, fullText, ratio, channels, bitDepth);
      std::cout << "Steganography.cpp PNG ENCODE" << std::endl;
      return filename;
    } catch (const std::exception &e) {
      SPDLOG_ERROR("PNG Encode error: {}", e.what());
      return "FAILED";
    }
  } else {
    SPDLOG_ERROR("No supported file format could be found. Failing.");
    return "FAILED";
  }
}

/**
 * PNG
 * ---
 * If the file is a PNG, we open the file as a png::file, process each pixel
 * using a reverse LSB method and attempt to reconstruct the encoded text data
 * from that, if anything is found to be printable, we return it.
 *
 * JPEG
 * ----
 * If the file is a JPEG, we open it as a binary file, convert it to a
 * std::vector<BYTE>, attempt to locate the Huffman tables and then perform a
 * reverse LSB on that in order to get the encoded values.
 *
 * @param file The filepath of the file to be encoded.
 *
 * @returns The data from the decoded file if processed successfully.
 */
std::string decode(std::string file, int bitDepth, int channels) {

  if (file.find(".jpg") != std::string::npos or
      file.find(".jpeg") != std::string::npos or
      file.find(".JPG") != std::string::npos or
      file.find(".JPEG") != std::string::npos) {
    SPDLOG_WARN("Image was a jpeg");

    try {
      std::string decodedString = jpeg_decode(file);
      return decodedString;
    } catch (const std::exception &e) {
      SPDLOG_ERROR("{}", e.what());
      return "FAILED";
    }

  } else if (file.find(".psd") != std::string::npos or
             file.find(".psb") != std::string::npos or
             file.find(".PSD") != std::string::npos or
             file.find(".PSB") != std::string::npos) {
    SPDLOG_WARN("Image was a PSD/PSB.");

    try {
      std::string decodedString = psd_decode(file.c_str());
      return decodedString;
    } catch (const std::exception &e) {
      SPDLOG_ERROR("{}", e.what());
      return "FAILED";
    }

  } else if (file.find(".pdf") != std::string::npos ||
             file.find(".ai") != std::string::npos or
             file.find(".PDF") != std::string::npos ||
             file.find(".AI") != std::string::npos) {
    SPDLOG_WARN("File was a PDF. Processing accordingly.");

    try {
      std::string decodedString = pdf_decode(file.c_str());
      return decodedString;
    } catch (const std::exception &e) {
      SPDLOG_ERROR("{}", e.what());
      return "FAILED";
    }
  } else if (file.find(".png") != std::string::npos ||
             file.find(".PNG") != std::string::npos) {
    SPDLOG_WARN("File was a PNG. Processing accordingly.");

    try {
      std::string decodedString = png_decode(file, channels, bitDepth);
      return decodedString;
    } catch (const std::exception &e) {
      SPDLOG_ERROR("{}", e.what());
      return "FAILED";
    }
  } else {
    SPDLOG_ERROR("No supported file format could be found. Failing.");
    return "FAILED";
  }
}
