#include <avif/avif.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "background.h"

#define PI 3.14159265358979323846

static double	clamp(double value, double low, double high)
{
	return (fmin(fmax(value, low), high));
}

/* Returns the decoded image (YUV), or NULL. The caller destroys it. */
static avifImage	*read_image(const char *path)
{
	avifDecoder	*decoder;
	avifImage	*image;
	avifResult	result;

	decoder = avifDecoderCreate();
	image = avifImageCreateEmpty();
	result = AVIF_RESULT_OUT_OF_MEMORY;
	if (decoder && image)
		result = avifDecoderReadFile(decoder, image, path);
	if (decoder)
		avifDecoderDestroy(decoder);
	if (result == AVIF_RESULT_OK)
		return (image);
	fprintf(stderr, "skybox: cannot read '%s': %s\n",
		path, avifResultToString(result));
	if (image)
		avifImageDestroy(image);
	return (NULL);
}

/* Converts the image to 8-bit RGB, written row after row without padding. */
static int	convert_to_rgb(const avifImage *image, t_skybox *sky)
{
	avifRGBImage	rgb;
	avifResult		result;

	memset(&rgb, 0, sizeof(rgb));
	avifRGBImageSetDefaults(&rgb, image);
	rgb.format = AVIF_RGB_FORMAT_RGB;
	rgb.depth = 8;
	rgb.rowBytes = rgb.width * 3;
	rgb.pixels = malloc((size_t)rgb.rowBytes * rgb.height);
	if (!rgb.pixels)
		return (0);
	result = avifImageYUVToRGB(image, &rgb);
	if (result != AVIF_RESULT_OK)
	{
		fprintf(stderr, "skybox: cannot convert the image: %s\n",
			avifResultToString(result));
		free(rgb.pixels);
		return (0);
	}
	*sky = (t_skybox){rgb.pixels, (int)rgb.width, (int)rgb.height};
	return (1);
}

int	skybox_load(t_skybox *sky, const char *path)
{
	avifImage	*image;
	int			loaded;

	*sky = (t_skybox){NULL, 0, 0};
	image = read_image(path);
	if (!image)
		return (0);
	loaded = convert_to_rgb(image, sky);
	avifImageDestroy(image);
	return (loaded);
}

void	skybox_destroy(t_skybox *sky)
{
	free(sky->pixels);
	*sky = (t_skybox){NULL, 0, 0};
}

/* Texel at (u, v) in [0, 1]: u wraps around east-west, v stops at the poles. */
static t_color	texel(const t_skybox *sky, double u, double v)
{
	int				column;
	int				row;
	const uint8_t	*rgb;

	column = (int)(u * sky->width) % sky->width;
	row = (int)clamp(v * sky->height, 0.0, sky->height - 1);
	rgb = sky->pixels + ((size_t)row * sky->width + column) * 3;
	return ((t_color){rgb[0] / 255.0, rgb[1] / 255.0, rgb[2] / 255.0});
}

/*
** Equirectangular mapping, +y is the north pole:
**   u = azimuth around the y axis, v = angle from the north pole.
** The left and right edges of the image do not match, so they are placed at +z,
** behind the camera.
*/
t_color	skybox_color(const t_skybox *sky, t_vec3 direction)
{
	double	azimuth;
	double	polar_angle;

	if (!sky->pixels)
		return (COLOR_BLACK);
	azimuth = atan2(-direction.x, -direction.z);
	polar_angle = acos(clamp(direction.y, -1.0, 1.0));
	return (texel(sky, (azimuth + PI) / (2.0 * PI), polar_angle / PI));
}
