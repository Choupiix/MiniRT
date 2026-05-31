/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 15:55:11 by yanli             #+#    #+#             */
/*   Updated: 2025/08/28 12:22:58 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	test_sphere(t_ray *r, t_map *m, t_hit *best)
{
	t_hit	h;
	size_t	i;
	int		valid;
	size_t	hit;

	i = 0;
	hit = 0;
	ft_memset(&h, 0, sizeof(t_hit));
	while (i < m->sp_count)
	{
		valid = hit_sphere(r, m->sp_cfg[i], &h);
		if (valid && h.t >= T_MIN && h.t < best->t)
		{
			*best = h;
			hit = 1;
		}
		i++;
	}
	return ((int)hit);
}

static int	test_plane(t_ray *r, t_map *m, t_hit *best)
{
	t_hit	h;
	size_t	i;
	int		valid;
	size_t	hit;

	i = 0;
	hit = 0;
	ft_memset(&h, 0, sizeof(t_hit));
	while (i < m->pl_count)
	{
		valid = hit_plane(r, m->pl_cfg[i], &h);
		if (valid && h.t >= T_MIN && h.t < best->t)
		{
			*best = h;
			hit = 1;
		}
		i++;
	}
	return ((int)hit);
}

static int	test_cylinder(t_ray *r, t_map *m, t_hit *best)
{
	t_hit	h;
	size_t	i;
	int		valid;
	size_t	hit;

	i = 0;
	hit = 0;
	ft_memset(&h, 0, sizeof(t_hit));
	while (i < m->cy_count)
	{
		valid = hit_cylinder(r, m->cy_cfg[i], &h);
		if (valid && h.t >= T_MIN && h.t < best->t)
		{
			*best = h;
			hit = 1;
		}
		i++;
	}
	return ((int)hit);
}

static int	test_cone(t_ray *r, t_map *m, t_hit *best)
{
	t_hit	h;
	size_t	i;
	size_t	hit;
	int		valid;

	i = 0;
	hit = 0;
	ft_memset(&h, 0, sizeof(t_hit));
	while (i < m->qd_count)
	{
		valid = hit_cone(r, m->qd_cfg[i], &h);
		if (valid && h.t >= T_MIN && h.t < best->t)
		{
			*best = h;
			hit = 1;
		}
		i++;
	}
	return ((int)hit);
}

int	hit_scene(t_ray *r, t_map *map, t_hit *hit_final)
{
	size_t	hit;

	hit_final->t = INF;
	hit = 0;
	if (test_sphere(r, map, hit_final) || test_plane(r, map, hit_final))
		hit = 1;
	if (test_cylinder(r, map, hit_final) || test_cone(r, map, hit_final))
		hit = 1;
	return ((int)hit);
}
