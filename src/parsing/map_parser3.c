/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser3.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 01:51:54 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 14:20:04 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	ft_allocate_cy(t_map *map)
{
	while (map->cy_index < map->cy_count)
	{
		map->cy_cfg[map->cy_index] = ft_calloc(sizeof(t_cy), 1);
		if (!map->cy_cfg[map->cy_index])
		{
			ft_clean_all(map);
			exit(1);
		}
		(map->cy_index)++;
	}
	map->cy_index = 0;
}

void	ft_parse_cfg(t_map *map)
{
	while (map->buf[map->i] && map->i < map->read)
	{
		if (ft_isspace(map->buf[map->i]) || map->buf[map->i] == '\n')
			(map->i)++;
		else if (map->buf[map->i] == 'A')
			ft_parse_ambient(map);
		else if (map->buf[map->i] == 'C')
			ft_parse_cam(map);
		else if (map->buf[map->i] == 'L')
			ft_parse_light(map);
		else if (map->buf[map->i] == 's')
			ft_parse_sp(map);
		else if (map->buf[map->i] == 'p')
			ft_parse_pl(map);
		else if (map->buf[map->i] == 'c')
			ft_parse_cy(map);
		else if (map->buf[map->i] == 'q')
			ft_parse_qd(map);
		else
			ft_error_exit(ERROR3, map);
	}
}

void	ft_parse_ambient(t_map *map)
{
	(map->i)++;
	while (map->i < map->read && map->buf[map->i])
	{
		if (map->al_pstate >= 4)
			return ;
		else if (map->buf[map->i] == '-')
			ft_error_exit(ERROR3, map);
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (!map->al_pstate && ft_isdigit(map->buf[map->i]))
			parse_al_pos_double(map);
		else if ((map->al_pstate == 1 || map->al_pstate == 2
				|| map->al_pstate == 3) && ft_isdigit(map->buf[map->i]))
			parse_al_pos_int(map);
		else
			ft_error_exit(ERROR3, map);
	}
}

void	ft_parse_cam(t_map *map)
{
	(map->i)++;
	while (map->i < map->read)
	{
		if (map->cam_pstate >= 7)
			return ;
		else if (ft_isspace(map->buf[map->i]))
			(map->i)++;
		else if (map->cam_pstate < 3 && (ft_isdigit(map->buf[map->i])
				|| map->buf[map->i] == '-'))
			parse_cam_xyz(map);
		else if ((map->cam_pstate >= 3 && map->cam_pstate < 6)
			&& (ft_isdigit(map->buf[map->i]) || map->buf[map->i] == '-'))
			parse_cam_vec(map);
		else if (map->cam_pstate == 6 && ft_isdigit(map->buf[map->i]))
			parse_cam_fov(map);
		else
			ft_error_exit(ERROR3, map);
	}
}
