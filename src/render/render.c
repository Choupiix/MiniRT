/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asritz <asritz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 16:07:57 by yanli             #+#    #+#             */
/*   Updated: 2026/03/28 22:09:34 by asritz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	background colour
*/
t_rgb	bg_colour(void)
{
	t_rgb	c;

	c.r = 10;
	c.g = 10;
	c.b = 10;
	return (c);
}

static void	render2(t_app *app)
{
	mlx_put_image_to_window(app->mlx, app->win, app->img.ptr, 0, 0);
	mlx_hook(app->win, 2, 1L << 0, on_key, app);
	mlx_hook(app->win, X_EVENT_DESTROY, 0, on_destroy, app);
	mlx_loop(app->mlx);
	app_end(app);
}

void	render(t_app *app, t_map *map)
{
	int		x;
	int		y;
	t_ray	r;
	t_hit	h;
	t_rgb	c;

	y = 0;
	while (y < app->h)
	{
		x = 0;
		while (x < app->w)
		{
			r = pixel_to_ray(&app->cam, x, y);
			h.t = INF;
			if (hit_scene(&r, map, &h))
				c = shade_point(map, &h);
			else
				c = bg_colour();
			img_put_pixel(&app->img, x, y, c);
			x++;
		}
		y++;
	}
	render2(app);
}

/*	This function creates a shadow ray, from the hit point to the light
	lpos = position of light;
*/
int	is_shadowed(t_map *map, t_vec p, t_vec n, t_vec lpos)
{
	const t_vec		vec_to_light = v_minus(lpos, p);
	const double	vtl_len = v_len(vec_to_light);
	t_ray			r;
	t_hit			h;

	if (vtl_len < T_MIN)
		return (0);
	r.orig = v_add(p, v_scale(n, T_MIN));
	r.dir = v_scale(vec_to_light, 1.0 / vtl_len);
	h.t = INF;
	if (!hit_scene(&r, map, &h))
		return (0);
	return (h.t < vtl_len - 1e-6);
}

/*	albedo is the shape's base colour normalized as unit RGB (0 - 1);
	Lambertian reflectance is used as the model of diffuse reflection;
	So we use Lambert's emission law which says the luminosity is proportional
	to the cosine of the angle(theta) between the viewpoint and the surface
	normal. 
	ndotl = N dot L = cosine of the angle between the light direction L
	and the surface normal N;
*/
t_rgb	shade_point(t_map *map, t_hit *hit)
{
	t_shade	cfg;

	ft_memset(&cfg, 0, sizeof(t_shade));
	cfg.albedo = rgb_to_unit(hit->c);
	if (CDISR_ENABLED)
		colour_disruption(&cfg, hit);
	cfg.total = v_scale(c_multi(cfg.albedo, rgb_to_unit(map->al_cfg.c)),
			map->al_cfg.range);
	cfg.i = 0;
	while (cfg.i < map->l_count)
	{
		if (map->l_cfg && map->l_cfg[cfg.i])
		{
			cfg.ndotl = 0.0;
			cfg.shadowed = 0;
			add_diffuse(&cfg, map, hit);
			//add_specular(&cfg, map, hit);
		}
		(cfg.i)++;
	}
	return (unit_to_rgb(cfg.total));
}
