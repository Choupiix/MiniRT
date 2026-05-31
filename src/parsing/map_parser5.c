/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser5.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 16:22:35 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:14:28 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	parse_light_rgb(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	(map->l_pstate)++;
	if (v < 0 || v > 255)
		ft_error_exit(ERROR3, map);
	if (map->l_pstate == 5)
		map->l_cfg[map->l_index]->c.r = v;
	else if (map->l_pstate == 6)
		map->l_cfg[map->l_index]->c.g = v;
	else if (map->l_pstate == 7)
		map->l_cfg[map->l_index]->c.b = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	parse_light_b(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	(map->l_pstate)++;
	if (v < 0.0 || v > 1.0)
		ft_error_exit(ERROR3, map);
	if (map->l_pstate == 4)
		map->l_cfg[map->l_index]->bright = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
}

static void	parse_light_xyz(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->l_pstate++;
	if (map->l_pstate == 1)
		map->l_cfg[map->l_index]->x = v;
	else if (map->l_pstate == 2)
		map->l_cfg[map->l_index]->y = v;
	else if (map->l_pstate == 3)
		map->l_cfg[map->l_index]->z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	ft_parse_light(t_map *map)
{
	(map->i)++;
	while (map->buf[map->i])
	{
		if (map->l_pstate >= 7)
		{
			map->l_index++;
			map->l_pstate = 0;
			return ;
		}
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (map->l_pstate < 3 && ft_ismd(map->buf[map->i]))
			parse_light_xyz(map);
		else if (map->l_pstate == 3 && ft_isdigit(map->buf[map->i]))
			parse_light_b(map);
		else if (map->l_pstate > 3 && map->l_pstate < 7
			&& ft_isdigit(map->buf[map->i]))
			parse_light_rgb(map);
		else
			ft_error_exit(ERROR3, map);
	}
}
