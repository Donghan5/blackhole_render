#include "rk4.h"

/* out = state + step * slope */
static void	move_along(const double *state, const double *slope, double step,
				int n, double *out)
{
	int	i;

	i = 0;
	while (i < n)
	{
		out[i] = state[i] + step * slope[i];
		i++;
	}
}

/*
**   k1 = f(t,        state)
**   k2 = f(t + dt/2, state + dt/2 * k1)
**   k3 = f(t + dt/2, state + dt/2 * k2)
**   k4 = f(t + dt,   state + dt   * k3)
**   state += dt/6 * (k1 + 2*k2 + 2*k3 + k4)
*/
void	rk4_step(t_deriv_fn f, double t, double *state, int n, double dt,
			void *params)
{
	double	k[4][n];
	double	moved[n];
	int		i;

	f(t, state, k[0], params);
	move_along(state, k[0], dt * 0.5, n, moved);
	f(t + dt * 0.5, moved, k[1], params);
	move_along(state, k[1], dt * 0.5, n, moved);
	f(t + dt * 0.5, moved, k[2], params);
	move_along(state, k[2], dt, n, moved);
	f(t + dt, moved, k[3], params);
	i = 0;
	while (i < n)
	{
		state[i] += (dt / 6.0)
			* (k[0][i] + 2.0 * k[1][i] + 2.0 * k[2][i] + k[3][i]);
		i++;
	}
}
