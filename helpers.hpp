// helpers.hpp
#pragma once

#include <cstdint>
#include <vector>

struct Pixel {
    uint8_t r;
    uint8_t g;
    uint8_t b;
};

using Image = std::vector<std::vector<Pixel>>;

void grayscale(int height, int width, Image &image);
void blur(int height, int width, Image &image);
void edges(int height, int width, Image &image);
void fliph(int height, int width, Image &image);
void flipv(int height, int width, Image &image);
void mirroru(int height, int width, Image &image);
void mirrord(int height, int width, Image &image);
void mirrorr(int height, int width, Image &image);
void mirrorl(int height, int width, Image &image);
void nofilter(int height, int width, Image &image);