/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser11.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/14 00:10:22 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:15:24 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	parse_qd_rgb(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	(map->qd_pstate)++;
	if (v < 0 || v > 255)
		ft_error_exit(ERROR3, map);
	if (map->qd_pstate == 9)
		map->qd_cfg[map->qd_index]->c.r = v;
	else if (map->qd_pstate == 10)
		map->qd_cfg[map->qd_index]->c.g = v;
	else if (map->qd_pstate == 11)
		map->qd_cfg[map->qd_index]->c.b = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	parse_qd_h(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->qd_pstate++;
	if (v < 0)
		ft_error_exit(ERROR3, map);
	if (map->qd_pstate == 8)
		map->qd_cfg[map->qd_index]->h = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
}

int	count_qd(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 'q')
		{
			if (map->buf[i + 1] && map->buf[i + 1] == 'd')
			{
				map->qd_count++;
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

void	ft_allocate_qd(t_map *map)
{
	while (map->qd_index < map->qd_count)
	{
		map->qd_cfg[map->qd_index] = ft_calloc(sizeof(t_qd), 1);
		if (!map->qd_cfg[map->qd_index])
		{
			ft_clean_all(map);
			exit(1);
		}
		(map->qd_index)++;
	}
	map->qd_index = 0;
}
