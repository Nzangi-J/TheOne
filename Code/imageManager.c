#include <stddef.h>
#include <stdint.h>

typedef struct pixel
{
	uint8_t red;
	uint8_t green;
	uint8_t blue;
} Pixel;

typedef struct image
{
	int width;
	int height;
	int maxColor;
	Pixel *pixelData;
} Image;

void quantizeColors(Image *img, int factor)
{
    if (factor <= 0) return;

    int totalPixels = img->width*img->height;

    for(int i = 0; i < totalPixels; i++){
        img->pixelData[i].red = (img->pixelData[i].red/factor)*factor;
        img->pixelData[i].green = (img->pixelData[i].green/factor)*factor;
        img->pixelData[i].blue = (img->pixelData[i].blue/factor)*factor;}
}

void pixelize(Image *img, int blockSize)
{
	for(int y = 0;y < img->height;y += blockSize){
		for(int x = 0; x < img->width; x += blockSize){
		
			int sum_rcolor = 0;
			int sum_gcolor = 0;
			int sum_bcolor = 0;
			int nb_pixel = 0;
			
			for(int dy = 0;dy < blockSize;dy++){
				for(int dx = 0;dx < blockSize;dx++){
					int current_x = x + dx;
					int current_y = y + dy;

					if (current_x >= img->width || current_y >= img->height){
						continue;
					}
					
					int index = current_y * img->width + current_x;
					sum_rcolor += img->pixelData[index].red;
					sum_gcolor += img->pixelData[index].green;
					sum_bcolor += img->pixelData[index].blue;
					nb_pixel++;
				}
			}

			if(nb_pixel == 0){
				continue;
			}

			uint8_t avg_rcolor = sum_rcolor/nb_pixel;
			uint8_t avg_gcolor = sum_gcolor/nb_pixel;
			uint8_t avg_bcolor = sum_bcolor/nb_pixel;
			
			for(int dy = 0;dy < blockSize;dy++){
				for(int dx = 0;dx < blockSize;dx++){

                                        int current_x = x + dx;
                                        int current_y = y + dy;
                                        
					if (current_x >= img->width || current_y >= img->height){
                                                continue;

                                        }

                                        int index = current_y * img->width + current_x;
					img->pixelData[index].red = avg_rcolor;
					img->pixelData[index].green = avg_gcolor;
					img->pixelData[index].blue = avg_bcolor;
				}
			}
		}
	}
}

void process_image(uint8_t* pixels, int width, int height)
{
    if (pixels == NULL) return;
    if (width <= 0 || height <= 0) return;

    Image image;
    image.width = width;
    image.height = height;
    image.maxColor = 255;
    image.pixelData = (Pixel*) pixels;

    pixelize(&image,16);
    quantizeColors(&image, 64);
}
