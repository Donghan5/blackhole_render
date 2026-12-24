#include <math.h>
#include "geodesic.h"
#include "../test/check.h"

#define DT         0.05
#define MAX_STEPS  100000

static t_geodesic_status	trace(double *state)
{
	int	step;

	step = 0;
	while (step < MAX_STEPS && geodesic_status(state) == GEODESIC_TRAVELLING)
	{
		geodesic_step(state, DT);
		step++;
	}
	return (geodesic_status(state));
}

static int	direct_hit_is_absorbed(void)
{
	double	photon[GEODESIC_DIM] = {10.0, 0.0, 0.0, -1.0, 0.0, 0.0};

	return (trace(photon) == GEODESIC_ABSORBED);
}

static int	outgoing_light_escapes(void)
{
	double	photon[GEODESIC_DIM] = {40.0, 5.0, 0.0, 1.0, 0.1, 0.0};

	return (trace(photon) == GEODESIC_ESCAPED);
}

/* Light passing at distance b is bent by about 2 * rs / b. */
static int	far_light_is_bent_slightly(void)
{
	const double	b = 10.0;
	const double	expected = 2.0 * GEODESIC_RS / b;
	double			photon[GEODESIC_DIM] = {-30.0, b, 0.0, 1.0, 0.0, 0.0};
	double			angle;

	if (trace(photon) != GEODESIC_ESCAPED)
		return (0);
	angle = -atan2(photon[4], photon[3]);
	return (fabs(angle - expected) / expected < 0.20);
}

/* Below b = 2.598 rs light is captured, above it escapes. */
static int	capture_limit_is_right(void)
{
	double	inside[GEODESIC_DIM] = {-30.0, 2.55, 0.0, 1.0, 0.0, 0.0};
	double	outside[GEODESIC_DIM] = {-30.0, 2.65, 0.0, 1.0, 0.0, 0.0};

	return (trace(inside) == GEODESIC_ABSORBED
		&& trace(outside) == GEODESIC_ESCAPED);
}

int	main(void)
{
	int	failures;

	failures = check("geodesic: direct hit is absorbed",
			direct_hit_is_absorbed());
	failures += check("geodesic: outgoing light escapes",
			outgoing_light_escapes());
	failures += check("geodesic: weak deflection matches 2*rs/b",
			far_light_is_bent_slightly());
	failures += check("geodesic: capture limit is at b = 2.6 rs",
			capture_limit_is_right());
	return (failures != 0);
}
