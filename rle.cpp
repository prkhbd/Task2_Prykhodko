#include "rle.h"

#include <fstream>
#include <vector>
#include <stdexcept>
#include <cstdint>

using namespace std;

static const size_t MAX_RAW_LENGTH = 128;

static const size_t MAX_RLE_LENGTH = 129;



static vector<uint8_t> readBinaryFile(const string& filename)
{
    ifstream in(filename, ios::binary);

    if (!in)
        throw runtime_error("Error: Cannot open input file");

    vector<uint8_t> data;

    char byte;

    while (in.get(byte))
    {
        data.push_back(static_cast<uint8_t>(byte));
    }

    return data;
}



static void writeRAW(ofstream& out,
                     const vector<uint8_t>& data,
                     size_t start,
                     size_t length)
{
    if (length < 1 || length > MAX_RAW_LENGTH)
        throw runtime_error("Internal error: RAW length out of range");

    uint8_t header =
        static_cast<uint8_t>(length - 1);

    out.put(static_cast<char>(header));

    out.write(
        reinterpret_cast<const char*>(&data[start]),
        static_cast<streamsize>(length)
    );

    if (!out)
        throw runtime_error("Error: Failed writing RAW packet");
}



static void writeRLE(ofstream& out,
                     uint8_t value,
                     size_t length)
{
    if (length < 2 || length > MAX_RLE_LENGTH)
        throw runtime_error("Internal error: RLE length out of range");

    uint8_t header =
        static_cast<uint8_t>(0x80 | (length - 2));

    out.put(static_cast<char>(header));
    out.put(static_cast<char>(value));

    if (!out)
        throw runtime_error("Error: Failed writing RLE packet");
}



void encodeRLE(const string& inputFile,
               const string& outputFile)
{
    vector<uint8_t> data =
        readBinaryFile(inputFile);

    ofstream out(outputFile, ios::binary);

    if (!out)
        throw runtime_error("Error: Cannot create output file");

    size_t i = 0;
    const size_t size = data.size();

    while (i < size)
    {

        size_t runLength = 1;

        while (i + runLength < size &&
               data[i] == data[i + runLength] &&
               runLength < MAX_RLE_LENGTH)
        {
            runLength++;
        }


        if (runLength >= 2)
        {
            writeRLE(out, data[i], runLength);

            i += runLength;
        }
        else
        {

            size_t rawStart = i;
            size_t rawLength = 1;

            i++;

            while (i < size)
            {
                size_t lookaheadRun = 1;

                while (i + lookaheadRun < size &&
                       data[i] == data[i + lookaheadRun] &&
                       lookaheadRun < MAX_RLE_LENGTH)
                {
                    lookaheadRun++;
                }

                if (lookaheadRun >= 2)
                    break;

                if (rawLength >= MAX_RAW_LENGTH)
                    break;

                rawLength++;
                i++;
            }

            writeRAW(out, data, rawStart, rawLength);
        }
    }

    if (!out)
        throw runtime_error("Error: Write failure");
}



void decodeRLE(const string& inputFile,
               const string& outputFile)
{
    ifstream in(inputFile, ios::binary);

    if (!in)
        throw runtime_error("Error: Cannot open input file");

    ofstream out(outputFile, ios::binary);

    if (!out)
        throw runtime_error("Error: Cannot create output file");

    while (true)
    {
        int headerInt = in.get();

        if (headerInt == EOF)
            break;

        uint8_t header =
            static_cast<uint8_t>(headerInt);


        if (header & 0x80)
        {
            size_t length =
                static_cast<size_t>(header & 0x7F) + 2;

            if (length < 2 || length > MAX_RLE_LENGTH)
                throw runtime_error("Error: Corrupted RLE file");

            int valueInt = in.get();

            if (valueInt == EOF)
                throw runtime_error("Error: Corrupted RLE file");

            uint8_t value =
                static_cast<uint8_t>(valueInt);

            for (size_t i = 0; i < length; i++)
            {
                out.put(static_cast<char>(value));
            }
        }


        else
        {
            size_t length =
                static_cast<size_t>(header & 0x7F) + 1;

            if (length < 1 || length > MAX_RAW_LENGTH)
                throw runtime_error("Error: Corrupted RLE file");

            vector<char> buffer(length);

            in.read(buffer.data(),
                    static_cast<streamsize>(length));

            if (in.gcount() !=
                static_cast<streamsize>(length))
            {
                throw runtime_error("Error: Corrupted RLE file");
            }

            out.write(buffer.data(),
                      static_cast<streamsize>(length));
        }

        if (!out)
            throw runtime_error("Error: Write failure");
    }
}
