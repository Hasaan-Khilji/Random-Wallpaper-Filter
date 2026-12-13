// #include <getopt.h>
// #include <stdio.h>
// #include <stdlib.h>

// #include "helpers.h"

// int main(int argc, char *argv[])
// {
//     // Define allowable filters.
//     char *filters = "begr";
//     printf("Meow");

//     // Get filter flag and check validity
//     char filter = getopt(argc, argv, filters);
//     if (filter == '?')
//     {
//         printf("Invalid filter.\n");
//         return 1;
//     }

//     // Ensure only one filter
//     if (getopt(argc, argv, filters) != -1)
//     {
//         printf("Only one filter allowed.\n");
//         return 2;
//     }

//     // Ensure proper usage
//     if (argc != optind + 2)
//     {
//         printf("Usage: ./filter [flag] infile outfile\n");
//         return 3;
//     }

//     // Remember filenames
//     char *infile = argv[optind];
//     char *outfile = argv[optind + 1];

//     // Open input file
//     FILE *inptr = fopen(infile, "r");
//     if (inptr == NULL)
//     {
//         printf("Could not open %s.\n", infile);
//         return 4;
//     }

//     // Open output file
//     FILE *outptr = fopen(outfile, "w");
//     if (outptr == NULL)
//     {
//         fclose(inptr);
//         printf("Could not create %s.\n", outfile);
//         return 5;
//     }

//     // Read infile's BITMAPFILEHEADER
//     BITMAPFILEHEADER bf;
//     fread(&bf, sizeof(BITMAPFILEHEADER), 1, inptr);

//     // Read infile's BITMAPINFOHEADER
//     BITMAPINFOHEADER bi;
//     fread(&bi, sizeof(BITMAPINFOHEADER), 1, inptr);

//     // Ensure infile is (likely) a 24-bit uncompressed BMP 4.0
//     if (bf.bfType != 0x4d42 || bf.bfOffBits != 54 || bi.biSize != 40 ||
//         bi.biBitCount != 24 || bi.biCompression != 0)
//     {
//         fclose(outptr);
//         fclose(inptr);
//         printf("Unsupported file format.\n");
//         return 6;
//     }

//     // Get image's dimensions
//     int height = abs(bi.biHeight);
//     int width = bi.biWidth;

//     // Allocate memory for image
//     RGBTRIPLE(*image)[width] = calloc(height, width * sizeof(RGBTRIPLE));
//     if (image == NULL)
//     {
//         printf("Not enough memory to store image.\n");
//         fclose(outptr);
//         fclose(inptr);
//         return 7;
//     }

//     // Determine padding for scanlines
//     int padding = (4 - (width * sizeof(RGBTRIPLE)) % 4) % 4;

//     // Iterate over infile's scanlines
//     for (int i = 0; i < height; i++)
//     {
//         // Read row into pixel array
//         fread(image[i], sizeof(RGBTRIPLE), width, inptr);

//         // Skip over padding
//         fseek(inptr, padding, SEEK_CUR);
//     }

//     // Filter image
//     switch (filter)
//     {
//         // Blur
//         case 'b':
//             blur(height, width, image);
//             break;

//         // Edges
//         case 'e':
//             edges(height, width, image);
//             break;

//         // Grayscale
//         case 'g':
//             grayscale(height, width, image);
//             break;

//         // Reflect
//         case 'r':
//             reflect(height, width, image);
//             break;
//     }

//     // Write outfile's BITMAPFILEHEADER
//     fwrite(&bf, sizeof(BITMAPFILEHEADER), 1, outptr);

//     // Write outfile's BITMAPINFOHEADER
//     fwrite(&bi, sizeof(BITMAPINFOHEADER), 1, outptr);

//     // Write new pixels to outfile
//     for (int i = 0; i < height; i++)
//     {
//         // Write row to outfile
//         fwrite(image[i], sizeof(RGBTRIPLE), width, outptr);

