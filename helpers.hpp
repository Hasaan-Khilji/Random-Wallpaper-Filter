#pragma once

#include <vector>
#include "bmp.h"

using namespace std;

// Convert image to grayscale
void grayscale(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Flip image horizontally
void fliph(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Flip image vertically
void flipv(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Mirror left half of image to the right
void mirrorl(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Mirror left half of image to the right
void mirrorr(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Mirror left half of image to the right
void mirroru(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Mirror left half of image to the right
void mirrord(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Detect edges
void edges(int height, int width, vector<vector<RGBTRIPLE>> &image);

// Blur image
void blur(int height, int width, vector<vector<RGBTRIPLE>> &image);

