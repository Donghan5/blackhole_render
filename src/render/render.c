#include <string.h>
#include "render.h"
#include "../accretion/accretion.h"
#include "../geodesic/geodesic.h"

#define STEP_SIZE  0.1
#define MAX_STEPS  10000

static t_color	sky_behind(const double *state, const t_skybox *sky)
{
	const t_vec3	velocity = {state[3], state[4], state[5]};

	return (skybox_color(sky, vec3_normalize(velocity)));
}

/*
** Follows the light backwards from the camera, step by step, until it meets
** the disk, falls into the black hole or leaves for the sky. A ray that is
** still circling after MAX_STEPS counts as having left.
*/
static t_color	trace_ray(t_ray ray, const t_skybox *sky)
{
	double				state[GEODESIC_DIM] = {
		ray.origin.x, ray.origin.y, ray.origin.z,
		ray.direction.x, ray.direction.y, ray.direction.z};
	double				previous[GEODESIC_DIM];
	t_geodesic_status	status;
	t_disk_hit			disk;
	int					step;

	step = 0;
	status = GEODESIC_TRAVELLING;
	while (step < MAX_STEPS && status == GEODESIC_TRAVELLING)
	{
		memcpy(previous, state, sizeof(state));
		geodesic_step(state, STEP_SIZE);
		disk = accretion_check_crossing(previous, state);
		if (disk.hit)
			return (accretion_color(disk.radius));
		status = geodesic_status(state);
		step++;
	}
	if (status == GEODESIC_ABSORBED)
		return (COLOR_BLACK);
	return (sky_behind(state, sky));
}

static void	put_pixel(SDL_Surface *surface, int x, int y, t_color color)
{
	Uint32	*row;

	row = (Uint32 *)((Uint8 *)surface->pixels + y * surface->pitch);
	row[x] = SDL_MapRGB(surface->format, (Uint8)(color.r * 255.999),
			(Uint8)(color.g * 255.999), (Uint8)(color.b * 255.999));
}

void	render(SDL_Surface *surface, t_camera camera, const t_skybox *sky)
{
	int	x;
	int	y;

	SDL_LockSurface(surface);
	y = 0;
	while (y < camera.height)
	{
		x = 0;
		while (x < camera.width)
		{
			put_pixel(surface, x, y,
				trace_ray(camera_get_ray(camera, x, y), sky));
			x++;
		}
		y++;
	}
	SDL_UnlockSurface(surface);
}
