/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adeville <adeville@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 17:18:52 by adeville          #+#    #+#             */
/*   Updated: 2026/10/19 15:52:38 by adeville         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/*
** Returns the number of characters in str before the terminating '\0'. str must
** not be NULL.
*/
int	ft_strlen(char	*str)
{
	int	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}
