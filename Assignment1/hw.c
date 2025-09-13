#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>  // 为了使用 memcpy

#pragma pack(push, 1)  // 确保结构体字段之间没有填充
typedef struct {
    uint16_t bfType;
    uint32_t bfSize;
    uint16_t bfReserved1;
    uint16_t bfReserved2;
    uint32_t bfOffBits;
} BMPHeader;

typedef struct {
    uint32_t biSize;
    int32_t biWidth;
    int32_t biHeight;
    uint16_t biPlanes;
    uint16_t biBitCount;
    uint32_t biCompression;
    uint32_t biSizeImage;
    int32_t biXPelsPerMeter;
    int32_t biYPelsPerMeter;
    uint32_t biClrUsed;
    uint32_t biClrImportant;
} BMPInfoHeader;

typedef struct {
    uint8_t b;
    uint8_t g;
    uint8_t r;
} RGB;

typedef struct {
    uint8_t y;
    uint8_t u;
    uint8_t v;
} YUV;
#pragma pack(pop)

// RGB -> YUV 转换
void rgb_to_yuv(RGB rgb, YUV *yuv) {
    yuv->y = (uint8_t)(0.299 * rgb.r + 0.587 * rgb.g + 0.114 * rgb.b);
    yuv->u = (uint8_t)(-0.169 * rgb.r - 0.331 * rgb.g + 0.5 * rgb.b + 128);
    yuv->v = (uint8_t)(0.5 * rgb.r - 0.419 * rgb.g - 0.081 * rgb.b + 128);
}

// YUV -> RGB 转换
void yuv_to_rgb(YUV yuv, RGB *rgb) {
    int r = (int)(yuv.y + 1.402 * (yuv.v - 128));
    int g = (int)(yuv.y - 0.344136 * (yuv.u - 128) - 0.714136 * (yuv.v - 128));
    int b = (int)(yuv.y + 1.772 * (yuv.u - 128));
    
    // 确保 RGB 值在 [0, 255] 范围内
    rgb->r = (r < 0) ? 0 : (r > 255) ? 255 : (uint8_t)r;
    rgb->g = (g < 0) ? 0 : (g > 255) ? 255 : (uint8_t)g;
    rgb->b = (b < 0) ? 0 : (b > 255) ? 255 : (uint8_t)b;
}

// BMP 文件写入
void write_bmp(const char *filename, BMPHeader header, BMPInfoHeader infoHeader, RGB *pixels) {
    FILE *file = fopen(filename, "wb");
    fwrite(&header, sizeof(BMPHeader), 1, file);
    fwrite(&infoHeader, sizeof(BMPInfoHeader), 1, file);
    fwrite(pixels, sizeof(RGB), infoHeader.biWidth * infoHeader.biHeight, file);
    fclose(file);
}

// 调整亮度，factor 是亮度调整因子
void adjust_brightness(RGB *pixels, int width, int height, float factor) {
    // 逐像素转换到YUV，修改Y分量，再转换回RGB
    for (int i = 0; i < width * height; i++) {
        YUV yuv;
        rgb_to_yuv(pixels[i], &yuv);
        
        // 修改 Y 分量来调整亮度
        float newY = yuv.y * factor;
        if (newY > 255) {
            newY = 255;
        } else if (newY < 0) {
            newY = 0;
        }

        yuv.y = (uint8_t)newY; // 转回 YUV 并确保 Y 在 [0, 255] 范围
        
        yuv_to_rgb(yuv, &pixels[i]); // 再转换回 RGB
    }
}


int main() {
    FILE *inputFile = fopen("../lenna.bmp", "rb");
    if (!inputFile) {
        printf("Error opening input BMP file.\n");
        return -1;
    }

    BMPHeader header;
    BMPInfoHeader infoHeader;
    fread(&header, sizeof(BMPHeader), 1, inputFile);
    fread(&infoHeader, sizeof(BMPInfoHeader), 1, inputFile);

    int width = infoHeader.biWidth;
    int height = infoHeader.biHeight;
    RGB *pixels = (RGB *)malloc(width * height * sizeof(RGB));
    fseek(inputFile, header.bfOffBits, SEEK_SET);
    fread(pixels, sizeof(RGB), width * height, inputFile);
    fclose(inputFile);

    // Step 2: Convert to YUV, Step 3: Extract Y (grayscale)
    uint8_t *gray = (uint8_t *)malloc(width * height);
    for (int i = 0; i < width * height; i++) {
        YUV yuv;
        rgb_to_yuv(pixels[i], &yuv);
        gray[i] = yuv.y;
    }

    // Step 4: Rearrange gray intensity to [0, 225]
    uint8_t *normalized_gray = (uint8_t *)malloc(width * height);
    for (int i = 0; i < width * height; i++) {
        normalized_gray[i] = (uint8_t)((gray[i] / 255.0) * 225);
    }

    // Step 5: Write grayscale BMP
    RGB *gray_pixels = (RGB *)malloc(width * height * sizeof(RGB));
    for (int i = 0; i < width * height; i++) {
        gray_pixels[i].r = normalized_gray[i];
        gray_pixels[i].g = normalized_gray[i];
        gray_pixels[i].b = normalized_gray[i];
    }

    write_bmp("output_gray.bmp", header, infoHeader, gray_pixels);

    // Step 6: Adjust brightness and generate two images (0.5x and 1.5x brightness)
    RGB *modified_pixels_05 = (RGB *)malloc(width * height * sizeof(RGB));
    memcpy(modified_pixels_05, pixels, width * height * sizeof(RGB));
    adjust_brightness(modified_pixels_05, width, height, 0.5f);
    write_bmp("output_brightness_0.5.bmp", header, infoHeader, modified_pixels_05);

    RGB *modified_pixels_15 = (RGB *)malloc(width * height * sizeof(RGB));
    memcpy(modified_pixels_15, pixels, width * height * sizeof(RGB));
    adjust_brightness(modified_pixels_15, width, height, 1.5f);
    write_bmp("output_brightness_1.5.bmp", header, infoHeader, modified_pixels_15);



    // Cleanup
    free(pixels);
    free(gray);
    free(normalized_gray);
    free(gray_pixels);
    free(modified_pixels_05);
    free(modified_pixels_15);

    return 0;
}
