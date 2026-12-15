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
void blur(int height, int width, Image &image)
{
    vector<vector<Pixel>> copy = image;
	// Code for blurring
	for (int i = 0; i < height; i++)
	{
	
		for (int j = 0; j < width; j++)
		{
			int sumRed = 0, sumGreen = 0, sumBlue = 0;
			double count=0;
			//check the 3 cross 3 box of neighbors around pixel
			for(int r=i-1;r<=i+1;r++){
				for(int c=j-1;c<=j+1;c++){
					if (r >= 0 && r < height && c >= 0 && c < width){
						sumRed =sumRed+ copy[r][c].r;
						sumGreen =sumGreen+ copy[r][c].g;
						sumBlue =sumBlue+ copy[r][c].b;
						count++;
					}

						
					}

				}
				
				image[i][j].r = sumRed / count;
                image[i][j].g = sumGreen / count;
                image[i][j].g = sumBlue / count;
			}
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