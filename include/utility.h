#ifndef UTILITY_H
# define UTILITY_H
# include "dependencies.h"

typedef struct timeval	t_time;

/* Length of the non-NULL string str. */
int				ft_strlen(char *str);

/* Compares at most n chars of s1 and s2, like strncmp. */
int				ft_strncmp(const char *s1, const char *s2, size_t n);

#endif
