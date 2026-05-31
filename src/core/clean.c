/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 17:32:40 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 14:29:36 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static void	free_ptr_array(void **array, size_t *count)
{
	size_t	i;

	i = 0;
	if (!array || !count || !*count)
		return ;
	while (i < *count)
	{
		free(array[i]);
		array[i] = NULL;
		i++;
	}
	*count = 0;
}

static void	ft_clean_all2(t_map *map)
{
	if (map->cy_cfg)
	{
		free_ptr_array((void **)map->cy_cfg, &map->cy_count);
		free(map->cy_cfg);
		map->cy_cfg = NULL;
	}
	if (map->qd_cfg)
	{
		free_ptr_array((void **)map->qd_cfg, &map->qd_count);
		free(map->qd_cfg);
		map->qd_cfg = NULL;
	}
	if (map->l_cfg)
	{
		free_ptr_array((void **)map->l_cfg, &map->l_count);
		free(map->l_cfg);
		map->l_cfg = NULL;
	}
}

void	ft_clean_all(t_map *map)
{
	if (!map)
		return ;
	if (map->sp_cfg)
	{
		free_ptr_array((void **)map->sp_cfg, &map->sp_count);
		free(map->sp_cfg);
		map->sp_cfg = NULL;
	}
	if (map->pl_cfg)
	{
		free_ptr_array((void **)map->pl_cfg, &map->pl_count);
		free(map->pl_cfg);
		map->pl_cfg = NULL;
	}
	ft_clean_all2(map);
}
