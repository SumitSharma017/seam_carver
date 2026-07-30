#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <vector>
#include <string>
#include <iostream>
#include <cstdint>

// Single pixel with RGB channels
struct RGB {
    uint8_t r, g, b;
};

class Image {
public:
    int width=0;
    int height=0;
    int channels = 3; // RGB
    std::vector<RGB> pixels;

    Image() = default;

    Image(int w, int h) : width(w), height(h), pixels(w*h, {0, 0, 0}) {}

    // Fast 1D flattened index mapping: (x, y) -> index
    inline RGB& at(int x, int y) {
        return pixels[y*width+x];
    }

    inline const RGB& at(int x, int y) const {
        return pixels[y*width+x];
    }

    // Safely handles border wrapping for gradient calculations
    inline const RGB& atWrapped(int x, int y) const {
        int wx = (x + width) % width;
        int wy = (y + height) % height;
        return pixels[wy*width+wx];
    }

    // Remove a single pixel from row 'y' at column 'x'
    void removePixelAt(int x, int y) {
        int index=y*width+x;
        pixels.erase(pixels.begin() + index);
    }
};

#endif