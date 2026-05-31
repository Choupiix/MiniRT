/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 17:10:20 by yanli             #+#    #+#             */
/*   Updated: 2025/08/26 16:31:19 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	v_dot(hit_result->n, r->dir) should be smaller than 0.0,
	if not, change the sign of hit_result->n;
	This sign conversion is useful for bonus part (reflection hanlding)
*/
static int	hit_sphere2(t_ray *r, t_sp *sp, t_hit *hit_result)
{
	if (v_dot(hit_result->n, r->dir) > 0.0)
	{
		hit_result->n = v_scale(hit_result->n, -1.0);
		hit_result->inside = 1;
	}
	hit_result->c = sp->c;
	hit_result->obj = sp;
	hit_result->type = sphere;
	return (1);
}

/*	All the shapes we are dealing with (sphere, cylinder, cone) are described
	by quadratic implicit equations in 3D.

	A quadratic equation is like this one : 
	a*t^2 + b*t + c = 0;
	
	Plane is just a linear equation (single valid t possible);
	
	ray is a linear parametric equation.

	To determine if and how a ray hits (intersects) with one of the surfaces of
	the shapes is to resolve a quadratic equation in t.

	hit = intersection. for each ray, it may have 0, 1 or 2 unique hit points
	0 hits = no hits at all. 1 hit = tangent (hits at the limit of the shape),
	2 hits = 1 entry and 1 exit;

	c means sphere centre (as a vector);
	cr means the vector from c to ray origin;
	rad = radius;
	t = the chosen intersection parameter, only the smallest t is counted 
	(only the 1st hit is counted);

	Actually, ray equation is : p(t) = O + t * D;
	O = r->orig = ray origin;
	D = r->dir = ray direction;
	t = scalar (a real number) indicating how far it moves along D
	starting from O, and this distance is t * | D |;

	t = 0 means it is at the origin O;
	t > 0 means it is in front of the origin along D;
	t < 0 means it is behind fo the origin, in this case it is ignored
	(not visible from camera)
	Finding intersection is to find a valid t (t >= T_MIN) so that
	p(t) lies on the surface;

	To find that valid t for a sphere = solve this equation :
	(D·D)t * t + 2( (O−C)·D ) t + ( (O−C)·(O−C) − r * r ) = 0; with t >= T_MIN;
	
	In math, this means p satisfies the shape's surface equation exactly;
	in code, this means within a tiny tolerace (EPS);
*/
int	hit_sphere(t_ray *r, t_sp *sp, t_hit *hit_result)
{
	const t_vec		c = v_fill(sp->x, sp->y, sp->z);
	const t_vec		cr = v_minus(r->orig, c);
	t_quadratic		q;
	double			t;
	const double	rad = sp->dia * 0.5;

	q.a = v_dot(r->dir, r->dir);
	q.b = 2.0 * v_dot(cr, r->dir);
	q.c = v_dot(cr, cr) - rad * rad;
	if (!solve_quadratic(&q))
		return (0);
	t = q.t0;
	if (t < T_MIN)
		t = q.t1;
	if (t < T_MIN)
		return (0);
	hit_result->t = t;
	hit_result->p = v_add(r->orig, v_scale(r->dir, t));
	hit_result->n = v_norm(v_minus(hit_result->p, c));
	hit_result->inside = 0;
	return (hit_sphere2(r, sp, hit_result));
}

/*	centre = the centre of this cylinder;
	axis = the normalized axis direction of this cylinder;
	ctop = centre of the top cap;
	cbot = centre of the bot cap;
	n = the normal at the currently best hit candidate (could be side 
	or cap).
	rt = the smallest(best) positive t found so far. Initialized to INF.
	t = the current candidate t being considered.
	rad = cy->dia * 0.5 (radius);
*/
static int	hit_cy_prep(t_cy *cy, t_ray_cy *s)
{
	double	half;

	ft_memset(s, 0, sizeof(t_ray_cy));
	s->centre = v_fill(cy->x, cy->y, cy->z);
	s->axis = v_norm(cy->vec);
	if (s->axis.x == 0.0 && s->axis.y == 0.0 && s->axis.z == 0.0)
		return (0);
	s->rad = 0.5 * cy->dia;
	half = 0.5 * cy->h;
	s->ctop = v_add(s->centre, v_scale(s->axis, half));
	s->cbot = v_add(s->centre, v_scale(s->axis, -half));
	s->rt = INF;
	s->valid = 0;
	return (1);
}

static int	hit_cylinder2(t_ray *r, t_cy *cy, t_hit *hit_result, t_ray_cy *s)
{
	if (hit_cy_cap(r, s->cbot, v_scale(s->axis, -1.0), s) && s->t < s->rt)
	{
		s->rt = s->t;
		s->valid = 1;
	}
	if (!s->valid)
		return (0);
	if (v_dot(s->n, r->dir) > 0.0)
	{
		s->n = v_scale(s->n, -1.0);
		hit_result->inside = 1;
	}
	else
		hit_result->inside = 0;
	hit_result->t = s->rt;
	hit_result->p = v_add(r->orig, v_scale(r->dir, s->rt));
	hit_result->n = s->n;
	hit_result->c = cy->c;
	hit_result->obj = cy;
	hit_result->type = cylinder;
	return (1);
}

int	hit_cylinder(t_ray *r, t_cy *cy, t_hit *hit_result)
{
	t_ray_cy	s;

	if (!hit_cy_prep(cy, &s))
		return (0);
	if (hit_cy_side(r, cy, &s))
	{
		s.rt = s.t;
		s.valid = 1;
	}
	if (hit_cy_cap(r, s.ctop, s.axis, &s) && s.t < s.rt)
	{
		s.rt = s.t;
		s.valid = 1;
	}
	return (hit_cylinder2(r, cy, hit_result, &s));
}
