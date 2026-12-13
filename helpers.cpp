#include "helpers.hpp"
#include <cmath>

// Convert image to grayscale
void grayscale(int height, int width, vector<vector<RGBTRIPLE>> &image)
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
	    // Calculate average of RGB
	    int avg = round((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);
	    
	    // Change RGB values to average
	    image[i][j].rgbtRed = avg;
	    image[i][j].rgbtGreen = avg;
	    image[i][j].rgbtBlue = avg;
	}
    }
}

// Reflect image horizontally
void fliph(int height, int width, vector<vector<RGBTRIPLE>> &image)
{
    for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
			RGBTRIPLE temp = image[i][j];
			image[i][j] = image[i][width - 1- j];
			image[i][width - 1 - j] = temp; 
		}
    }
}

// Flip image vertically
void flipv(int height, int width, vector<vector<RGBTRIPLE>> &image) {
	for (int i = 0; i < height/2; i++) {
    	for (int j = 0; j < width; j++) {
			RGBTRIPLE temp = image[i][j];
			image[i][j] = image[height - 1 - i][j];
			image[height - 1 - i][j] = temp; 
		}
    }
}

// Mirror left half of image to the right
void mirrorl(int height, int width, vector<vector<RGBTRIPLE>> &image) {
	for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
			image[i][j] = image[i][width - 1- j];
		}
    }
}

// Mirror left half of image to the right
void mirrorr(int height, int width, vector<vector<RGBTRIPLE>> &image) {
	for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
			image[i][width - 1- j] = image[i][j];
		}
    }
}

// Mirror left half of image to the right
void mirroru(int height, int width, vector<vector<RGBTRIPLE>> &image) {
	for (int i = 0; i < height/2; i++) {
    	for (int j = 0; j < width; j++) {
			image[height - 1 - i][j] = image[i][j];
		}
    }
}

// Mirror left half of image to the right
void mirrord(int height, int width, vector<vector<RGBTRIPLE>> &image) {
	for (int i = 0; i < height/2; i++) {
    	for (int j = 0; j < width; j++) {
			image[i][j] = image[height - 1 - i][j];
		}
    }
}


// Blur image
void blur(int height, int width, vector<vector<RGBTRIPLE>> &image)
{
    // Code for blurring
}

// Detect edges
void edges(int height, int width, vector<vector<RGBTRIPLE>> &image)
{
    // Code for Edging
	vector<vector<RGBTRIPLE>> original(height, vector<RGBTRIPLE>(width));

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
					Gy_red += original[k][l].rgbtRed * G_y[counter];
					Gy_blue += original[k][l].rgbtBlue * G_y[counter];
					Gy_green += original[k][l].rgbtGreen * G_y[counter];
					Gx_red += original[k][l].rgbtRed * G_x[counter];
					Gx_blue += original[k][l].rgbtBlue * G_x[counter];
					Gx_green += original[k][l].rgbtGreen * G_x[counter];
					}
					counter++;
				}
			}
			
			//exception for if the color value is outside the maximum
			int magicians_red = sqrt(pow(Gy_red,2) + pow(Gx_red, 2));
			if(magicians_red>255)
			magicians_red=255;

			image[i][j].rgbtRed = magicians_red;


			int all_blue = sqrt(pow(Gy_blue,2) + pow(Gx_blue, 2));
			if(all_blue >255)
			all_blue =255;

			image[i][j].rgbtBlue = all_blue;


			int hierophant_green = sqrt(pow(Gy_green,2) + pow(Gx_green, 2));
			if(hierophant_green>255)
			hierophant_green =255;

			image[i][j].rgbtGreen = hierophant_green;
		
		}

	}

}
