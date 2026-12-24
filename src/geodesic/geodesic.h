#ifndef GEODESIC_H
# define GEODESIC_H

/* All distances are in units of rs, the Schwarzschild radius. */
# define GEODESIC_RS        1.0
# define GEODESIC_R_ABSORB  GEODESIC_RS	/* nothing returns from inside */
# define GEODESIC_R_MAX     50.0

/* A photon is described by [x, y, z, vx, vy, vz]. */
# define GEODESIC_DIM       6

typedef enum e_geodesic_status
{
	GEODESIC_TRAVELLING,
	GEODESIC_ABSORBED,
	GEODESIC_ESCAPED,
}	t_geodesic_status;

/* Moves a photon by one step dt along its curved path. */
void				geodesic_step(double *state, double dt);

/* Whether the photon has fallen in, has left the scene, or neither. */
t_geodesic_status	geodesic_status(const double *state);

#endif
