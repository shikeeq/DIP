#include "bmp.h"
#include <cmath>

// Function to calculate rotated dimensions
void BMP::calculateRotatedDimensions(int width, int height, double angle, int &newWidth, int &newHeight) {
    double radians = angle * M_PI / 180.0;
    double cosA = cos(radians);
    double sinA = sin(radians);

    newWidth = static_cast<int>(fabs(width * cosA) + fabs(height * sinA));
    newHeight = static_cast<int>(fabs(width * sinA) + fabs(height * cosA));
}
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

vector<RGB> BMP::mirror(vector<RGB>& rgb, int width, int height, int Sx, int Sy) {
    vector<RGB> result(rgb.size()); 

    for (int y = 0; y < height; ++y) { // Iterate over each row
        for (int x = 0; x < width; ++x) { // Iterate over each column
            int newX, newY; // Define new coordinates

            if (Sx == 1 && Sy == -1) { // Horizontal mirror (upside-down flip)
                newX = x; // New x-coordinate 
                newY = height - 1 - y; // New y-coordinate 
            } else if (Sx == -1 && Sy == 1) { // Vertical mirror (left-right flip)
                newX = width - 1 - x; 
                newY = y; // New y-coordinate remains the same
            } else { // If no mirroring is required
                newX = x;
                newY = y;
            }

            result[newY * width + newX] = rgb[y * width + x]; 
        }
    }

    return result; // Return the mirrored image
}

vector<RGB> BMP::rotate(vector<RGB>& rgb, int width, int height, double angle) {
    int newWidth, newHeight;
    calculateRotatedDimensions(width, height, angle, newWidth, newHeight);

    vector<RGB> rotatedImage(newWidth * newHeight, RGB{0, 0, 0}); // Initialize with black pixels

    double radians = angle * M_PI / 180.0; // Convert angle from degrees to radians
    double centerX = width / 2.0; // Calculate the center of the image along the x-axis
    double centerY = height / 2.0; // Calculate the center of the image along the y-axis

    double newCenterX = newWidth / 2.0;
    double newCenterY = newHeight / 2.0;

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            double xOffset = x - centerX; // Calculate the offset of x-axis
            double yOffset = y - centerY; // Calculate the offset of y-axis

            int newX = round(newCenterX + cos(radians) * xOffset - sin(radians) * yOffset); // Calculate the new x-coordinate after rotation
            int newY = round(newCenterY + sin(radians) * xOffset + cos(radians) * yOffset); // Calculate the new y-coordinate after rotation

            if (newX >= 0 && newX < newWidth && newY >= 0 && newY < newHeight) { // Check if the new coordinates are within the image boundaries
                rotatedImage[newY * newWidth + newX] = rgb[y * width + x];
            }
        }
    }
    // Fill the black pixels with the nearest non-black pixel
    vector<RGB> result(newWidth * newHeight, RGB{0, 0, 0});
    for(int i=0;i<newHeight;i++){
        for(int j=0;j<newWidth;j++){
            result[i*newWidth+j]=rotatedImage[i*newWidth+j];
            if(result[i*newWidth+j].rgbBlue==0 && result[i*newWidth+j].rgbGreen==0 && result[i*newWidth+j].rgbRed==0){
                if(j==0)
                    result[i*newWidth+j]=rotatedImage[i*newWidth+j+1];
                    else{
                        result[i*newWidth+j]=rotatedImage[i*newWidth+j-1];
                    }
            }
        }
    }
    return result;
}
vector<RGB> BMP::translate(vector<RGB>& rgb, int width, int height, int dx, int dy) {
    vector<RGB> result(rgb.size(), RGB{0, 0, 0}); 

    for (int y = 0; y < height; ++y) { 
        for (int x = 0; x < width; ++x) { 
            int new_x = x + dx; // Calculate the new x-coordinate 
            int new_y = y + dy; // Calculate the new y-coordinate 

            if (new_x >= 0 && new_x < width && new_y >= 0 && new_y < height) { // Check if the new coordinates are within the image boundaries
                int src_idx = (y * width + x); // Original pixel index
                int dst_idx = (new_y * width + new_x); // Destination pixel index

                result[dst_idx] = rgb[src_idx]; // Copy the original pixel to the new position
            }
        }
    }

    return result; 
}

vector<RGB> BMP::scale(vector<RGB>& rgb, int width, int height, double coefficient_X, double coefficient_Y) {
    if (coefficient_X <= 0 || coefficient_Y <= 0) { // Check if scaling coefficients are valid
        cerr << "Invalid scaling coefficients" << endl;
        return {}; 
    }

    int new_width = static_cast<int>(width * coefficient_X); // Calculate the new width after scaling
    int new_height = static_cast<int>(height * coefficient_Y); // Calculate the new height after scaling
    vector<RGB> result(new_width * new_height, RGB{0, 0, 0}); 

    for (int i = 0; i < new_height; ++i) {
        for (int j = 0; j < new_width; ++j) { 
            double x_ratio = j / coefficient_X; // Calculate the corresponding x-coordinate 
            double y_ratio = i / coefficient_Y; // Calculate the corresponding y-coordinate 
            int x = round(x_ratio); // Round the x-coordinate to the nearest integer
            int y = round(y_ratio); // Round the y-coordinate to the nearest integer

            if (x >= 0 && x < width && y >= 0 && y < height) { // Check if the coordinates are within the original image boundaries
                result[i * new_width + j] = rgb[y * width + x]; // Copy the original pixel to the new position
            } else {
                result[i * new_width + j] = RGB{0, 0, 0}; // If out of bounds, set the pixel to black
            }
        }
    }

    return result; // Return the scaled image
}
vector<RGB> BMP::shear(vector<RGB>& rgb, int width, int height, double dx, double dy) {
    int newWidth = static_cast<int>(width + fabs(height * dx));
    int newHeight = static_cast<int>(height + fabs(width * dy));
    std::vector<RGB> result(newWidth * newHeight, RGB{0, 0, 0}); // Initialize result with new dimensions
    
    for (int y = 0; y < height; ++y) { // Iterate over each row
        for (int x = 0; x < width; ++x) { // Iterate over each column
            int new_x = round(x + dx * y); // Calculate the new x-coordinate after shearing
            int new_y = round(y + dy * x); // Calculate the new y-coordinate after shearing

            if (new_x >= 0 && new_x < newWidth && new_y >= 0 && new_y < newHeight) { // Check if the new coordinates are within the image boundaries
                result[new_y * newWidth + new_x] = rgb[y * width + x]; // Copy the original pixel to the new position
            }
        }
    }

    return result; 
}

