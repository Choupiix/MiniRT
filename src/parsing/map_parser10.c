/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser10.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/13 23:47:26 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:15:16 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	parse_qd_dia(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->qd_pstate++;
	if (v < 0)
		ft_error_exit(ERROR3, map);
	if (map->qd_pstate == 7)
		map->qd_cfg[map->qd_index]->dia = v;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
}

static void	parse_qd_vec(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->qd_pstate++;
	if (v < -1.0 || v > 1.0)
		ft_error_exit(ERROR3, map);
	if (map->qd_pstate == 4)
		map->qd_cfg[map->qd_index]->vec.x = v;
	else if (map->qd_pstate == 5)
		map->qd_cfg[map->qd_index]->vec.y = v;
	else if (map->qd_pstate == 6)
		map->qd_cfg[map->qd_index]->vec.z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	parse_qd_xyz(t_map *map)
{
	const double	v = ft_atod(&map->buf[map->i]);

	map->qd_pstate++;
	if (map->qd_pstate == 1)
		map->qd_cfg[map->qd_index]->x = v;
	else if (map->qd_pstate == 2)
		map->qd_cfg[map->qd_index]->y = v;
	else if (map->qd_pstate == 3)
		map->qd_cfg[map->qd_index]->z = v;
	if (map->buf[map->i] == '-')
		(map->i)++;
	while (map->buf[map->i] && (map->buf[map->i] == '.'
			|| ft_isdigit(map->buf[map->i])))
		(map->i)++;
	if (map->buf[map->i] && map->buf[map->i] == ',')
		(map->i)++;
}

static void	ft_parse_qd2(t_map *map)
{
	if (map->qd_pstate == 6 && ft_ismd(map->buf[map->i]))
		parse_qd_dia(map);
	else if (map->qd_pstate == 7 && ft_ismd(map->buf[map->i]))
		parse_qd_h(map);
	else if (map->qd_pstate >= 7 && map->qd_pstate < 11
		&& ft_ismd(map->buf[map->i]))
		parse_qd_rgb(map);
	else
		ft_error_exit(ERROR3, map);
}

void	ft_parse_qd(t_map *map)
{
	map->i += 2;
	while (map->buf[map->i])
	{
		if (map->qd_pstate >= 11)
		{
			map->qd_pstate = 0;
			map->qd_index++;
			return ;
		}
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (map->qd_pstate < 3 && ft_ismd(map->buf[map->i]))
			parse_qd_xyz(map);
		else if (map->qd_pstate >= 3 && map->qd_pstate < 6
			&& ft_ismd(map->buf[map->i]))
			parse_qd_vec(map);
		else
			ft_parse_qd2(map);
	}
}
