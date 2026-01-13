#include "helpers.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float avg = ((float) image[i][j].rgbtBlue + (float) image[i][j].rgbtGreen +
                         (float) image[i][j].rgbtRed) /
                        3;
            BYTE new_value = round(avg);

            image[i][j].rgbtBlue = new_value;
            image[i][j].rgbtGreen = new_value;
            image[i][j].rgbtRed = new_value;
        }
    }
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE tmp;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < (width / 2); j++)
        {
            tmp = image[i][j];
            image[i][j] = image[i][width - j - 1];
            image[i][width - j - 1] = tmp;
        }
    }
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    float sumBlue;
    float sumGreen;
    float sumRed;

    int counted_cells;

    RGBTRIPLE(*copy_image)[width] = calloc(height, width * sizeof(RGBTRIPLE));
    if (*copy_image == NULL)
    {
        printf("Error\n");
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            counted_cells = 9;

            sumBlue = 0;
            sumGreen = 0;
            sumRed = 0;

            // Loop through all adjacent cells except if they are out the grid
            for (int k = -1; k < 2; k++)
            {
                for (int l = -1; l < 2; l++)
                {
                    if (((i + k >= 0) && (i + k < height)) && ((j + l >= 0) && (j + l < width)))
                    {
                        sumBlue += image[i + k][j + l].rgbtBlue;
                        sumGreen += image[i + k][j + l].rgbtGreen;
                        sumRed += image[i + k][j + l].rgbtRed;
                    }
                    else
                    {
                        counted_cells--;
                    }
                }
            }

            BYTE newBlue = round(sumBlue / counted_cells);
            BYTE newGreen = round(sumGreen / counted_cells);
            BYTE newRed = round(sumRed / counted_cells);

            copy_image[i][j].rgbtBlue = newBlue;
            copy_image[i][j].rgbtGreen = newGreen;
            copy_image[i][j].rgbtRed = newRed;
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = copy_image[i][j];
        }
    }

    

    free(copy_image);
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    float GxBlue, GyBlue;
    float GxGreen, GyGreen;
    float GxRed, GyRed;

    RGBTRIPLE(*copy_image)[width] = calloc(height, width * sizeof(RGBTRIPLE));
    if (*copy_image == NULL)
    {
        printf("Error\n");
    }

    int Gx_arr[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy_arr[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            GxBlue = 0;
            GyBlue = 0;
            GxGreen = 0;
            GyGreen = 0;
            GxRed = 0;
            GyRed = 0;

            for (int k = -1; k < 2; k++)
            {
                for (int l = -1; l < 2; l++)
                {
                    if (((i + k >= 0) && (i + k < height)) && ((j + l >= 0) && (j + l < width)))
                    {
                        GxBlue += image[i + k][j + l].rgbtBlue * Gx_arr[k + 1][l + 1];
                        GyBlue += image[i + k][j + l].rgbtBlue * Gy_arr[k + 1][l + 1];

                        GxGreen += image[i + k][j + l].rgbtGreen * Gx_arr[k + 1][l + 1];
                        GyGreen += image[i + k][j + l].rgbtGreen * Gy_arr[k + 1][l + 1];

                        GxRed += image[i + k][j + l].rgbtRed * Gx_arr[k + 1][l + 1];
                        GyRed += image[i + k][j + l].rgbtRed * Gy_arr[k + 1][l + 1];
                    }
                }
            }
            int newBlue = round(sqrt(pow(GxBlue, 2) + pow(GyBlue, 2)));
            if (newBlue > 255)
            {
                copy_image[i][j].rgbtBlue = 255;
            }
            else
            {
                copy_image[i][j].rgbtBlue = newBlue;
            }

            int newGreen = round(sqrt(pow(GxGreen, 2) + pow(GyGreen, 2)));
            if (newGreen > 255)
            {
                copy_image[i][j].rgbtGreen = 255;
            }
            else
            {
                copy_image[i][j].rgbtGreen = newGreen;
            }

            int newRed = round(sqrt(pow(GxRed, 2) + pow(GyRed, 2)));
            if (newRed > 255)
            {
                copy_image[i][j].rgbtRed = 255;
            }
            else
            {
                copy_image[i][j].rgbtRed = newRed;
            }
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            image[i][j] = copy_image[i][j];
        }
    }

    free(copy_image);
}
