#include "helpers.h"

#include <math.h>

int custom_round(float num)
{
    // 255를 cap으로 정한다.
    // 그리고 round함수를 적용해, 
    // 정수를 반환한다.
    if (num>255.0)
    {
        num = 255.0;
    }

    return round(num);
}

void copy_image(int height, int width, RGBTRIPLE source[height][width], RGBTRIPLE copy[height][width])
{
    for(int r=0; r<height; r++)
    {
        for(int c=0; c<width; c++)
        {
            copy[r][c] = source[r][c];
        }
    }

    return ;
}

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    // image에 새로 계산된 gray색깔에 맞게 pixel에 값을 넣어준다.
    // avgPixel 값이 회색의 진하기를 결정한다.
    for(int r=0; r<height; r++)
    {
        for(int c=0; c<width; c++)
        {
            RGBTRIPLE rgbval = image[r][c];
            
            // 명암 처리를 위해서 진하기를 반영한 avg value를 찾는다.            
            int avgVal = (rgbval.rgbtBlue + rgbval.rgbtGreen + rgbval.rgbtRed) / 3;
       
            rgbval.rgbtBlue = avgVal;
            rgbval.rgbtGreen = avgVal;
            rgbval.rgbtRed = avgVal;
            
            image[r][c] = rgbval;
        }
    }

    return;
};

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for(int r=0; r<height; r++)
    {
        for(int c=0; c<width; c++)
        {
            // 이미지 내 각 픽셀값을 sepia 색깔을 입혀서 처리한다.
            RGBTRIPLE rgbval = image[r][c];

            int red =  rgbval.rgbtRed;
            int green = rgbval.rgbtGreen;
            int blue = rgbval.rgbtBlue;
            
            int sepia_red = custom_round(.393 * red + .769 * green + .189 * blue);
            int sepia_green = custom_round(.349 * red + .686 * green + .168 * blue);
            int sepia_blue = custom_round(.272 * red + .534 * green + .131 * blue);
            
            rgbval.rgbtRed = sepia_red;
            rgbval.rgbtGreen = sepia_green;
            rgbval.rgbtBlue = sepia_blue;

            image[r][c] = rgbval;
        }
    }

    return;
}

// Reflect image horizontally
// 좌우 대칭을 바꿔준다.
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Original Image를 저장하기 위한 배열 선언.
    RGBTRIPLE original_image[height][width];;
    
    for(int r=0; r<height; r++)
    {
        for(int c=0; c<width; c++)
        {
            original_image[r][c] = image[r][c];
        }
    }

    // 같은 행에 대해서 width - 1에서 떨어진만큼 원본 이미지의 pixel을 배정한다.
    for(int r=0; r<height; r++)
    {
        for(int c=0; c < width; c++)
        {
            RGBTRIPLE org_rgbVal = original_image[r][c];

            image[r][c] = original_image[r][width - 1 - c];
        }
    }

    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    // effect of blurring or softening of an image
    // implement box blur
    // 가운데 pixel값 기준으로 
    // 주변 3*3에 대한 average pixel을 기준으로 정한다.
    RGBTRIPLE copied_image[height][width];

    copy_image(height, width, image, copied_image);

    // 자기 자신을 포함한 9개의 칸에 대한 픽셀 값의 평균을 구한다.
    // int dr[] = {-1,1,0,0,0, -1,-1, 1, 1 };
    // int dc[] = {0,0,-1,1,0, -1, 1,-1,1 };
    for(int r=0; r<height; r++)
    {
        for(int c=0; c<width; c++)
        {   
            // 원본 그림에서 각 자리에서 pixel값의 평균 값을 구한다.
            int avg_red = 0;
            int avg_green=0;
            int avg_blue =0;
            
            // blur의 효과를 극대화하기 위해 더 넓은 범위를 잡아서 평균값을 대입.
            int count = 0;
            for(int dr=-3; dr<=3; dr++)
            {
                for(int dc=-3; dc<=3; dc++)
                {
                    int nr = r + dr;
                    int nc = c + dc;

                    if(nr<0 || nr>=height || nc<0 || nc>=width) continue;

                    RGBTRIPLE peripheral = copied_image[nr][nc];
                    
                    int peri_red = peripheral.rgbtRed;
                    int peri_green = peripheral.rgbtGreen;
                    int peri_blue = peripheral.rgbtBlue;
                    
                    avg_red+=peri_red;
                    avg_green+=peri_green;
                    avg_blue+=peri_blue;
                    
                    count++;
                }
            }
            avg_red = custom_round(avg_red/count);
            avg_green = custom_round(avg_green/count);
            avg_blue = custom_round(avg_blue/count);

            // 현재 위치에 계산된 평균 픽셀 값(RGB)을 넣어준다.
            RGBTRIPLE curr_pixel = image[r][c];

            curr_pixel.rgbtRed = avg_red;
            curr_pixel.rgbtGreen = avg_green;
            curr_pixel.rgbtBlue = avg_blue;

            image[r][c] = curr_pixel;
        }

    }
    return;
}
