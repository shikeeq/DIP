#include "bmp.h"
#include <cmath>
using namespace std;

// Function to read BMP file
bool BMP::readBMP(const string& filename, bfFileHeader& FileHeader, bfInfoHeader& InfoHeader, vector<RGB>& rgb) {
    ifstream file(filename, ios::binary);  
    if (!file) {
        cerr << "Unable to open file: " << filename << endl;
        return false;  
    }

    file.read(reinterpret_cast<char*>(&FileHeader), sizeof(FileHeader));  // Read the BMP file header
    if (FileHeader.bfType != 0x4D42) {  // Check if the file is a valid BMP file (0x4D42 is 'BM' in hex)
        cerr << "Not a valid BMP file" << endl;
        return false;
    }

    file.read(reinterpret_cast<char*>(&InfoHeader), sizeof(InfoHeader));  // Read the BMP info header

    int rowSize = (InfoHeader.biWidth * 3 + 3) / 4 * 4;  // Calculate row size, ensuring each row is padded to a multiple of 4 bytes

    file.seekg(FileHeader.bfOffset, ios::beg); 

    int width = InfoHeader.biWidth;
    int height = abs(InfoHeader.biHeight); 
    vector<unsigned char> data(rowSize * height);  // Vector to hold pixel data
    file.read(reinterpret_cast<char*>(data.data()), data.size());  // Read pixel data into the vector

    rgb.resize(width * height);  // Resize the rgb vector to hold the image's pixels
    int idx = 0;

    // Loop through each row and column to extract pixel values (BMP stores image rows bottom-up)
    for (int y = 0; y < height; ++y) {
        int srcY = (InfoHeader.biHeight > 0) ? (height - 1 - y) : y;  // Handle image orientation
        for (int x = 0; x < width; ++x) {
            int offset = srcY * rowSize + x * 3;  // Calculate the pixel offset (RGB values are 3 bytes per pixel)
            rgb[idx].rgbBlue = data[offset];
            rgb[idx].rgbGreen = data[offset + 1];
            rgb[idx].rgbRed = data[offset + 2];
            ++idx;
        }
    }

    return true;  // Return true if the image is successfully read
}

// Function to write BMP file
bool BMP::writeBMP(const string& filename, bfFileHeader& FileHeader, bfInfoHeader& InfoHeader, vector<RGB>& rgb) {
    ofstream file(filename, ios::binary);  
    if (!file) {
        cerr << "Unable to create file: " << filename << endl;
        return false;  
    }

    int width = InfoHeader.biWidth;
    int height = abs(InfoHeader.biHeight);
    int rowSize = (width * 3 + 3) / 4 * 4;  // Calculate row size with padding to a multiple of 4
    int imageSize = rowSize * height;  // Calculate image size in bytes

    // Update file and info headers with the correct sizes
    FileHeader.bfsize = sizeof(bfFileHeader) + sizeof(bfInfoHeader) + imageSize;
    FileHeader.bfOffset = sizeof(bfFileHeader) + sizeof(bfInfoHeader);
    InfoHeader.biSizeImage = imageSize;

    file.write(reinterpret_cast<const char*>(&FileHeader), sizeof(FileHeader));  
    file.write(reinterpret_cast<const char*>(&InfoHeader), sizeof(InfoHeader)); 

    vector<unsigned char> data(rowSize * height, 0);  // Create a buffer for pixel data

    int idx = 0;
    // Loop through each row and column to set pixel values
    for (int y = 0; y < height; ++y) {
        int srcY = (InfoHeader.biHeight > 0) ? (height - 1 - y) : y;  // Handle image orientation
        for (int x = 0; x < width; ++x) {
            int offset = srcY * rowSize + x * 3;  // Calculate the pixel offset
            data[offset] = rgb[idx].rgbBlue;
            data[offset + 1] = rgb[idx].rgbGreen;
            data[offset + 2] = rgb[idx].rgbRed;
            ++idx;
        }
    }

    file.write(reinterpret_cast<const char*>(data.data()), data.size());  

    return true; 
}

// Function to apply logarithmic transformation to image
vector<RGB> BMP::logarthmic(vector<RGB>& rgb, int width, int height) {
    vector<RGB> rgb_logarthmic(rgb.size());  
    const double c = 255.0 / log(1.0 + 255.0);  

    // Apply logarithmic transformation to each pixel's RGB values
    for (int i = 0; i < width * height; ++i) {
        rgb_logarthmic[i].rgbBlue = static_cast<unsigned char>(c * log(1.0 + rgb[i].rgbBlue));
        rgb_logarthmic[i].rgbGreen = static_cast<unsigned char>(c * log(1.0 + rgb[i].rgbGreen));
        rgb_logarthmic[i].rgbRed = static_cast<unsigned char>(c * log(1.0 + rgb[i].rgbRed));
    }

    return rgb_logarthmic;  
}

// Function to perform histogram equalization
vector<RGB> BMP::histogramEq(vector<RGB>& rgb, int width, int height) {
    int histR[256] = {0}, histG[256] = {0}, histB[256] = {0};  // Arrays to store histogram counts for each color channel
    int totalPixels = width * height;
    vector<RGB> rgb_historgram(rgb.size());  // Vector to store the equalized image

    // Calculate histograms for each color channel
    for (int i = 0; i < totalPixels; ++i) {
        histR[rgb[i].rgbRed]++;
        histG[rgb[i].rgbGreen]++;
        histB[rgb[i].rgbBlue]++;
    }

    int cdfR[256] = {0}, cdfG[256] = {0}, cdfB[256] = {0};  // Arrays to store cumulative distribution function (CDF) for each channel
    cdfR[0] = histR[0];
    cdfG[0] = histG[0];
    cdfB[0] = histB[0];

    // Calculate the CDF for each color channel
    for (int i = 1; i < 256; ++i) {
        cdfR[i] = cdfR[i - 1] + histR[i];
        cdfG[i] = cdfG[i - 1] + histG[i];
        cdfB[i] = cdfB[i - 1] + histB[i];
    }

    // Apply histogram equalization to each pixel
    for (int i = 0; i < totalPixels; ++i) {
        rgb_historgram[i].rgbRed = static_cast<unsigned char>((cdfR[rgb[i].rgbRed] * 255.0) / totalPixels);
        rgb_historgram[i].rgbGreen = static_cast<unsigned char>((cdfG[rgb[i].rgbGreen] * 255.0) / totalPixels);
        rgb_historgram[i].rgbBlue = static_cast<unsigned char>((cdfB[rgb[i].rgbBlue] * 255.0) / totalPixels);
    }

    return rgb_historgram;  // Return the equalized image
}
