#ifndef SEAM_HPP
#define SEAM_HPP

#include <vector>
#include <algorithm>
#include <limits>
#include "Image.hpp"

// Computes the DP matrix and returns a vector of x-coordinates (one per row) representing the minimum energy vertical seam
inline std::vector<int> findVerticalSeam(int width, int height, const std::vector<double>& energyMap) {
    int w=width;
    int h=height;
    // DP table storing accumulated minimum energy path
    std::vector<double> dp(w*h, 0.0);

    // Initialize top row
    for(int x=0;x<w;x++) dp[x]=energyMap[x];

    // Fill DP table row by row from top to bottom
    for(int y=1;y<h;y++) {
        for(int x=0;x<w;x++){
            double currentEnergy = energyMap[y*w+x];
            double minParent = dp[(y-1)*w+x]; // Parent candidate 1: Straight up
            if(x>0) minParent = std::min(minParent, dp[(y-1)*w+(x-1)]); // Parent candidate 2: Up-Left
            if(x<w-1) minParent = std::min(minParent, dp[(y-1)*w+(x+1)]); // Parent candidate 3: Up-Right

            dp[y*w+x] = currentEnergy+minParent;
        }
    }
    // Backtracking: Find the minimum energy pixel in the bottom row
    int minCol=0;
    double minEnergy=std::numeric_limits<double>::max();
    
    for(int x=0;x<w;x++) {
        if(dp[(h-1)*w+x]<minEnergy){
            minEnergy=dp[(h-1)*w+x];
            minCol=x;
        }
    }

    // Trace path upward to extract seam
    std::vector<int> seam(h);
    seam[h-1]=minCol;

    for(int y=h-2;y>=0;y--) {
        int prevX=seam[y+1];
        int bestX=prevX;
        double bestVal = dp[y*w+prevX];

        // Check Up-Left parent
        if (prevX>0 && dp[y*w+(prevX-1)]<bestVal) {
            bestVal=dp[y*w+(prevX-1)];
            bestX=prevX-1;
        }

        // Check Up-Right parent
        if (prevX<w-1 && dp[y*w+(prevX+1)]<bestVal) {
            bestVal=dp[y*w+(prevX+1)];
            bestX=prevX+1;
        }
        seam[y] = bestX;
    }
    return seam;
}

// Visualizing helper: Draws a red vertical line along the seam path for debugging eg - seam_out.png (see near right hand a red line)
inline Image drawSeamOnImage(const Image& img, const std::vector<int>& seam) {
    Image result=img;
    for(int y=0;y<img.height;y++) {
        int seamX = seam[y];
        result.at(seamX, y)={255, 0, 0}; //red
    }
    return result;
}

// Removes a vertical seam from the image, shrinking its width by 1, most important function tbh
inline void removeVerticalSeam(Image& img, const std::vector<int>& seam) {
    int oldW=img.width;
    int newW=oldW-1;
    int h=img.height;
    std::vector<RGB> newPixels(newW*h);

    for(int y=0;y<h;y++){
        int seamX=seam[y];
        int newCol=0;
        for(int x=0;x<oldW;x++) {
            // Skip the pixel located on the seam
            if(x==seamX) continue;
            newPixels[y*newW+newCol]=img.at(x, y);
            newCol++;
        }
    }
    img.width=newW;
    img.pixels=std::move(newPixels); // Ultra-fast memory pointer swap, zooooommmmm
}

#endif