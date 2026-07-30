#ifndef ENERGY_HPP
#define ENERGY_HPP

#include <vector>
#include <cmath>
#include <algorithm>
#include "Image.hpp"

// Computes the dual-gradient energy map for the entire image
inline void computeEnergyMap(const Image& img, std::vector<double>& energyMap) {
    int w = img.width;
    int h = img.height;
    energyMap.resize(w * h);

    for(int y=0;y<h;y++) {
        for(int x=0;x<w;x++) {
            // Get neighbors safely using atWrapped
            const RGB& left   = img.atWrapped(x-1,y);
            const RGB& right  = img.atWrapped(x+1,y);
            const RGB& top    = img.atWrapped(x,y-1);
            const RGB& bottom = img.atWrapped(x,y+1);

            // Horizontal color differences
            double rx = right.r-left.r;
            double gx = right.g-left.g;
            double bx = right.b-left.b;
            double deltaX2 = rx*rx + gx*gx + bx*bx;

            // Vertical color differences
            double ry = bottom.r-top.r;
            double gy = bottom.g-top.g;
            double by = bottom.b-top.b;
            double deltaY2 = ry*ry + gy*gy + by*by;

            // Total energy value for pixel (x, y)
            energyMap[y*w+x] = std::sqrt(deltaX2+deltaY2);
        }
    }
}

// Helper to save the energy map as a viewable grayscale image for debugging, example - energy_out.png
inline Image energyToGrayscaleImage(const Image& img, const std::vector<double>& energyMap) {
    Image result(img.width, img.height);
    double maxEnergy = 0.0;
    for(double e : energyMap) {
        if(e>maxEnergy) maxEnergy=e;
    }
    if(maxEnergy == 0.0) maxEnergy = 1.0; // Avoid division by zero
    for(int i=0;i<img.width*img.height;i++) {
        uint8_t normalized = static_cast<uint8_t>((energyMap[i] / maxEnergy) * 255.0);
        result.pixels[i] = {normalized, normalized, normalized};
    }
    return result;
}

#endif