#ifndef RENDER_H
# define RENDER_H

# include <SDL2/SDL.h>
# include "../background/background.h"
# include "../camera/camera.h"

/* Draws the scene, one light ray per pixel. The surface has 32-bit pixels. */
void	render(SDL_Surface *surface, t_camera camera, const t_skybox *sky);

#endif
