#ifndef HEAD_H
#define HEAD_H

#include <stdint.h>
#include <string>

// Define RGB structure for BMP format (BGR)
typedef struct {
    uint8_t b, g, r;  // BMP uses BGR format
} RGB;

// BMP file header
#pragma pack(push, 1)
typedef struct {
    uint16_t bfType;         // File type, must be 'BM'
    uint32_t bfSize;         // File size
    uint16_t bfReserved1;    // Reserved, must be 0
    uint16_t bfReserved2;    // Reserved, must be 0
    uint32_t bfOffBits;      // Data offset
} BMPFileHeader;

// BMP info header
typedef struct {
    uint32_t biSize;         // Info header size
    int32_t biWidth;         // Image width
    int32_t biHeight;        // Image height
    uint16_t biPlanes;       // Color planes, must be 1
    uint16_t biBitCount;     // Bits per pixel, usually 24
    uint32_t biCompression;  // Compression type, 0 means no compression
    uint32_t biSizeImage;    // Image data size
    int32_t biXPelsPerMeter; // Horizontal resolution
    int32_t biYPelsPerMeter; // Vertical resolution
    uint32_t biClrUsed;      // Number of colors used
    uint32_t biClrImportant; // Important colors
} BMPInfoHeader;
#pragma pack(pop)

// Function declarations
void readBMP(const std::string& filename, BMPFileHeader& fileHeader, BMPInfoHeader& infoHeader, RGB*& pixelData);
void writeBMP(const std::string& filename, const BMPFileHeader& fileHeader, const BMPInfoHeader& infoHeader, const RGB* pixelData);
void rgbToGray(RGB* rgbPixels, RGB*& grayPixels, int width, int height);
int otsuThreshold(RGB* grayPixels, int width, int height);
void binarize(RGB* grayPixels, RGB*& binaryPixels, int threshold, int size);
void dilate(RGB* inputPixels, RGB*& dilatedPixels, int width, int height);
void erode(RGB* inputPixels, RGB*& erodedPixels, int width, int height);
void opening(RGB* inputPixels, RGB*& openedPixels, int width, int height);
void closing(RGB* inputPixels, RGB*& closedPixels, int width, int height);

#endif // HEAD_H