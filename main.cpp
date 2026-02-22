
#include <iostream>
#include <string>
#include <exception>

#include "rle.h"

using namespace std;

int main(int argc, const char* argv[])
{

    if (argc < 3 || argc > 4)
    {
        cerr << "Usage:\n";
        cerr << "  Encode: Task2_Prykhodko E inputFile [outputFile]\n";
        cerr << "  Decode: Task2_Prykhodko D inputFile outputFile\n";
        return EXIT_FAILURE;
    }

    string mode = argv[1];
    string inputFile = argv[2];
    string outputFile;

    if (mode.empty())
    {
        cerr << "Error: Invalid mode\n";
        return EXIT_FAILURE;
    }

    try
    {

        if (mode == "E")
        {
            if (argc == 4)
            {
                outputFile = argv[3];
            }
            else
            {
                outputFile = inputFile + ".rle";
            }

            encodeRLE(inputFile, outputFile);

            cout << "Encoding completed successfully.\n";
            cout << "Output file: " << outputFile << "\n";
        }

        else if (mode == "D")
        {
            if (argc != 4)
            {
                cerr << "Error: Output file must be specified for decoding\n";
                return EXIT_FAILURE;
            }

            outputFile = argv[3];

            decodeRLE(inputFile, outputFile);

            cout << "Decoding completed successfully.\n";
            cout << "Output file: " << outputFile << "\n";
        }


        else
        {
            cerr << "Error: Invalid mode. Use 'E' or 'D'.\n";
            return EXIT_FAILURE;
        }
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << "\n";
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
