#include <math.h>
#include <stddef.h>
#include "geodesic.h"
#include "../math/vec3.h"
#include "../rk4/rk4.h"

/*
** Acceleration of light around a Schwarzschild black hole (G = c = 1):
**
**   d²x/dλ² = -3 * rs * L² / (2 * r⁵) * x      with L = |x × v|
**
** It points to the centre and depends only on the distance r and on the
** angular momentum L. Light aimed straight at the centre has L = 0 and is not
** bent. Far from the hole (distance b) the total deflection is 2 * rs / b,
** the known weak-field result.
*/
static t_vec3	light_acceleration(t_vec3 position, t_vec3 velocity)
{
	const double	l2 = vec3_length_sq(vec3_cross(position, velocity));
	const double	r2 = vec3_length_sq(position);
	const double	r = sqrt(r2);

	if (r < 1e-10)
		return ((t_vec3){0.0, 0.0, 0.0});
	return (vec3_scale(position,
			-3.0 * GEODESIC_RS * l2 / (2.0 * r2 * r2 * r)));
}

/* Derivative of [position, velocity] is [velocity, acceleration]. */
static void	geodesic_deriv(double t, double *state, double *deriv, void *params)
{
	const t_vec3	position = {state[0], state[1], state[2]};
	const t_vec3	velocity = {state[3], state[4], state[5]};
	const t_vec3	acceleration = light_acceleration(position, velocity);

	(void)t;
	(void)params;
	deriv[0] = velocity.x;
	deriv[1] = velocity.y;
	deriv[2] = velocity.z;
	deriv[3] = acceleration.x;
	deriv[4] = acceleration.y;
	deriv[5] = acceleration.z;
}

void	geodesic_step(double *state, double dt)
{
	rk4_step(geodesic_deriv, 0.0, state, GEODESIC_DIM, dt, NULL);
}

t_geodesic_status	geodesic_status(const double *state)
{
	const double	r2 = vec3_length_sq((t_vec3){state[0], state[1], state[2]});

	if (r2 < GEODESIC_R_ABSORB * GEODESIC_R_ABSORB)
		return (GEODESIC_ABSORBED);
	if (r2 > GEODESIC_R_MAX * GEODESIC_R_MAX)
		return (GEODESIC_ESCAPED);
	return (GEODESIC_TRAVELLING);
}
