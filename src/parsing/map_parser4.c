/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser4.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 02:17:11 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:14:18 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	parse_al_pos_double(t_map *map)
{
	double	range;

	if (map->al_pstate)
		ft_error_exit(ERROR3, map);
	if (ft_isdigit(map->buf[map->i]))
		map->al_pstate++;
	range = ft_atod(&map->buf[map->i]);
	if (range < 0.0 || range > 1.0)
		ft_error_exit(ERROR3, map);
	map->al_cfg.range = range;
	while (map->buf[map->i] && (ft_isdigit(map->buf[map->i])
			|| map->buf[map->i] == '.'))
		(map->i)++;
	while (map->buf[map->i] && ft_isspace(map->buf[map->i]))
		(map->i)++;
}

void	parse_al_pos_int(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	map->al_pstate++;
	if (v < 0 || v > 255)
		ft_error_exit(ERROR3, map);
	if (map->al_pstate == 2)
		map->al_cfg.c.r = (size_t)v;
	else if (map->al_pstate == 3)
		map->al_cfg.c.g = (size_t)v;
	else if (map->al_pstate == 4)
		map->al_cfg.c.b = (size_t)v;
	else if (map->al_pstate > 4)
		ft_error_exit(ERROR3, map);
	while (map->buf[map->i] && ft_isdigit(map->buf[map->i]))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	parse_cam_xyz(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->cam_pstate++;
	if (map->cam_pstate == 1)
		map->cam_cfg.x = (double)v;
	else if (map->cam_pstate == 2)
		map->cam_cfg.y = (double)v;
	else if (map->cam_pstate == 3)
		map->cam_cfg.z = (double)v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	parse_cam_vec(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->cam_pstate++;
	if (v < -1.0 || v > 1.0)
		ft_error_exit(ERROR3, map);
	if (map->cam_pstate == 4)
		map->cam_cfg.vec.x = v;
	else if (map->cam_pstate == 5)
		map->cam_cfg.vec.y = v;
	else if (map->cam_pstate == 6)
		map->cam_cfg.vec.z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

void	parse_cam_fov(t_map *map)
{
	const int	v = ft_atoi(&map->buf[map->i]);

	map->cam_pstate++;
	if (map->cam_pstate != 7 || v < 0 || v > 180)
		ft_error_exit(ERROR3, map);
	map->cam_cfg.fov = (size_t)v;
	while (map->buf[map->i] && ft_isdigit(map->buf[map->i]))
		(map->i)++;
}
