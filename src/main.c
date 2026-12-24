#include <SDL2/SDL.h>
#include <stdio.h>
#include "background/background.h"
#include "camera/camera.h"
#include "render/render.h"

#define WIDTH			800
#define HEIGHT			600
#define FIELD_OF_VIEW	55.0
#define SKYBOX_PATH		"assets/skybox.avif"

/* Returns NULL and explains why if there is no usable window. */
static SDL_Window	*open_window(void)
{
	SDL_Window	*window;

	if (SDL_Init(SDL_INIT_VIDEO) != 0)
	{
		fprintf(stderr, "Error: SDL_Init failed: %s\n", SDL_GetError());
		return (NULL);
	}
	window = SDL_CreateWindow("Black Hole Renderer",
			SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
	if (window && SDL_GetWindowSurface(window))
		return (window);
	fprintf(stderr, "Error: cannot open the window: %s\n", SDL_GetError());
	if (window)
		SDL_DestroyWindow(window);
	SDL_Quit();
	return (NULL);
}

/*
** The disk lies in the plane z = 0. The camera is 19 units away and looks at
** the centre, 18 degrees off the axis of the disk, so it sees the disk almost
** from the front.
*/
static void	draw_scene(SDL_Window *window)
{
	const t_vec3	position = {0.0, 6.0, 18.0};
	const t_vec3	target = {0.0, 0.0, 0.0};
	const t_vec3	up = {0.0, 1.0, 0.0};
	t_skybox		sky;

	if (!skybox_load(&sky, SKYBOX_PATH))
		fprintf(stderr, "Warning: no background image, the sky is black\n");
	render(SDL_GetWindowSurface(window),
		camera_init(position, target, up, FIELD_OF_VIEW, WIDTH, HEIGHT), &sky);
	skybox_destroy(&sky);
	SDL_UpdateWindowSurface(window);
}

static void	wait_for_key(void)
{
	SDL_Event	event;

	while (SDL_WaitEvent(&event))
		if (event.type == SDL_QUIT || event.type == SDL_KEYDOWN)
			return ;
}

int	main(void)
{
	SDL_Window	*window;

	window = open_window();
	if (!window)
		return (1);
	draw_scene(window);
	wait_for_key();
	SDL_DestroyWindow(window);
	SDL_Quit();
	return (0);
}
