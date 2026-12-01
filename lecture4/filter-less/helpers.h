#include "bmp.h"

// RGB값 기준으로 주어진 크기의 그림에 대한 색깔 처리를, 
// 이미지 배열 높이, 너비 내 실행한다.

// 각 BGR 순으로 입력 돼 있는 숫자를 기준으로, 
// gray, sepia, reflect, blur 알고리즘을 완성해라.

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width]);

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width]);

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width]);

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width]);
