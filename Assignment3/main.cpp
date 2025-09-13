#include "bmp.h"

int main() {
    string filename;
    cout << "Enter the file name:" << endl;
    cin >> filename;

    BMP bmp;
    //read the BMP file
    if (!bmp.readBMP(filename, bmp.FileHeader, bmp.InfoHeader, bmp.rgb)) {
        cerr << "Failed to read the BMP file" << endl;
        return 1;
    }

    // Apply logarithmic transformation 
    vector<RGB> rgb_logarthmic = bmp.logarthmic(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight);

    // Perform histogram equalization 
    vector<RGB> rgb_historgram = bmp.histogramEq(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight);

    // Write the processed image (logarithmic) 
    bmp.writeBMP("logarthmic.bmp", bmp.FileHeader, bmp.InfoHeader, rgb_logarthmic);

    // Write the processed image (histogram equalized) 
    bmp.writeBMP("histogram.bmp", bmp.FileHeader, bmp.InfoHeader, rgb_historgram);

    return 0;
}
