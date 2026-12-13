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
void reflect(int height, int width, vector<vector<RGBTRIPLE>> &image)
{
    for (int i = 0; i < height; i++) {
    	for (int j = 0; j < width/2; j++) {
	    RGBTRIPLE temp = image[i][j];
	    image[i][j] = image[i][width - 1- j];
	    image[i][width - 1 - j] = temp; 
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
}
