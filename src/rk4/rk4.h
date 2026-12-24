#ifndef RK4_H
# define RK4_H

/*
** The equation to solve: writes the derivative of state at time t.
** params is passed on from rk4_step.
*/
typedef void	(*t_deriv_fn)(double t, double *state, double *deriv,
				void *params);

/*
** Advances state (n values) by one step dt with the classic fourth-order
** Runge-Kutta method.
*/
void	rk4_step(t_deriv_fn f, double t, double *state, int n, double dt,
			void *params);

#endif
