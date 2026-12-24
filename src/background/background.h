#ifndef BACKGROUND_H
# define BACKGROUND_H

# include <stdint.h>
# include "../color/color.h"
# include "../math/vec3.h"

/* The sky around the scene: an equirectangular image, 3 bytes (RGB) per texel. */
typedef struct s_skybox
{
	uint8_t	*pixels;	/* NULL when no image is loaded: the sky is black */
	int		width;
	int		height;
}	t_skybox;

/* Loads an AVIF image. Returns 1 on success; on failure 0 and an empty sky. */
int		skybox_load(t_skybox *sky, const char *path);
void	skybox_destroy(t_skybox *sky);

/* Colour of the sky in a direction, which must be normalised. */
t_color	skybox_color(const t_skybox *sky, t_vec3 direction);

#endif
