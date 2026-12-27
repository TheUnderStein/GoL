#ifndef ERROR_H
# define ERROR_H

typedef enum e_error
{
	no_error		= 0,
	alloc_error		= -1,
	self_error		= -2,
	not_found_error = -3,
	init_error		= -4,
	argument_error	= -5,
	render_error	= -6,
	file_error		= -7,
}	t_error;

#endif