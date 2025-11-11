//
// Created by Thomas Pegler on 26/08/2021.
//

#include "../include/PDF.h"

#include <algorithm>
#include <utility>
#include <iostream>


std::string pdf_encode(const char *input_file, const char *output_file, std::vector<char> data) {
  SPDLOG_INFO("Starting PDF encoding process...");
  auto i = u_long(0);
  int j;

  std::streampos size;
  size_t data_size = data.size();

  std::vector<constants::BYTE> input_buffer = binaryFileToVector(input_file);


  if (!input_buffer.empty()) {
    bool pdf_start_found = false;

    /*
     * obj_count is an int that is incremented by the obj ID from the PDF file. These are show as:
     *    1 0 obj
     * I'm using this in order to add a new obj with the correct ID later on so it doesn't cause any potential
     * problems with PDF readers.
     */
    std::vector<constants::BYTE> obj_count = {};

    while (i <= input_buffer.size()) {
      /*
       * We're looking for a specific spot within the PDF here. %PDF as this is the start of the actual PDF data
       * and there can be up to 1000 constants::BYTEs of junk data before this at the start of the file.
       */
      auto start_itr = std::search(input_buffer.begin(), input_buffer.end(),
                                   constants::PDFSTART.begin(), constants::PDFSTART.end());

      if (start_itr != input_buffer.end() && !pdf_start_found) {
        i = start_itr - input_buffer.begin() + constants::PDFSTART.size();
        pdf_start_found = true;
      }

      if (pdf_start_found) {
        auto obj_itr = std::search(input_buffer.begin()+i, input_buffer.end(),
                                   constants::OBJ.begin(), constants::OBJ.end());
        auto end_obj_itr = std::search(input_buffer.begin()+i, input_buffer.end(),
                                       constants::ENDOBJ.begin(), constants::ENDOBJ.end());

        if (obj_itr != input_buffer.end() && end_obj_itr != input_buffer.end())
        {
          /*
           * If the ID has at least 1 number char then we need to get and convert to the correct int.
           */
          if ( input_buffer[obj_itr - input_buffer.begin() - 3] != 0x20 && input_buffer[obj_itr - input_buffer.begin() - 3] != 0x0A)
          {
            std::vector<constants::BYTE> id = {input_buffer[obj_itr - input_buffer.begin() - 3], input_buffer[obj_itr - input_buffer.begin() - 2]};
            obj_count = id;
          }
          else
          {
            int k = input_buffer[obj_itr - input_buffer.begin() - 2];
            if ( obj_count.size() > 0 ) {
              obj_count.clear();
            }
            obj_count.push_back(k);
          }
          i = end_obj_itr - input_buffer.begin() + constants::ENDOBJ.size();
        }
        else
        {
          /*
           * If we find the last obj instance, skip to the end of the obj.
           *
           * Once there, we being adding the parts that will make up the entire new data structure. This could be
           * created and inserted as one big vector, however, I feel that this would appear confusing to anyone
           * who has to read this project. The entire structure should look similar to:
           *
           * 5 0 obj  << /Length 42 >>  stream  BT /F1 24 Tf 100 700 Td (Hello World) Tj ET  endstream  endobj
           *
           */

          // Insert EOL (0x0D, 0x0A) for padding
          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          // Insert obj_count and OBJ (0x30, 0x20, 0x6F, 0x62, 0x6A)
          if ( obj_count.size() > 1 )
          {
            obj_count.back() = ++obj_count.back();
            for ( int k = 0; k <= obj_count.size(); k++ ) {
              input_buffer.insert(input_buffer.begin() + i + k, obj_count[k]);
            }
          }
          else
          {
            input_buffer.insert(input_buffer.begin() + i, ++obj_count[0]);
          }
          i += obj_count.size();

          auto new_obj_index = i;

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, constants::OBJ.begin(), constants::OBJ.end());
          i += constants::OBJ.size();

          // Insert EOL (0x0D, 0x0A) for padding
          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          // Insert Length Dictionary (0x3C, 0x3C)
          input_buffer.insert(input_buffer.begin() + i, constants::DICTSTART.begin(), constants::DICTSTART.end());
          i += constants::DICTSTART.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::LENGTH.begin(), constants::LENGTH.end());
          i += constants::LENGTH.size();

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          std::string data_str_repr = std::to_string(data_size + 20);
          for ( int k = 0; k < data_str_repr.size(); k++ ) {
            input_buffer.insert(input_buffer.begin() + i+k, data_str_repr[k]);
          }
          i += data_str_repr.size();

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, constants::DICTEND.begin(), constants::DICTEND.end());
          i += constants::DICTEND.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::STREAM.begin(), constants::STREAM.end());
          i += constants::STREAM.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::BT.begin(), constants::BT.end());
          i += constants::BT.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::F1.begin(), constants::F1.end());
          i += constants::F1.size();

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, 0x30);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, 0x30);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, constants::Tf.begin(), constants::Tf.end());
          i += constants::Tf.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::TFPADDING.begin(), constants::TFPADDING.end());
          i += constants::TFPADDING.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, 0x28);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, data.begin(), data.end());
          i += data_size;

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, 0x29);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, 0x20);
          i += 1;

          input_buffer.insert(input_buffer.begin() + i, constants::Tj.begin(), constants::Tj.end());
          i += constants::Tj.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::ET.begin(), constants::ET.end());
          i += constants::ET.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::ENDSTREAM.begin(), constants::ENDSTREAM.end());
          i += constants::ENDSTREAM.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          input_buffer.insert(input_buffer.begin() + i, constants::ENDOBJ.begin(), constants::ENDOBJ.end());
          i += constants::ENDOBJ.size();

          input_buffer.insert(input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end());
          i += constants::EOL.size();

          auto trailer_itr = std::search(input_buffer.begin() + i, input_buffer.end(),
                                   constants::TRAIL.begin(), constants::TRAIL.end());

          if ( trailer_itr != input_buffer.end() ) {
            i = trailer_itr - input_buffer.begin();
            // Search for the xref section so we can add the new object reference.
            std::string str = std::to_string( new_obj_index );
            size_t n = 10;
        
            int precision = n - std::min( n, str.size() );
            std::string s = std::string( precision, '0' ).append( str ).append( " 00000 n" );

            try
            {
              input_buffer.insert( input_buffer.begin() + i, s.begin(), s.end() );
              i += s.size();

              input_buffer.insert( input_buffer.begin() + i, constants::EOL.begin(), constants::EOL.end() );
            }
            catch(const std::exception& e)
            {
              SPDLOG_ERROR( e.what() );
            }
          }

          break;

        }


      }
      else {
        throw std::invalid_argument("Could no find initial PDF property correctly. File may be corrupt.");
      }

      i++;
    }

    std::ofstream output_file_data(output_file, std::ios::binary);
    output_file_data.write(reinterpret_cast<const char *>(input_buffer.data()), input_buffer.size());
    output_file_data.close();

    return output_file;

  } else {
    throw std::invalid_argument("Could not read PDF correctly. Vector is empty.");
  }
}
std::string pdf_decode(const char *input_file) {
  auto i = u_long(0);
  int j;

  std::streampos size;

  std::ifstream input_file_data(input_file, std::ios::binary);

  // Stop eating new lines in binary mode!!!
  input_file_data.unsetf(std::ios::skipws);

  input_file_data.seekg(0, std::ios::end);
  size = input_file_data.tellg();
  input_file_data.seekg(0, std::ios::beg);

  std::vector<constants::BYTE> input_buffer;
  input_buffer.reserve(size);

  input_buffer.insert(input_buffer.begin(),
                      std::istream_iterator<constants::BYTE>(input_file_data),
                      std::istream_iterator<constants::BYTE>());

  if (!input_buffer.empty()) {
    bool pdf_start_found = false;

    /*
     * obj_count is an int that is incremented by the obj ID from the PDF file. These are show as:
     *    1 0 obj
     * I'm using this in order to add a new obj with the correct ID later on so it doesn't cause any potential
     * problems with PDF readers.
     */
    std::vector<constants::BYTE> obj_count = {};

    while (i <= input_buffer.size()) {
      /*
       * We're looking for a specific spot within the PDF here. %PDF as this is the start of the actual PDF data
       * and there can be up to 1000 constants::BYTEs of junk data before this at the start of the file.
       */
      auto start_itr = std::search(input_buffer.begin(), input_buffer.end(),
                                   constants::PDFSTART.begin(), constants::PDFSTART.end());

      if (start_itr != input_buffer.end() && !pdf_start_found) {
        i = start_itr - input_buffer.begin() + constants::PDFSTART.size();
        pdf_start_found = true;
      }

      if (pdf_start_found) {
        auto data_start_itr = std::search( input_buffer.begin() + i, input_buffer.end(),
                                   constants::START_SEQUENCE.begin(), constants::START_SEQUENCE.end() );
        auto data_end_itr = std::search( input_buffer.begin() + i, input_buffer.end(),
                                       constants::END_SEQUENCE.begin(), constants::END_SEQUENCE.end() );

        if (data_start_itr != input_buffer.end() && data_end_itr != input_buffer.end())
        {
          auto start = data_start_itr - input_buffer.begin() + constants::START_SEQUENCE.size();
          auto end = data_end_itr - input_buffer.begin();
          std::vector<constants::BYTE> deconstructed_string;

          for (unsigned long k = start; k < end; k++)
          {
            deconstructed_string.push_back(input_buffer[k]);
          }

          std::string encrypted_string(deconstructed_string.begin(), deconstructed_string.end());
          return encrypted_string;
        }
        else
        {
          throw std::invalid_argument("Could not find encoded data.");
        }
      }
      else {
        throw std::invalid_argument("Could no find initial PDF property correctly. File may be corrupt.");
      }

      i++;
    }
  }
}
