/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser6.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 19:13:25 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:14:38 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	parse_sp_rgb(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	(map->sp_pstate)++;
	if (v < 0 || v > 255)
		ft_error_exit(ERROR3, map);
	if (map->sp_pstate == 5)
		map->sp_cfg[map->sp_index]->c.r = v;
	else if (map->sp_pstate == 6)
		map->sp_cfg[map->sp_index]->c.g = v;
	else if (map->sp_pstate == 7)
		map->sp_cfg[map->sp_index]->c.b = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	parse_sp_dia(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->sp_pstate++;
	if (v < 0)
		ft_error_exit(ERROR3, map);
	if (map->sp_pstate == 4)
		map->sp_cfg[map->sp_index]->dia = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
}

static void	parse_sp_xyz(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->sp_pstate++;
	if (map->sp_pstate == 1)
		map->sp_cfg[map->sp_index]->x = v;
	else if (map->sp_pstate == 2)
		map->sp_cfg[map->sp_index]->y = v;
	else if (map->sp_pstate == 3)
		map->sp_cfg[map->sp_index]->z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	ft_parse_sp(t_map *map)
{
	map->i += 2;
	while (map->buf[map->i])
	{
		if (map->sp_pstate >= 7)
		{
			map->sp_pstate = 0;
			map->sp_index++;
			return ;
		}
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (map->sp_pstate < 3 && ft_ismd(map->buf[map->i]))
			parse_sp_xyz(map);
		else if (map->sp_pstate == 3 && ft_isdigit(map->buf[map->i]))
			parse_sp_dia(map);
		else if (map->sp_pstate > 3 && ft_isdigit(map->buf[map->i]))
			parse_sp_rgb(map);
		else
			ft_error_exit(ERROR3, map);
	}
}
