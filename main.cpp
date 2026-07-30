#include <iostream>
#include <vector>
#include <string>
#include <cstdint>

#define STB_IMAGE_IMPLEMENTATION
#include "include/stb_image.h" // credit Sean Barett the GOAT.

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "include/stb_image_write.h" // credit Sean Barett the GOAT.

#include "Image.hpp"
#include "Energy.hpp"
#include "Seam.hpp"

bool loadImage(const std::string& filename, Image& img) {
    int w,h,c;
    unsigned char* rawData = stbi_load(filename.c_str(), &w, &h, &c, 3);
    if (!rawData) {
        std::cerr << "Error: Could not load image " << filename << std::endl;
        return false;
    }
    img.width = w;
    img.height = h;
    img.channels = 3;
    img.pixels.resize(w*h);
    for(int i=0;i<w*h;i++) img.pixels[i] = {rawData[i*3+0],rawData[i*3+1],rawData[i*3+2]};

    stbi_image_free(rawData);
    return true;
}

bool saveImage(const std::string& filename, const Image& img) {
    std::vector<uint8_t> rawData(img.width*img.height*3);
    for(int i=0;i<img.width*img.height;i++) {
        rawData[i*3+0] = img.pixels[i].r;
        rawData[i*3+1] = img.pixels[i].g;
        rawData[i*3+2] = img.pixels[i].b;
    }
    return stbi_write_png(filename.c_str(), img.width, img.height, 3, rawData.data(), img.width * 3) != 0;
}

int main(int argc, char* argv[]) {
    if(argc<4){
        std::cout << "Usage: ./seam_carver <input_path> <output_path> <target_width>" << std::endl;
        std::cout << "Example: ./seam_carver input.jpg output.png 600" << std::endl;
        return 1;
    }

    std::string inputPath = argv[1];
    std::string outputPath = argv[2];
    int targetWidth = std::stoi(argv[3]);
    Image img;
    if(!loadImage(inputPath, img)) return 1;

    if(targetWidth>=img.width){ //how someone can be that stupid tbh
        std::cerr << "Error: Target width ("<<targetWidth<<") must be smaller than original width ("<<img.width<<")."<<std::endl;
        return 1;
    }

    int toRemove = img.width-targetWidth;
    std::cout<<"Starting Seam Carving process..."<< std::endl;
    std::cout<<"Original Size: "<<img.width<<"x"<<img.height<<std::endl;
    std::cout<<"Target Size:   "<<targetWidth<<"x"<<img.height<<std::endl;
    std::cout<<"Seams to carve: "<<toRemove<<"\n"<<std::endl;

    std::vector<double> energyMap;

    // The Main Seam Carving Loop
    for(int i=0;i<toRemove;i++) {
        // 1. Recalculate energy map for updated image dimensions
        computeEnergyMap(img, energyMap);

        // 2. Extract cheapest vertical seam via DP
        std::vector<int> seam=findVerticalSeam(img.width, img.height, energyMap);

        // 3. Remove seam pixels from image
        removeVerticalSeam(img, seam);

        // Print progress every 10 seams
        if((i+1)%10==0 || i+1==toRemove) std::cout<<"\rCarved "<<(i+1)<<" / "<<toRemove<<" seams (Current Width: "<<img.width<<"px)"<<std::flush;
    }
    std::cout << "\n\nSeam carving complete!" << std::endl;
    if(saveImage(outputPath, img)) std::cout<<"Successfully saved shrunk image to: "<<outputPath<<std::endl;
    else std::cerr << "Failed to save output image!" << std::endl;

    return 0;
}