/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strncmp.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/29 17:50:44 by adeville          #+#    #+#             */
/*   Updated: 2026/10/19 15:53:50 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/utility.h"

/*
** Compares at most n characters of s1 and s2, like strncmp: returns the
** difference between the first two characters that differ, compared as unsigned
** chars, or 0 if there's none. Neither string may be NULL.
*/
int	ft_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while ((s1[i] != '\0' || s2[i] != '\0') && (i < n))
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}
