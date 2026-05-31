/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser8.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 21:34:41 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:14:57 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	parse_cy_dia(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->cy_pstate++;
	if (v < 0)
		ft_error_exit(ERROR3, map);
	if (map->cy_pstate == 7)
		map->cy_cfg[map->cy_index]->dia = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
}

static void	parse_cy_vec(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->cy_pstate++;
	if (v < -1.0 || v > 1.0)
		ft_error_exit(ERROR3, map);
	if (map->cy_pstate == 4)
		map->cy_cfg[map->cy_index]->vec.x = v;
	else if (map->cy_pstate == 5)
		map->cy_cfg[map->cy_index]->vec.y = v;
	else if (map->cy_pstate == 6)
		map->cy_cfg[map->cy_index]->vec.z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	parse_cy_xyz(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->cy_pstate++;
	if (map->cy_pstate == 1)
		map->cy_cfg[map->cy_index]->x = v;
	else if (map->cy_pstate == 2)
		map->cy_cfg[map->cy_index]->y = v;
	else if (map->cy_pstate == 3)
		map->cy_cfg[map->cy_index]->z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	ft_parse_cy2(t_map *map)
{
	if (map->cy_pstate == 6 && ft_ismd(map->buf[map->i]))
		parse_cy_dia(map);
	else if (map->cy_pstate == 7 && ft_ismd(map->buf[map->i]))
		parse_cy_h(map);
	else if (map->cy_pstate > 7 && map->cy_pstate < 11
		&& ft_ismd(map->buf[map->i]))
		parse_cy_rgb(map);
	else
		ft_error_exit(ERROR3, map);
}

void	ft_parse_cy(t_map *map)
{
	map->i += 2;
	while (map->buf[map->i])
	{
		if (map->cy_pstate >= 11)
		{
			map->cy_pstate = 0;
			map->cy_index++;
			return ;
		}
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (map->cy_pstate < 3 && ft_ismd(map->buf[map->i]))
			parse_cy_xyz(map);
		else if (map->cy_pstate >= 3 && map->cy_pstate < 6
			&& ft_ismd(map->buf[map->i]))
			parse_cy_vec(map);
		else
			ft_parse_cy2(map);
	}
}
