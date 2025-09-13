#include "bmp.h"
using namespace std;

int BMP::bound (int pixel) {
    if(pixel < 0){
        return 0;
    }
    else if(pixel > 255){
        return 255;
    }
    return pixel;
}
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

// Mean Filtering
vector<RGB> BMP::mean_filtering(vector<RGB> &rgb ,int width , int height, int kernel_size){
    // Make sure kernel size is odd
    if(kernel_size %2 == 0){
        cerr << "Kernel size must be odd" << endl;
        return rgb;
    }

    int half_kernel_size = kernel_size / 2;
    vector<RGB> filtered_rgb(width * height);
    filtered_rgb = rgb;
    
    // loop through each pixel
    for(int y=half_kernel_size; y<height-half_kernel_size; ++y){
        for(int x=half_kernel_size; x<width-half_kernel_size; ++x){
            int red_sum = 0, green_sum = 0, blue_sum = 0;
            for(int j=-half_kernel_size; j<=half_kernel_size; ++j){
                for(int i=-half_kernel_size; i<=half_kernel_size; ++i){
                    int pixel_index = (y+j) * width + (x+i);
                    red_sum += rgb[pixel_index].rgbRed;
                    green_sum += rgb[pixel_index].rgbGreen;
                    blue_sum += rgb[pixel_index].rgbBlue;
                }
            }
            // Calculate the mean and bound the values
            filtered_rgb[(y-half_kernel_size) * width + (x-half_kernel_size)].rgbRed = bound(red_sum / (kernel_size * kernel_size));
            filtered_rgb[(y-half_kernel_size) * width + (x-half_kernel_size)].rgbGreen = bound(green_sum / (kernel_size * kernel_size));
            filtered_rgb[(y-half_kernel_size) * width + (x-half_kernel_size)].rgbBlue = bound(blue_sum / (kernel_size * kernel_size));
        }
    }
    return filtered_rgb;
};

// Laplacian Enhancement
vector<RGB> BMP::Laplacian(vector<RGB> &rgb ,int width , int height,double c){
    vector<RGB> Laplacian_enhancement(width * height);
    Laplacian_enhancement = rgb;
    // loop through each pixel
    for(int y=1; y<height-1; ++y){
        for(int x=1; x<width-1; ++x){
            // Calculate the Laplacian enhancement for each color channel(Select up\down\left\right four pixels)
            int index_up= (y-1) * width + x;
            int index_down= (y+1) * width + x;
            int index_left= y * width + (x-1);
            int index_right= y * width + (x+1);
            int index_center= y * width + x;
            // Calculate the Laplacian enhancement for each color channel
            int enhance_red=static_cast<int>(-(rgb[index_up].rgbRed) - (rgb[index_down].rgbRed) - (rgb[index_left].rgbRed) - (rgb[index_right].rgbRed) + 4 * (rgb[index_center].rgbRed));
            int enhance_green=static_cast<int>(-(rgb[index_up].rgbGreen) - (rgb[index_down].rgbGreen) - (rgb[index_left].rgbGreen) - (rgb[index_right].rgbGreen) + 4 * (rgb[index_center].rgbGreen));
            int enhance_blue=static_cast<int>(-(rgb[index_up].rgbBlue) - (rgb[index_down].rgbBlue) - (rgb[index_left].rgbBlue) - (rgb[index_right].rgbBlue) + 4 * (rgb[index_center].rgbBlue));
            // Calculate the r\g\b values
            Laplacian_enhancement[index_center].rgbRed= bound(enhance_red * c + rgb[index_center].rgbRed);
            Laplacian_enhancement[index_center].rgbGreen= bound(enhance_green * c + rgb[index_center].rgbGreen);
            Laplacian_enhancement[index_center].rgbBlue= bound(enhance_blue * c + rgb[index_center].rgbBlue);
        }
    }
    return Laplacian_enhancement;
}