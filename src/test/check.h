#ifndef CHECK_H
# define CHECK_H

# include <stdio.h>

/* Prints one result line and returns 1 if the check failed. */
static inline int	check(const char *name, int passed)
{
	printf("%s  %s\n", passed ? "PASS" : "FAIL", name);
	return (!passed);
}

#endif
