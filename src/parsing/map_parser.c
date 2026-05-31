/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 16:20:26 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 14:12:43 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	count_ambient(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 'A')
			map->al_count++;
		i++;
	}
}

void	count_cam(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 'C')
			map->cam_count++;
		i++;
	}
}

void	count_light(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 'L')
			map->l_count++;
		i++;
	}
}

int	count_sp(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 's')
		{
			if (map->buf[i + 1] && map->buf[i + 1] == 'p')
			{
				map->sp_count++;
				i += 2;
				continue ;
			}
			else
				return (1);
		}
		i++;
	}
	return (0);
}

int	map_parser(t_map *map)
{
	count_ambient(map);
	count_cam(map);
	count_light(map);
	if (map->al_count != 1 || map->cam_count != 1 || map->l_count < 1)
	{
		ft_putstr_fd(ERROR3, 2);
		exit(1);
	}
	if (count_sp(map) || count_pl(map) || count_cy(map) || count_qd(map))
	{
		ft_putstr_fd(ERROR3, 2);
		exit(1);
	}
	ft_allocate_cfg(map);
	return (0);
}
