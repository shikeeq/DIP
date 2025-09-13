#include"bmp.h"

int main(){
    // Read the bmp image
    BMP bmp;
    cout<<"Please enter the name of the image:"<<endl;
    string filename;
    cin>>filename;
    bmp.readBMP(filename,bmp.FileHeader,bmp.InfoHeader,bmp.rgb);

    int size;
    double sigma_d,sigma_r;
    // Get the size of kernel and sigma_d and sigma_r
    cout<<"Please enter the size of kernel"<<endl;
    cin>>size;
    cout<<"Please enter the sigma_d and sigma_r"<<endl;
    cin>>sigma_d>>sigma_r; 
    // Bilateral filter
    vector<RGB> bilteralfilter_rgb = bmp.bilateralFilter(bmp.rgb,bmp.InfoHeader.biWidth,bmp.InfoHeader.biHeight,size,sigma_d,sigma_r);

    bmp.writeBMP("bilateral_filter.bmp",bmp.FileHeader,bmp.InfoHeader,bilteralfilter_rgb);
    cout<<"Successfully!"<<endl;
}