//         // Write padding at end of row
//         for (int k = 0; k < padding; k++)
//         {
//             fputc(0x00, outptr);
//         }
//     }

//     // Free memory for image
//     free(image);

//     // Close files
//     fclose(inptr);
//     fclose(outptr);
//     return 0;
// }


#include <cmath>
#include <cstdlib>
#include <fstream>
#include <getopt.h>
#include <iostream>
#include <vector>

#include "helpers.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    // Define allowable filters
    const char *filters = "begr";

    // Get filter flag and check validity
    int filter = getopt(argc, argv, filters);
    if (filter == '?')
    {
        cout << "Invalid filter.\n";
        return 1;
    }

    // Ensure only one filter
    if (getopt(argc, argv, filters) != -1)
    {
        cerr << "Only one filter allowed.\n";
        return 2;
    }

    // Ensure proper usage
    if (argc != optind + 2)
    {
        cout << "Usage: ./filter [flag] infile outfile\n";
        return 3;
    }

    // Remember filenames
    const char *infile = argv[optind];
    const char *outfile = argv[optind + 1];

    // Open input file in binary mode
    ifstream inptr(infile, ios::binary);
    if (!inptr)
    {
        cout << "Could not open " << infile << ".\n";
        return 4;
    }

    // Open output file in binary mode
    ofstream outptr(outfile, ios::binary);
    if (!outptr)
    {
        cout << "Could not create " << outfile << ".\n";
        return 5;
    }

    // Read infile's BITMAPFILEHEADER
    BITMAPFILEHEADER bf;
    inptr.read(reinterpret_cast<char *>(&bf), sizeof(BITMAPFILEHEADER));

    // Read infile's BITMAPINFOHEADER
    BITMAPINFOHEADER bi;
    inptr.read(reinterpret_cast<char *>(&bi), sizeof(BITMAPINFOHEADER));

    // Ensure infile is (likely) a 24-bit uncompressed BMP 4.0
    if (bf.bfType != 0x4d42 || bf.bfOffBits != 54 || bi.biSize != 40 ||
        bi.biBitCount != 24 || bi.biCompression != 0)
    {
        cout << "Unsupported file format.\n";
        return 6;
    }

    // Get image's dimensions
    int height = abs(bi.biHeight);
    int width = bi.biWidth;

    // Allocate 2D vector for image (replaces calloc + VLA pointer)
    vector<vector<RGBTRIPLE>> image(height, vector<RGBTRIPLE>(width));

    // Determine padding for scanlines
    int padding = (4 - (width * sizeof(RGBTRIPLE)) % 4) % 4;

    // Iterate over infile's scanlines
    for (int i = 0; i < height; i++)
    {
        // Read row into pixel vector
        inptr.read(reinterpret_cast<char *>(image[i].data()), width * sizeof(RGBTRIPLE));

        // Skip over padding
        inptr.seekg(padding, ios::cur);
    }

    // Filter image
    switch (filter)
    {
        case 'b':
            blur(height, width, image);
            break;

        case 'e':
            edges(height, width, image);
            break;

        case 'g':
            grayscale(height, width, image);
            break;

        case 'r':
            reflect(height, width, image);
            break;
    }

    // Write outfile's BITMAPFILEHEADER
    outptr.write(reinterpret_cast<const char *>(&bf), sizeof(BITMAPFILEHEADER));

    // Write outfile's BITMAPINFOHEADER
    outptr.write(reinterpret_cast<const char *>(&bi), sizeof(BITMAPINFOHEADER));

    // Write new pixels to outfile
    const char padByte = 0x00;
    for (int i = 0; i < height; i++)
    {
        // Write row to outfile
        outptr.write(reinterpret_cast<const char *>(image[i].data()), width * sizeof(RGBTRIPLE));

        // Write padding at end of row
        for (int k = 0; k < padding; k++)
        {
            outptr.write(&padByte, 1);
        }
    }

    // vector and ifstream/ofstream clean up automatically on return
    return 0;
}
