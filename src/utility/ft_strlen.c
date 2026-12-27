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
