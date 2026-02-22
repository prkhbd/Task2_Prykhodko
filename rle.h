#ifndef RLE_H
#define RLE_H

#include <string>

void encodeRLE(const std::string& inputFile,
               const std::string& outputFile);

void decodeRLE(const std::string& inputFile,
               const std::string& outputFile);

#endif
