#include "head.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cmath>

using namespace std;

// Read BMP file
void readBMP(const string& filename, BMPFileHeader& fileHeader, BMPInfoHeader& infoHeader, RGB*& pixelData) {
    ifstream file(filename, ios::binary);
    if (!file) {
        cerr << "Fail to open file: " << filename << endl;
        exit(1);
    }

    file.read(reinterpret_cast<char*>(&fileHeader), sizeof(fileHeader));
    if (fileHeader.bfType != 0x4D42) {
        cerr << "Not a BMP file" << endl;
        exit(1);
    }

    file.read(reinterpret_cast<char*>(&infoHeader), sizeof(infoHeader));

    file.seekg(fileHeader.bfOffBits, ios::beg);

    int width = infoHeader.biWidth;
    int height = infoHeader.biHeight;
    int rowSize = ((width * 3 + 3) / 4) * 4;
    vector<uint8_t> data(rowSize * height);

    file.read(reinterpret_cast<char*>(data.data()), data.size());
    if (!file) {
        cerr << "Fail to read pixel data" << endl;
        exit(1);
    }

    pixelData = new RGB[width * height];
    for (int y = 0; y < height; ++y) {
        int srcY = height - 1 - y;
        const uint8_t* srcRow = data.data() + srcY * rowSize;
        RGB* dstRow = pixelData + y * width;
        for (int x = 0; x < width; ++x) {
            dstRow[x].b = srcRow[x * 3];     // B
            dstRow[x].g = srcRow[x * 3 + 1]; // G
            dstRow[x].r = srcRow[x * 3 + 2]; // R
        }
    }
}

// Write BMP file
void writeBMP(const string& filename, const BMPFileHeader& fileHeader, const BMPInfoHeader& infoHeader, const RGB* pixelData) {
    ofstream file(filename, ios::binary);
    if (!file) {
        cerr << "Fail to create file: " << filename << endl;
        exit(1);
    }

    int width = infoHeader.biWidth;
    int height = infoHeader.biHeight;
    int rowSize = ((width * 3 + 3) / 4) * 4;
    vector<uint8_t> data(rowSize * height, 0);

    for (int y = 0; y < height; ++y) {
        int dstY = height - 1 - y;
        const RGB* srcRow = pixelData + y * width;
        uint8_t* dstRow = data.data() + dstY * rowSize;
        for (int x = 0; x < width; ++x) {
            dstRow[x * 3] = srcRow[x].b;     // B
            dstRow[x * 3 + 1] = srcRow[x].g; // G
            dstRow[x * 3 + 2] = srcRow[x].r; // R
        }
    }

    BMPFileHeader newFileHeader = fileHeader;
    newFileHeader.bfSize = sizeof(newFileHeader) + sizeof(infoHeader) + data.size();
    newFileHeader.bfOffBits = sizeof(newFileHeader) + sizeof(infoHeader);

    BMPInfoHeader newInfoHeader = infoHeader;
    newInfoHeader.biSizeImage = data.size();

    file.write(reinterpret_cast<const char*>(&newFileHeader), sizeof(newFileHeader));
    file.write(reinterpret_cast<const char*>(&newInfoHeader), sizeof(newInfoHeader));
    file.write(reinterpret_cast<const char*>(data.data()), data.size());
}

// Convert RGB image to grayscale
void rgbToGray(RGB* rgbPixels, RGB*& grayPixels, int width, int height) {
    grayPixels = new RGB[width * height];
    for (int i = 0; i < width * height; ++i) {
        uint8_t b = rgbPixels[i].b;
        uint8_t g = rgbPixels[i].g;
        uint8_t r = rgbPixels[i].r;
        uint8_t gray = static_cast<uint8_t>(0.299 * r + 0.587 * g + 0.114 * b + 0.5);
        grayPixels[i].r = gray;
        grayPixels[i].g = gray;
        grayPixels[i].b = gray;
    }
}

