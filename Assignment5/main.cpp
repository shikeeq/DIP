#include"bmp.h"

int main(){
    BMP bmp;
    cout<<"Please enter the path of the image: "<<endl;
    string path;
    cin>>path;
    bmp.readBMP(path,bmp.FileHeader,bmp.InfoHeader,bmp.rgb);
    
    cout<<"Please enter the size of the kernel for mean filtering: "<<endl;
    int kernel_size;
    cin>>kernel_size;
    cout<<"Please enter the coefficient for Laplacian enhancement: "<<endl;
    int coefficient;
    cin>>coefficient;
    
    vector<RGB> rgb_mean_fitering(bmp.InfoHeader.biWidth*bmp.InfoHeader.biHeight);
    rgb_mean_fitering = bmp.mean_filtering(bmp.rgb,bmp.InfoHeader.biWidth,bmp.InfoHeader.biHeight,kernel_size);
    bmp.writeBMP("mean_filtering.bmp",bmp.FileHeader,bmp.InfoHeader,rgb_mean_fitering);
    cout<<"image mean filtering is done"<<endl;

    vector<RGB> rgb_laplacian(bmp.InfoHeader.biWidth*bmp.InfoHeader.biHeight);
    rgb_laplacian = bmp.Laplacian(bmp.rgb,bmp.InfoHeader.biWidth,bmp.InfoHeader.biHeight,coefficient);
    bmp.writeBMP("laplacian.bmp",bmp.FileHeader,bmp.InfoHeader,rgb_laplacian);
    cout<<"image laplacian is done"<<endl;
}