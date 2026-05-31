/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_parser12.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:10:31 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 14:31:43 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	ft_allocate_l(t_map *map)
{
	while (map->l_index < map->l_count)
	{
		map->l_cfg[map->l_index] = ft_calloc(sizeof(t_light), 1);
		if (!map->l_cfg[map->l_index])
		{
			ft_clean_all(map);
			exit(1);
		}
		(map->l_index)++;
	}
	map->l_index = 0;
}
