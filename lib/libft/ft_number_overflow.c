/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_number_overflow.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 18:14:18 by yanli             #+#    #+#             */
/*   Updated: 2025/07/18 18:21:12 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_int_overflow(char *s)
{
	const size_t	slen = ft_strlen(s);
	const char		*m = "2147483647";
	size_t			i;

	i = 0;
	if (slen > 11)
		return (1);
	if (*s == '+' || *s == '-')
		s++;
	while (ft_isdigit(s[i]))
		i++;
	if (i > 11)
		return (1);
	if (i < 11)
		return (0);
	i = 0;
	while (i < 11)
	{
		if (s[i] > m[i])
			return (1);
		if (s[i] < m[i])
			return (0);
		i++;
	}
	return (0);
}

int	ft_long_long_int_overflow(char *s)
{
	const size_t	slen = ft_strlen(s);
	const char		*m = "9223372036854775807";
	size_t			i;

	i = 0;
	if (slen > 19)
		return (1);
	if (*s == '+' || *s == '-')
		s++;
	while (ft_isdigit(s[i]))
		i++;
	if (i > 19)
		return (1);
	if (i < 19)
		return (0);
	i = 0;
	while (i < 19)
	{
		if (s[i] > m[i])
			return (1);
		if (s[i] < m[i])
			return (0);
		i++;
	}
	return (0);
}
