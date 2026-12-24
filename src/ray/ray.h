#ifndef RAY_H
# define RAY_H

# include "../math/vec3.h"

typedef struct s_ray
{
	t_vec3	origin;
	t_vec3	direction;	/* always normalised */
}	t_ray;

#endif
