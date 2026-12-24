#include <math.h>
#include "accretion.h"

static double	lerp(double from, double to, double fraction)
{
	return (from + fraction * (to - from));
}

/*
** The step crosses the disk plane if z changes its sign. The step is short,
** so the crossing point is interpolated on a straight line.
*/
t_disk_hit	accretion_check_crossing(const double *previous, const double *next)
{
	const t_disk_hit	miss = {0, 0.0};
	double				fraction;
	double				x;
	double				y;
	double				radius;

	if (previous[2] * next[2] >= 0.0)
		return (miss);
	fraction = -previous[2] / (next[2] - previous[2]);
	x = lerp(previous[0], next[0], fraction);
	y = lerp(previous[1], next[1], fraction);
	radius = sqrt(x * x + y * y);
	if (radius < ACCRETION_R_IN || radius > ACCRETION_R_OUT)
		return (miss);
	return ((t_disk_hit){1, radius});
}

/* Temperature of a thin disk, up to a constant factor. */
static double	temperature(double radius)
{
	return (pow(radius, -0.75));
}

/*
** Hand-tuned approximation of the colour of a glowing body. heat is 0 at the
** outer edge and 1 at the inner edge: red appears first, blue last.
*/
static t_color	blackbody_color(double heat)
{
	return ((t_color){
		fmin(1.0, 1.8 * heat),
		fmin(1.0, 2.0 * heat * heat + 0.3 * heat),
		fmin(1.0, 3.0 * heat * heat * heat)
	});
}

t_color	accretion_color(double radius)
{
	const double	coldest = temperature(ACCRETION_R_OUT);
	const double	hottest = temperature(ACCRETION_R_IN);
	double			heat;

	heat = (temperature(radius) - coldest) / (hottest - coldest);
	return (blackbody_color(fmin(fmax(heat, 0.0), 1.0)));
}
