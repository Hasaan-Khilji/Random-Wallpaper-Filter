#include "helpers.hpp"
#include <cmath>
#include <vector>
#include <algorithm>

using namespace std;

// Convert image to grayscale
void grayscale(int height, int width, Image &image)
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
	    // Calculate average of RGB
	    int avg = round((image[i][j].r + image[i][j].g + image[i][j].b) / 3.0);
	    
	    // Change RGB values to average
	    image[i][j].r = avg;
	    image[i][j].g = avg;
	    image[i][j].b = avg;
	}
    }
}

// Reflect image horizontally
void fliph(int height, int width, Image &image)
{
    for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
			Pixel temp = image[i][j];
			image[i][j] = image[i][width - 1- j];
			image[i][width - 1 - j] = temp; 
		}
    }
}

// Flip image vertically
void flipv(int height, int width, Image &image) {
	for (int i = 0; i < height/2; i++) {
    	for (int j = 0; j < width; j++) {
			Pixel temp = image[i][j];
			image[i][j] = image[height - 1 - i][j];
			image[height - 1 - i][j] = temp; 
		}
    }
}

// Mirror right half of image to the left
void mirrorr(int height, int width, Image &image) {
	for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
			image[i][j] = image[i][width - 1- j];
		}
    }
}

// Mirror left half of image to the right
void mirrorl(int height, int width, Image &image) {
	for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
			image[i][width - 1- j] = image[i][j];
		}
    }
}

// Mirror upper half of image to the lower
void mirroru(int height, int width, Image &image) {
	for (int i = 0; i < height/2; i++) {
    	for (int j = 0; j < width; j++) {
			image[height - 1 - i][j] = image[i][j];
		}
    }
}

// Mirror lower half of image to the upper
void mirrord(int height, int width, Image &image) {
	for (int i = 0; i < height/2; i++) {
    	for (int j = 0; j < width; j++) {
			image[i][j] = image[height - 1 - i][j];
		}
    }
}


// Blur image
// Helper: Runs one horizontal + one vertical sliding-window box blur pass
void boxBlurPass(int height, int width, vector<vector<Pixel>> &src, vector<vector<Pixel>> &temp, int r)
{
    if (r < 1) return;
    int windowSize = 2 * r + 1;
    int halfWindow = windowSize / 2; // Used for fast integer rounding

    // PASS 1: Horizontal Sliding Window (src -> temp)
    for (int i = 0; i < height; i++)
    {
        long sumRed = 0, sumGreen = 0, sumBlue = 0;

        for (int l = -r; l <= r; l++)
        {
            int idx = max(0, min(width - 1, l));
            sumRed += src[i][idx].r;
            sumGreen += src[i][idx].g;
            sumBlue += src[i][idx].b;
        }

        for (int j = 0; j < width; j++)
        {
            temp[i][j].r = (sumRed + halfWindow) / windowSize;
            temp[i][j].g = (sumGreen + halfWindow) / windowSize;
            temp[i][j].b = (sumBlue + halfWindow) / windowSize;

            int enterIdx = min(width - 1, j + r + 1);
            int leaveIdx = max(0, j - r);

            sumRed   += src[i][enterIdx].r - src[i][leaveIdx].r;
            sumGreen += src[i][enterIdx].g - src[i][leaveIdx].g;
            sumBlue  += src[i][enterIdx].b - src[i][leaveIdx].b;
        }
    }

    // PASS 2: Vertical Sliding Window (temp -> src)
    for (int j = 0; j < width; j++)
    {
        long sumRed = 0, sumGreen = 0, sumBlue = 0;

        for (int k = -r; k <= r; k++)
        {
            int idx = max(0, min(height - 1, k));
            sumRed += temp[idx][j].r;
            sumGreen += temp[idx][j].g;
            sumBlue += temp[idx][j].b;
        }

        for (int i = 0; i < height; i++)
        {
            src[i][j].r = (sumRed + halfWindow) / windowSize;
            src[i][j].g = (sumGreen + halfWindow) / windowSize;
            src[i][j].b = (sumBlue + halfWindow) / windowSize;

            int enterIdx = min(height - 1, i + r + 1);
            int leaveIdx = max(0, i - r);

            sumRed   += temp[enterIdx][j].r - temp[leaveIdx][j].r;
            sumGreen += temp[enterIdx][j].g - temp[leaveIdx][j].g;
            sumBlue  += temp[enterIdx][j].b - temp[leaveIdx][j].b;
        }
    }
}

