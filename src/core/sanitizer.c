/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sanitizer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 00:18:23 by yanli             #+#    #+#             */
/*   Updated: 2025/09/01 13:24:55 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	map_sanitizer(char *pathname, t_map *map)
{
	if (filename_sanitizer(pathname))
		return (ft_putstr_fd(ERROR4, 2), 1);
	map->fd = open(pathname, O_RDONLY);
	if (map->fd < 0)
	{
		ft_putstr_fd("Error\n", 2);
		perror(pathname);
		return (1);
	}
	map->read = read(map->fd, map->buf, BUFFER_SIZE);
	close_fd(&map->fd);
	if (map->read <= 0)
	{
		ft_putstr_fd("Error\n", 2);
		if (map->read)
			perror(pathname);
		else
			ft_putstr_fd("Possibly empty input file\n", 2);
		return (1);
	}
	map->buf[BUFFER_SIZE] = '\0';
	return (0);
}

int	filename_sanitizer(char *pathname)
{
	size_t	i;

	i = 0;
	if (!pathname)
		return (1);
	while (pathname[i])
		i++;
	i -= 3;
	if (!ft_strcmp(&pathname[i], ".rt"))
		return (0);
	return (1);
}

int	rgb_sanitizer(int n)
{
	return (n < 0 || n > 255);
}

int	vec_sanitizer(double n)
{
	return (n < -1.0 || n > 1.0);
}

int	al_sanitizer(double n)
{
	return (n < 0.0 || n > 1.0);
}
