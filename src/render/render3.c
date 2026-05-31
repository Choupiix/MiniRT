/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render3.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 12:06:25 by yanli             #+#    #+#             */
/*   Updated: 2025/08/28 14:27:30 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	Principe: for a given hit point p on a sphere (defined by centre c),
	determine if it's a black or white part, then modify its base colour
	(albedo) accordingly.

	CDISR_U = number of parts horizontally,
	CDISR_V = number of parts vertically,
	c_hit = the vector from the sphere's centre c to the hit point,
	nc_hit = normalized c_hit,
	
	To describe which hit points should be white (or black) in the
	case of checkerboard pattern, we only need 2 coordinates because for
	a sphere the radius is constant. The surface of a sphere, despite being
	curve-like, is 2D.
	But till now the only data we have are that 3 vectors (color is going to
	be changed so not useful here).
	
	We need to map 3D down to 2D to get that 2 coordinates.
	We can use two angular coordinates, say, U (around Y axis) and V (on Y axis)
		 
	the horizontal orbital phi = atan2(nc_hit.z, nc_hit.x), with range
	]-pi, +pi] ;
	then we normalize it:
	u = 0.5 + phi / (2pi) with range [0, 1[ ;
	
	the same for vertical orbital theta = asin(nc_hit.y), with range 
	[-pi/2, +pi/2]
	normalize it:
	v = 0.5 - theta / pi with range [0, 1]

	This is pure math.
*/
void	cdisr_sp(t_shade *s, t_hit *hit)
{
	t_cdisr_sp	cfg;

	ft_memset(&cfg, 0, sizeof(t_cdisr_sp));
	cfg.sp = (t_sp *)hit->obj;
	cfg.c = v_fill(cfg.sp->x, cfg.sp->y, cfg.sp->z);
	cfg.c_hit = v_minus(hit->p, cfg.c);
	cfg.nc_hit = v_norm(cfg.c_hit);
	cfg.u = 0.5 + atan2(cfg.nc_hit.z, cfg.nc_hit.x) / (2.0 * PI);
	if (cfg.u < 0.0)
		cfg.u += 1.0;
	cfg.v = 0.5 - asin(cfg.nc_hit.y) / PI;
	cfg.int_u = (long)floor(cfg.u * (double)CDISR_U);
	cfg.int_v = (long)floor(cfg.v * (double)CDISR_V);
	if ((cfg.int_u + cfg.int_v) & 1)
		s->albedo = v_scale(s->albedo, CDISR_DARK);
}