// Main Function: Fast Gaussian Blur via 3 Box Blur Passes
void blur(int height, int width, Image &image)
{
    double strength = 0.015; // Noticeable blur on both thumbnails and 1080p/4K wallpapers
    int D = min(height, width);
    double sigma = max(1.0, D * strength); // Guarantee at least sigma = 1.0 (wl >= 3, r >= 1)

    // Calculate the 3 box widths for a 3-pass Gaussian approximation
    int n = 3;
    double wIdeal = sqrt((12.0 * sigma * sigma / n) + 1.0);
    int wl = floor(wIdeal);
    if (wl % 2 == 0) wl--; // Must be odd
    if (wl < 3) wl = 3;    // Ensure radius r >= 1 so boxBlurPass never no-ops
    int wu = wl + 2;

    double mIdeal = (12.0 * sigma * sigma - n * wl * wl - 4.0 * n * wl - 3.0 * n) / (-4.0 * wl - 4.0);
    int m = max(0, min(n, static_cast<int>(round(mIdeal))));

    // Allocate the temporary buffer only once
    vector<vector<Pixel>> temp(height, vector<Pixel>(width));

    // Run the 3 passes
    for (int pass = 0; pass < n; pass++)
    {
        int boxWidth = (pass < m) ? wl : wu;
        int r = (boxWidth - 1) / 2;
        boxBlurPass(height, width, image, temp, r);
    }
}


// Detect edges
void edges(int height, int width, Image &image)
{
    // Code for Edging
	Image original(height, vector<Pixel>(width));

	//making a copy of the original image array for reference
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			original[i][j] = image[i][j];
		}
    }

	//initializing kernels
	int G_x[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
	int G_y[9] = {-1, -2, -1, 0, 0, 0, 1, 2, 1};

	//iterating over every individual pixel
	for(int i = 0; i < height; i++){
		for(int j = 0; j < width; j++){
		
			//intializing Gx and Gy variables for individual colors
			int Gx_red = 0, Gy_red = 0, Gx_blue = 0, Gy_blue = 0, Gx_green = 0, Gy_green = 0;
			int counter = 0; //intializing counter

			//iterating over the 3x3 grid surrounding each individual pixel
			for(int k = i - 1; k <= i + 1; k++){
				for(int l = j - 1; l <= j + 1; l++){

					//ignoring the non-existant pixels
					if (!(k < 0 || k >= height || l < 0 || l >= width))
                    {
					Gy_red += original[k][l].r * G_y[counter];
					Gy_blue += original[k][l].b * G_y[counter];
					Gy_green += original[k][l].g * G_y[counter];
					Gx_red += original[k][l].r * G_x[counter];
					Gx_blue += original[k][l].b * G_x[counter];
					Gx_green += original[k][l].g * G_x[counter];
					}
					counter++;
				}
			}
			
			//exception for if the color value is outside the maximum
			int magicians_red = round(sqrt(Gy_red * Gy_red + Gx_red * Gx_red));
			if(magicians_red>255)
			magicians_red=255;

			image[i][j].r = magicians_red;


			int all_blue = round(sqrt(Gy_blue * Gy_blue + Gx_blue * Gx_blue));
			if(all_blue >255)
			all_blue =255;

			image[i][j].b = all_blue;


			int hierophant_green = round(sqrt(Gy_green * Gy_green + Gx_green * Gx_green));
			if(hierophant_green>255)
			hierophant_green =255;

			image[i][j].g = hierophant_green;
		
		}

	}

}

void nofilter(int height, int width, Image &image)
{
	// Do nothing
}