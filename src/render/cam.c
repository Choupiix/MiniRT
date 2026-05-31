/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cam.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asritz <asritz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 15:56:09 by yanli             #+#    #+#             */
/*   Updated: 2025/08/31 19:13:47 by asritz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	this function computes the initial parameters for camera point of view
	ar = aspect ratio (for example 16:9, 4:3)
	vp_ = virtual plane
*/
int	cam_build(t_cam2 *cam, int w, int h)
{
	double	fov_rad;
	double	ar;
	t_vec	r;
	t_vec	u;

	if (w <= 0 || h <= 0)
		return (1);
	cam->img_w = w;
	cam->img_h = h;
	cam->inv_w = 1.0 / (double)w;
	cam->inv_h = 1.0 / (double)h;
	cam->dir = v_norm(cam->dir);
	if (!build_basis(cam->dir, &r, &u))
		return (1);
	cam->forward = cam->dir;
	cam->right = r;
	cam->up = u;
	fov_rad = cam->fov_deg * PI / 180.0;
	ar = (double)w / (double)h;
	cam->vp_half_w = tan(fov_rad * 0.5);
	cam->vp_half_h = cam->vp_half_w / ar;
	return (0);
}

/*	Camera will almost never to be at position 0,0,0; so we compute
	the offset value sx and sy for camera point of view;
	sx and sy are on virtual plane (0,0 as the centre), with ranges:
	-vp_half_w <= x <= +vp_half_w; -vp_half_h <= y <= +vp_half_h;
*/
t_ray	pixel_to_ray(t_cam2 *cam, int x, int y)
{
	t_ray	r;
	double	sx;
	double	sy;

	r.orig = cam->pos;
	sx = (2.0 * ((double)x + 0.5) * cam->inv_w - 1.0) * cam->vp_half_w;
	sy = (1.0 - (2.0 * ((double)y + 0.5) * cam->inv_h)) * cam->vp_half_h;
	r.dir = v_add(cam->forward, v_add(v_scale(cam->right, sx),
				v_scale(cam->up, sy)));
	r.dir = v_norm(r.dir);
	return (r);
}

/*	build camera basis (a new cartesian coordinate where
	camera is at 0,0,0) from forward, 
	returns 0 if fails, set *right and
	*up if successes
*/
int	build_basis(t_vec forward, t_vec *right, t_vec *up)
{
	t_basis	cfg;

	ft_memset(&cfg, 0, sizeof(t_basis));
	cfg.f = v_norm(forward);
	if (cfg.f.x == 0.0 && cfg.f.y == 0.0 && cfg.f.z == 0.0)
		return (0);
	if (fabs(cfg.f.y) < 0.999)
		cfg.temp = v_fill(0.0, 1.0, 0.0);
	else
		cfg.temp = v_fill(1.0, 0.0, 0.0);
	cfg.r = v_norm(v_cross(cfg.f, cfg.temp));
	if (cfg.r.x == 0.0 && cfg.r.y == 0.0 && cfg.r.z == 0.0)
		return (0);
	cfg.u = v_cross(cfg.r, cfg.f);
	*right = cfg.r;
	*up = cfg.u;
	return (1);
}

int	cam_from_map(t_cam2 *dest, t_cam *src)
{
	dest->pos = v_fill(src->x, src->y, src->z);
	dest->dir = v_norm(src->vec);
	if (dest->dir.x == 0.0 && dest->dir.y == 0.0 && dest->dir.z == 0.0)
		return (1);
	dest->fov_deg = (double)src->fov;
	return (0);
}
