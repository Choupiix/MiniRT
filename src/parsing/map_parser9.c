/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser9.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 21:54:38 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:15:06 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	parse_cy_rgb(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	(map->cy_pstate)++;
	if (v < 0 || v > 255)
		ft_error_exit(ERROR3, map);
	if (map->cy_pstate == 9)
		map->cy_cfg[map->cy_index]->c.r = v;
	else if (map->cy_pstate == 10)
		map->cy_cfg[map->cy_index]->c.g = v;
	else if (map->cy_pstate == 11)
		map->cy_cfg[map->cy_index]->c.b = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	parse_cy_h(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->cy_pstate++;
	if (v < 0)
		ft_error_exit(ERROR3, map);
	if (map->cy_pstate == 8)
		map->cy_cfg[map->cy_index]->h = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
}
