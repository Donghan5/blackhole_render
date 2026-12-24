#include <math.h>
#include "accretion.h"
#include "../test/check.h"

/* A vertical step from z = start to z = end, at distance x from the centre. */
static t_disk_hit	step_at(double x, double start, double end)
{
	const double	previous[6] = {x, 0.0, start, 0.0, 0.0, 0.0};
	const double	next[6] = {x, 0.0, end, 0.0, 0.0, 0.0};

	return (accretion_check_crossing(previous, next));
}

int	main(void)
{
	const double		middle = (ACCRETION_R_IN + ACCRETION_R_OUT) / 2.0;
	const t_disk_hit	hit = step_at(middle, 0.5, -0.5);
	const t_color		inner = accretion_color(ACCRETION_R_IN);
	const t_color		outer = accretion_color(ACCRETION_R_OUT);
	int					failures;

	failures = check("disk: crossing between the edges is a hit",
			hit.hit && fabs(hit.radius - middle) < 1e-9);
	failures += check("disk: crossing inside the inner edge is no hit",
			!step_at(ACCRETION_R_IN - 0.1, 0.5, -0.5).hit);
	failures += check("disk: crossing outside the outer edge is no hit",
			!step_at(ACCRETION_R_OUT + 0.1, 0.5, -0.5).hit);
	failures += check("disk: step above the plane is no hit",
			!step_at(middle, 1.0, 0.5).hit);
	failures += check("disk: inner edge is brighter",
			inner.r + inner.g + inner.b > outer.r + outer.g + outer.b);
	failures += check("disk: inner edge is bluer", inner.b > outer.b);
	return (failures != 0);
}
