#ifndef ACCRETION_H
# define ACCRETION_H

# include "../color/color.h"

/*
** A flat disk in the plane z = 0. Distances are in units of rs, the
** Schwarzschild radius; the inner edge is the photon sphere (1.5 rs).
*/
# define ACCRETION_R_IN   1.5
# define ACCRETION_R_OUT  4.0

typedef struct s_disk_hit
{
	int		hit;
	double	radius;	/* distance from the centre, if hit */
}	t_disk_hit;

/*
** Tests whether the step between two geodesic states [x, y, z, vx, vy, vz]
** passes through the disk.
*/
t_disk_hit	accretion_check_crossing(const double *previous,
				const double *next);

/* Colour of the disk at a radius: blue-white inside, dark red outside. */
t_color		accretion_color(double radius);

#endif
