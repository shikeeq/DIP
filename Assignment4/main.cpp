#include "bmp.h"
using namespace std;
#include<cmath>
int main() {
    BMP bmp;
    string filename;
    double degree; // Variable to store the rotation angle
    int dx_translate, dy_translate; // Variables for translation (dx and dy)
    double dx_shear, dy_shear; // Variables for shearing (dx and dy)
    double coefficient_X = 2, coefficient_Y = 2; // Scaling coefficients for X and Y axes

    cout << "Please enter the name of the file: " << endl;
    cin >> filename;

    // Read the BMP file into memory
    if (!bmp.readBMP(filename, bmp.FileHeader, bmp.InfoHeader, bmp.rgb)) {
        cerr << "Error reading the file" << endl; 
        return 1;
    }

    // Prompt the user to enter the rotation angle
    cout << "Please enter the degree of rotation: " << endl;
    cin >> degree;

    // Prompt the user to enter translation parameters (dx and dy)
    cout << "Please enter the dx and dy for translate: " << endl;
    cin >> dx_translate >> dy_translate;

    // Prompt the user to enter scaling coefficients (coefficient_X and coefficient_Y)
    cout << "Please enter the coefficient_X and coefficient_Y for scale: " << endl;
    cin >> coefficient_X >> coefficient_Y;

    // Prompt the user to enter shearing parameters (dx and dy)
    cout << "Please enter the dx and dy for shear: " << endl;
    cin >> dx_shear >> dy_shear;

    // Perform mirroring operations (horizontal and vertical)
    vector<RGB> mirror_X = bmp.mirror(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, 1, -1); // Horizontal mirror
    vector<RGB> mirror_Y = bmp.mirror(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, -1, 1); // Vertical mirror
    bmp.writeBMP("mirror_X.bmp", bmp.FileHeader, bmp.InfoHeader, mirror_X); 
    bmp.writeBMP("mirror_Y.bmp", bmp.FileHeader, bmp.InfoHeader, mirror_Y); 

    

    // Perform translation based on the user-provided dx and dy
    vector<RGB> translate = bmp.translate(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, dx_translate, dy_translate);
    bmp.writeBMP("translate.bmp", bmp.FileHeader, bmp.InfoHeader, translate);

    // Perform shearing based on the user-provided dx and dy
    int newWidth, newHeight, height, width;
    width = bmp.InfoHeader.biWidth;
    height = bmp.InfoHeader.biHeight;
    newWidth = static_cast<int>(width + fabs(height * dx_shear));
    newHeight = static_cast<int>(height + fabs(width * dy_shear));
    vector<RGB> shear = bmp.shear(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, dx_shear, dy_shear);
    bmp.InfoHeader.biWidth = newWidth;
    bmp.InfoHeader.biHeight = newHeight;
    bmp.writeBMP("shear.bmp", bmp.FileHeader, bmp.InfoHeader, shear);
    bmp.InfoHeader.biWidth = width; // Reset to original width for subsequent operations
    bmp.InfoHeader.biHeight = height; // Reset to original height for subsequent operations
    
    // Perform rotation based on the user-provided angle
    bmp.calculateRotatedDimensions(bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, degree, newWidth, newHeight);
    vector<RGB> rotate = bmp.rotate(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, degree);
    bmp.InfoHeader.biWidth = newWidth;
    bmp.InfoHeader.biHeight = newHeight;
    bmp.writeBMP("rotate.bmp", bmp.FileHeader, bmp.InfoHeader, rotate);
    bmp.InfoHeader.biWidth = width; // Reset to original width for subsequent operations
    bmp.InfoHeader.biHeight = height; // Reset to original height for subsequent operations

    // Perform scaling based on the user-provided coefficients
    vector<RGB> scale = bmp.scale(bmp.rgb, bmp.InfoHeader.biWidth, bmp.InfoHeader.biHeight, coefficient_X, coefficient_Y); // adjust the image scale
    bmp.InfoHeader.biWidth = static_cast<int>(bmp.InfoHeader.biWidth * coefficient_X);
    bmp.InfoHeader.biHeight = static_cast<int>(bmp.InfoHeader.biHeight * coefficient_Y);
    bmp.writeBMP("scale.bmp", bmp.FileHeader, bmp.InfoHeader, scale);

    return 0; 
}