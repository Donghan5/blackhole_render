#ifndef COLOR_H
# define COLOR_H

/* Linear colour; every component is in [0, 1]. */
typedef struct s_color
{
	double	r;
	double	g;
	double	b;
}	t_color;

# define COLOR_BLACK ((t_color){0.0, 0.0, 0.0})

#endif
