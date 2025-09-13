#include "head.h"
#include <iostream>

using namespace std;

int main() {
    BMPFileHeader fileHeader;
    BMPInfoHeader infoHeader;
    RGB* rgbPixels = nullptr;

    // Read the BMP file
    readBMP("../images/lenna.bmp", fileHeader, infoHeader, rgbPixels);

    int width = infoHeader.biWidth;
    int height = infoHeader.biHeight;
    int size = width * height;

    // Convert to grayscale
    RGB* grayPixels = nullptr;
    rgbToGray(rgbPixels, grayPixels, width, height);

    // Apply Otsu's thresholding
    int threshold = otsuThreshold(grayPixels, width, height);
    RGB* binaryPixels = nullptr;
    binarize(grayPixels, binaryPixels, threshold, size);

    // Write grayscale image
    writeBMP("gray.bmp", fileHeader, infoHeader, grayPixels);

    // Write binary image

    writeBMP("binary.bmp", fileHeader, infoHeader, binaryPixels);


    // Dilation
    RGB* dilatedImage = new RGB[size];
    dilate(binaryPixels, dilatedImage, width, height);
    writeBMP("dilated.bmp", fileHeader, infoHeader, dilatedImage);
    delete[] dilatedImage;
    // Erosion
    RGB* erodedImage = new RGB[size];
    erode(binaryPixels, erodedImage, width, height);
    writeBMP("eroded.bmp", fileHeader, infoHeader, erodedImage);
    delete[] erodedImage;

    // Opening
    RGB* openedImage = new RGB[size];
    opening(binaryPixels, openedImage, width, height);
    writeBMP("opening.bmp", fileHeader, infoHeader, openedImage);
    delete[] openedImage;
    // Closing
    RGB* closedImage = new RGB[size];
    closing(binaryPixels, closedImage, width, height);
    writeBMP("closing.bmp", fileHeader, infoHeader, closedImage);
    delete[] closedImage;

    // Free allocated memory
    delete[] rgbPixels;
    delete[] grayPixels;
    delete[] binaryPixels;

    return 0;
}