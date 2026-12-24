#include <math.h>
#include "rk4.h"
#include "../test/check.h"

#define GRAVITY   9.81
#define DT        0.001
#define DURATION  2.0

/* state = [height, speed] */
static void	freefall(double t, double *state, double *deriv, void *params)
{
	(void)t;
	(void)params;
	deriv[0] = state[1];
	deriv[1] = -GRAVITY;
}

/* state = [position, speed] of a spring, so position = cos(t) */
static void	oscillator(double t, double *state, double *deriv, void *params)
{
	(void)t;
	(void)params;
	deriv[0] = state[1];
	deriv[1] = -state[0];
}

static double	integrate(t_deriv_fn f, double start)
{
	double	state[2] = {start, 0.0};
	int		steps;

	steps = (int)round(DURATION / DT);
	while (steps-- > 0)
		rk4_step(f, 0.0, state, 2, DT, NULL);
	return (state[0]);
}

int	main(void)
{
	const double	fallen = -0.5 * GRAVITY * DURATION * DURATION;
	int				failures;

	failures = check("rk4: free fall matches -g*t^2/2",
			fabs(integrate(freefall, 0.0) - fallen) < 1e-8);
	failures += check("rk4: oscillator matches cos(t)",
			fabs(integrate(oscillator, 1.0) - cos(DURATION)) < 1e-10);
	return (failures != 0);
}
