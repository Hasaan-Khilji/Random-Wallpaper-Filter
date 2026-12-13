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
	int G_x[9] = {-1, 0, 1, -2, 0, 2, -1, 0, 1};
	int G_y[9] = {-1, -2, -1, 0, 0,0, 1, 2, 1};
	int Gx_red = 0, Gy_red = 0, Gx_blue = 0, Gy_blue = 0, Gx_green = 0, Gy_green = 0;
    // Code for Edging
	vector<vector<RGBTRIPLE>> original(height, vector<RGBTRIPLE>(width));
	 for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
	    original[i][j] = image[i][j];
	}
    }
	for(int i =0; i< height; i++){
		for(int j=0; j< width; j++){
			int counter = 0;
			for(int k =-1; k<=1; k++){
				for(int l=-1; l<=1; l++){
					Gy_red += original[k][l].rgbtRed*G_y[counter];
					Gy_blue += original[k][l].rgbtBlue*G_y[counter];
					Gy_green += original[k][l].rgbtGreen*G_y[counter];
					Gx_red += original[k][l].rgbtRed*G_x[counter];
					Gx_blue += original[k][l].rgbtBlue*G_x[counter];
					Gx_green += original[k][l].rgbtGreen*G_x[counter];
					counter++;
				}
			}
			Gy_red /= 9;
			Gy_blue /= 9;
			Gy_green /= 9;
			Gx_red /= 9;
			Gx_blue /=9;
			Gx_green /= 9;
			image[i][j].rgbtRed = sqrt(pow(Gy_red,2)+ pow(Gx_red, 2));
			image[i][j].rgbtBlue = sqrt(pow(Gy_blue,2)+ pow(Gx_blue, 2));
			image[i][j].rgbtGreen = sqrt(pow(Gy_green,2)+ pow(Gx_green, 2));
		}

	}

}
