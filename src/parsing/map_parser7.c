/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser7.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 19:49:59 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:14:50 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	parse_pl_rgb(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	(map->pl_pstate)++;
	if (v < 0 || v > 255)
		ft_error_exit(ERROR3, map);
	if (map->pl_pstate == 7)
		map->pl_cfg[map->pl_index]->c.r = v;
	else if (map->pl_pstate == 8)
		map->pl_cfg[map->pl_index]->c.g = v;
	else if (map->pl_pstate == 9)
		map->pl_cfg[map->pl_index]->c.b = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	parse_pl_vec(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->pl_pstate++;
	if (v < -1.0 || v > 1.0)
		ft_error_exit(ERROR3, map);
	if (map->pl_pstate == 4)
		map->pl_cfg[map->pl_index]->vec.x = v;
	else if (map->pl_pstate == 5)
		map->pl_cfg[map->pl_index]->vec.y = v;
	else if (map->pl_pstate == 6)
		map->pl_cfg[map->pl_index]->vec.z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	parse_pl_xyz(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->pl_pstate++;
	if (map->pl_pstate == 1)
		map->pl_cfg[map->pl_index]->x = v;
	else if (map->pl_pstate == 2)
		map->pl_cfg[map->pl_index]->y = v;
	else if (map->pl_pstate == 3)
		map->pl_cfg[map->pl_index]->z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	ft_parse_pl(t_map *map)
{
	map->i += 2;
	while (map->buf[map->i])
	{
		if (map->pl_pstate >= 9)
		{
			map->pl_pstate = 0;
			map->pl_index++;
			return ;
		}
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (map->pl_pstate < 3 && ft_ismd(map->buf[map->i]))
			parse_pl_xyz(map);
		else if (map->pl_pstate >= 3 && map->pl_pstate < 6
			&& ft_ismd(map->buf[map->i]))
			parse_pl_vec(map);
		else if (map->pl_pstate >= 6 && ft_ismd(map->buf[map->i]))
			parse_pl_rgb(map);
		else
			ft_error_exit(ERROR3, map);
	}
}
