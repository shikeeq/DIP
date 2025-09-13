#ifndef BMP_H
#define BMP_H
#include<iostream>
#include<fstream>
#include<vector>
#include<string>
using namespace std;

#pragma pack(push,1)
typedef struct BitMapFileHeader{
    unsigned short bfType;
    unsigned int bfsize;
    unsigned short bfReserved1;
    unsigned short bfReserved2;
    unsigned int bfOffset;
}bfFileHeader;

typedef struct BitMapInfoHeader{
    unsigned int biSize;
    int biWidth;
    int biHeight;
    unsigned short biPlanes;
    unsigned short biBitCount;
    unsigned int biCompression;
    unsigned int biSizeImage;
    int biXPelsPerMeter;
    int biYPelsPerMeter;
    unsigned int biClrUsed;
    unsigned int biClrImportant;
}bfInfoHeader;

typedef struct RGBQUAD{
    unsigned char rgbBlue;
    unsigned char rgbGreen;
    unsigned char rgbRed;
    unsigned char rgbReserved;
}RGB;
#pragma pack(pop)

// BMP class definition
class BMP{
public:
    bfFileHeader FileHeader;  // BMP file header
    bfInfoHeader InfoHeader;  // BMP info header 
    vector<RGB> rgb;         // Vector to store the image pixel data (RGB values)
    // Function to read a BMP file and extract file and image headers, along with pixel data
    bool readBMP(const string& filename, bfFileHeader& FileHeader, bfInfoHeader& InfoHeader, vector<RGB>& rgb);
    
    // Function to write a BMP file given the file and image headers, and pixel data
    bool writeBMP(const string& filename, bfFileHeader& FileHeader, bfInfoHeader& InfoHeader, vector<RGB>& rgb);

    // Function to perform mean filtering on the image
    vector<RGB> mean_filtering(vector<RGB>& rgb, int width, int height, int kernel_size);

    // Function to perform Laplacian filtering on the image
    vector<RGB> Laplacian(vector<RGB>& rgb, int width, int height, double c);
    
    // Make sure the pixel value is within the range [0, 255]
    int bound (int pixel);
};
    
#endif  