// Otsu's method to find threshold
int otsuThreshold(RGB* grayPixels, int width, int height) {
    vector<int> hist(256, 0);
    for (int i = 0; i < width * height; ++i) {
        hist[grayPixels[i].r]++; 
    }

    double total = width * height;
    double sum = 0.0;
    for (int i = 0; i < 256; ++i) {
        sum += i * hist[i];
    }

    double maxVar = 0.0;
    int threshold = 0;
    double sumBack = 0.0;
    int weightBack = 0;

    for (int t = 0; t < 256; ++t) {
        weightBack += hist[t];
        sumBack += t * hist[t];

        if (weightBack == 0) continue;

        double weightFore = total - weightBack;
        if (weightFore == 0) break;

        double sumFore = sum - sumBack;
        double meanBack = sumBack / weightBack;
        double meanFore = sumFore / weightFore; 
        double var = weightBack * weightFore * (meanBack - meanFore) * (meanBack - meanFore);

        if (var > maxVar) {
            maxVar = var;
            threshold = t;
        }
    }

    return threshold;
}

// Binarize the image using the given threshold
void binarize(RGB* grayPixels, RGB*& binaryPixels, int threshold, int size) {
    binaryPixels = new RGB[size];
    for (int i = 0; i < size; ++i) {
        uint8_t gray = grayPixels[i].r; 
        binaryPixels[i].r = (gray >= threshold) ? 255 : 0;
        binaryPixels[i].g = (gray >= threshold) ? 255 : 0;
        binaryPixels[i].b = (gray >= threshold) ? 255 : 0;
    }
}

// Erode the image
void erode(RGB* inputPixels, RGB*& erodedPixels, int width, int height) {
    RGB* grayPixels;
    rgbToGray(inputPixels, grayPixels, width, height);

    erodedPixels = new RGB[width * height];
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bool anyWhite = false;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                        if (grayPixels[ny * width + nx].r == 255) { 
                            anyWhite = true;
                            break; 
                        }
                    }
                }
                if (anyWhite) break; 
            }
            if (anyWhite) {
                erodedPixels[y * width + x].r = 255;
                erodedPixels[y * width + x].g = 255;
                erodedPixels[y * width + x].b = 255;
            } else {
                erodedPixels[y * width + x].r = 0;
                erodedPixels[y * width + x].g = 0;
                erodedPixels[y * width + x].b = 0;
            }
        }
    }
    delete[] grayPixels;
}

// Dilate the image
void dilate(RGB* inputPixels, RGB*& dilatedPixels, int width, int height) {
    RGB* grayPixels;
    rgbToGray(inputPixels, grayPixels, width, height);

    dilatedPixels = new RGB[width * height];
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            bool allWhite = true;
            for (int dy = -1; dy <= 1; ++dy) {
                for (int dx = -1; dx <= 1; ++dx) {
                    int nx = x + dx;
                    int ny = y + dy;
                    if (nx >= 0 && nx < width && ny >= 0 && ny < height) {
                        if (grayPixels[ny * width + nx].r != 255) { 
                            allWhite = false;
                            break; 
                        }
                    } else {
                        allWhite = false;
                        break; 
                    }
                }
                if (!allWhite) break; 
            }
            if (allWhite) {
                dilatedPixels[y * width + x].r = 255;
                dilatedPixels[y * width + x].g = 255;
                dilatedPixels[y * width + x].b = 255;
            } else {
                dilatedPixels[y * width + x].r = 0;
                dilatedPixels[y * width + x].g = 0;
                dilatedPixels[y * width + x].b = 0;
            }
        }
    }
    delete[] grayPixels;
}

// Opening operation (erosion followed by dilation)
void opening(RGB* inputPixels, RGB*& openedPixels, int width, int height) {
    RGB* erodedPixels;
    erode(inputPixels, erodedPixels, width, height);
    dilate(erodedPixels, openedPixels, width, height);
    delete[] erodedPixels;
}

// Closing operation (dilation followed by erosion)
void closing(RGB* inputPixels, RGB*& closedPixels, int width, int height) {
    RGB* dilatedPixels;
    dilate(inputPixels, dilatedPixels, width, height);
    erode(dilatedPixels, closedPixels, width, height);
    delete[] dilatedPixels;
}