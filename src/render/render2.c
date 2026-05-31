/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:45:13 by yanli             #+#    #+#             */
/*   Updated: 2025/08/28 12:31:38 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	Diffuse light are POV-independent: the light that hits the surface is
	scattered uniformaly in all directions. It looks matte, no sharp highlight
	spot. No mirror-like effect. The brightness is the same from any camera
	angle.
	1. acquire the position of the light.
	2. check if it's shadowed (if there is something between the surface and
	the light). If it's shadowed, do nothing, return.
	3. normalize the light.
	4. calculate N dot L (cfg->ndotl), if negative or zero : return.
	5. Take the impact of this light into account to the total colour data: 
	cfg->total += (albedo @ light_colour) * light brightness * ndotl
*/
void	add_diffuse(t_shade *cfg, t_map *map, t_hit *hit)
{
	const t_light	*curr = map->l_cfg[cfg->i];

	cfg->light_pos = v_fill(curr->x, curr->y, curr->z);
	cfg->shadowed = is_shadowed(map, hit->p, hit->n, cfg->light_pos);
	if (cfg->shadowed)
		return ;
	cfg->unit_light = v_norm(v_minus(cfg->light_pos, hit->p));
	cfg->ndotl = v_dot(hit->n, cfg->unit_light);
	if (cfg->ndotl <= 0.0)
		return ;
	cfg->light_c = rgb_to_unit(curr->c);
	cfg->total = v_add(cfg->total, v_scale(c_multi(cfg->albedo, cfg->light_c),
				curr->bright * cfg->ndotl));
}

t_vec	v_reflect(t_vec v, t_vec n)
{
	return (v_minus(v, v_scale(n, 2.0 * v_dot(v, n))));
}

/*	V = direction from hit to camera
	R = reflection of light around the surface normal
	highlight = light->bright * SPEC_STRENGTH
		* (max(0, v_dot(R, V))^SPEC_POWER)
	cfg->unit_view is the view direction from hit point to unit camera;
	cfg->reflect is the reflection of the incoming light (v_scale(xxx, -1.0))
	around the surface normal
	cfg->total: it is tinted by light colour, brighter the light, stronger the
	impact
*/
void	add_specular(t_shade *cfg, t_map *map, t_hit *hit)
{
	const t_light	*curr = map->l_cfg[cfg->i];
	double			s;

	if (cfg->shadowed || cfg->ndotl <= 0.0)
		return ;
	cfg->unit_view = v_norm(v_minus(v_fill(map->cam_cfg.x, map->cam_cfg.y,
					map->cam_cfg.z), hit->p));
	cfg->reflect = v_reflect(v_scale(cfg->unit_light, -1.0), hit->n);
	s = v_dot(cfg->reflect, cfg->unit_view);
	if (s <= 0.0)
		return ;
	cfg->total = v_add(cfg->total, v_scale(cfg->light_c, curr->bright
				* SPEC_STRENGTH * pow(s, SPEC_POWER)));
}

void	colour_disruption(t_shade *s, t_hit *hit)
{
	if (hit->type == sphere)
		cdisr_sp(s, hit);
}
