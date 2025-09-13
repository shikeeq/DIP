#include"bmp.h"
#include<cmath>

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
vector<RGB> BMP::bilateralFilter(std::vector<RGB>& rgb, int width, int height, int size, double sigma_d, double sigma_r) {
    int radius = size / 2;
    
    // Calculate spatial Gaussian function
    std::vector<std::vector<double>> spatialKernel(size, std::vector<double>(size));
    double spatialSum = 0.0;
    for (int i = -radius; i <= radius; ++i) {
        for (int j = -radius; j <= radius; ++j) {
            spatialKernel[i + radius][j + radius] = exp(-(i * i + j * j) / (2 * sigma_d * sigma_d));
            spatialSum += spatialKernel[i + radius][j + radius];
        }
    }
    
    // Normalize the spatial Gaussian kernel
    for (int i = 0; i < size; ++i) {
        for (int j = 0; j < size; ++j) {
            spatialKernel[i][j] /= spatialSum;
        }
    }
    
    // Create a new image to store the processed result
    std::vector<RGB> result(rgb);
    
    // Apply bilateral filter to each pixel
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double rSum = 0, gSum = 0, bSum = 0, weightSum = 0;
            
            // Process the neighborhood of the current pixel
            for (int i = -radius; i <= radius; ++i) {
                for (int j = -radius; j <= radius; ++j) {
                    int ni = y + i, nj = x + j;
                    if (ni >= 0 && ni < height && nj >= 0 && nj < width) {
                        // Calculate intensity Gaussian function
                        int dr = rgb[y * width + x].rgbRed - rgb[ni * width + nj].rgbRed;
                        int dg = rgb[y * width + x].rgbGreen - rgb[ni * width + nj].rgbGreen;
                        int db = rgb[y * width + x].rgbBlue - rgb[ni * width + nj].rgbBlue;
                        double intensityWeight = exp(-(dr * dr + dg * dg + db * db) / (2 * sigma_r * sigma_r));
                        
                        // Calculate the weight based on spatial and intensity
                        double weight = spatialKernel[i + radius][j + radius] * intensityWeight;
                        
                        // Accumulate the weighted values
                        rSum += rgb[ni * width + nj].rgbRed * weight;
                        gSum += rgb[ni * width + nj].rgbGreen * weight;
                        bSum += rgb[ni * width + nj].rgbBlue * weight;
                        weightSum += weight;
                    }
                }
            }
            
            // Normalize and set the new pixel values
            result[y * width + x].rgbRed = static_cast<int>(rSum / weightSum);
            result[y * width + x].rgbGreen = static_cast<int>(gSum / weightSum);
            result[y * width + x].rgbBlue = static_cast<int>(bSum / weightSum);
        }
    }
    
    // Write back the result to the original image data
    return result;
};
