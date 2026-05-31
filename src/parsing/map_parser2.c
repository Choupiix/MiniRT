/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 00:37:07 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:13:55 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	count_pl(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 'p')
		{
			if (map->buf[i + 1] && map->buf[i + 1] == 'l')
			{
				map->pl_count++;
				i += 2;
				continue ;
			}
			else
				return (0);
		}
		i++;
	}
	return (0);
}

int	count_cy(t_map *map)
{
	ssize_t	i;

	i = 0;
	while (i < map->read && map->buf[i])
	{
		if (map->buf[i] == 'c')
		{
			if (map->buf[i + 1] && map->buf[i + 1] == 'y')
			{
				map->cy_count++;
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

void	ft_allocate_sp(t_map *map)
{
	while (map->sp_index < map->sp_count)
	{
		map->sp_cfg[map->sp_index] = ft_calloc(sizeof(t_sp), 1);
		if (!map->sp_cfg[map->sp_index])
		{
			ft_clean_all(map);
			exit(1);
		}
		(map->sp_index)++;
	}
	map->sp_index = 0;
}

void	ft_allocate_pl(t_map *map)
{
	while (map->pl_index < map->pl_count)
	{
		map->pl_cfg[map->pl_index] = ft_calloc(sizeof(t_pl), 1);
		if (!map->pl_cfg[map->pl_index])
		{
			ft_clean_all(map);
			exit(1);
		}
		(map->pl_index)++;
	}
	map->pl_index = 0;
}

void	ft_allocate_cfg(t_map *map)
{
	map->sp_cfg = ft_calloc(sizeof(t_sp *), map->sp_count + 1);
	map->pl_cfg = ft_calloc(sizeof(t_pl *), map->pl_count + 1);
	map->cy_cfg = ft_calloc(sizeof(t_cy *), map->cy_count + 1);
	map->qd_cfg = ft_calloc(sizeof(t_qd *), map->qd_count + 1);
	map->l_cfg = ft_calloc(sizeof(t_light *), map->l_count + 1);
	if (!map->sp_cfg || !map->pl_cfg || !map->cy_cfg || !map->qd_cfg
		|| !map->l_cfg)
		ft_error_exit(ERROR3, map);
	ft_allocate_sp(map);
	ft_allocate_pl(map);
	ft_allocate_cy(map);
	ft_allocate_qd(map);
	ft_allocate_l(map);
	ft_parse_cfg(map);
}
