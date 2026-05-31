/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hit2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 09:36:16 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:28:25 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	oc = O - C
	the vector from the cylinder centre C to the ray origin O
	dp = ray direction D which is perpendicular to the axis
	dp = D - a * v_dot(D, a); a is the normalized axis vector fo this cylinder
	ocp = the (O - C) which is perpendicular to the axis;
	we need t0 and t1 from the q to check if the cylinder is infinite : 
	| ocp + t*dp |^2 = r^2 → (dp·dp) t^2 + 2(dp·ocp) t + (ocp·ocp − r^2) = 0;
	k = axial coordinate at the hit t, k = v_dot((O + tD) - C, a);
	Since a is normalized, k is the signed distance along the axis from
	the centre C; the hit is valid only if it's within the finite height : 
	| k | <= h / 2;

	workflow: build the quadratic in the perpendicular plane using dp and ocp,
	-> solve with q -> compute k and clamp to the finite height;
*/
int	hit_cy_side(t_ray *r, t_cy *cy, t_ray_cy *s)
{
	const t_vec	oc = v_minus(r->orig, s->centre);
	t_vec		dp;
	const t_vec	ocp = v_minus(oc, v_scale(s->axis, v_dot(oc, s->axis)));
	t_quadratic	q;
	double		k;

	dp = v_minus(r->dir, v_scale(s->axis, v_dot(r->dir, s->axis)));
	q.a = v_dot(dp, dp);
	q.b = 2.0 * v_dot(dp, ocp);
	q.c = v_dot(ocp, ocp) - s->rad * s->rad;
	if ((q.a < EPS && fabs(q.b) < EPS) || !solve_quadratic(&q))
		return (0);
	s->t = q.t0;
	if (s->t < T_MIN)
		s->t = q.t1;
	if (s->t < T_MIN)
		return (0);
	k = v_dot(v_minus(v_add(r->orig, v_scale(r->dir, s->t)), s->centre),
			s->axis);
	if (fabs(k) > cy->h * 0.5)
		return (0);
	dp = v_add(oc, v_scale(r->dir, s->t));
	dp = v_minus(dp, v_scale(s->axis, k));
	s->n = v_norm(dp);
	return (1);
}

/*	cc is either s.ctop or s.cbot;
	denom is the denominator for the plane-ray intersection:
	denom = v_dot(n, r->dir), if | denom | is too small : no hit possible
	n is normalized s.axis with the correct direction (+1.0 or -1.0);
	p is the hit point;
	dv is the delta vector from the cap centre to the intersection,
	projected into cap's plane;
	dv = p - cc;
	dv = dv - n * v_dot(dv, n);
	if v_dot(dv, dv) <= rad * rad then p is inside the circular cap (valid hit)
*/
int	hit_cy_cap(t_ray *r, t_vec cc, t_vec n, t_ray_cy *s)
{
	const double	denom = v_dot(n, r->dir);
	double			t;
	t_vec			p;
	t_vec			dv;

	if (fabs(denom) < EPS)
		return (0);
	t = v_dot(v_minus(cc, r->orig), n) / denom;
	if (t < T_MIN)
		return (0);
	p = v_add(r->orig, v_scale(r->dir, t));
	dv = v_minus(p, cc);
	dv = v_minus(dv, v_scale(n, v_dot(dv, n)));
	if (v_dot(dv, dv) > s->rad * s->rad + EPS)
		return (0);
	s->t = t;
	s->n = n;
	return (1);
}

int	hit_plane(t_ray *r, t_pl *pl, t_hit *hit_result)
{
	const t_vec	p0 = v_fill(pl->x, pl->y, pl->z);
	t_vec		n;
	double		denom;
	t_vec		op;
	double		t;

	n = v_norm(pl->vec);
	denom = v_dot(n, r->dir);
	if (fabs(denom) < EPS)
		return (0);
	op = v_minus(p0, r->orig);
	t = v_dot(op, n) / denom;
	if (t < T_MIN)
		return (0);
	hit_result->t = t;
	hit_result->p = v_add(r->orig, v_scale(r->dir, t));
	if (v_dot(n, r->dir) > 0.0)
		n = v_scale(n, -1.0);
	hit_result->n = n;
	hit_result->c = pl->c;
	return (1);
}

/*	apex = the apex point of the cone;
	axis = axis direction, normalized.
*/
static int	hit_cone2(t_ray *r, t_qd *qd, t_ray_cone *s, t_quadratic *q)
{
	s->apex = v_fill(qd->x, qd->y, qd->z);
	s->axis = v_norm(qd->vec);
	if (s->axis.x == 0.0 && s->axis.y == 0.0 && s->axis.z == 0.0)
		return (0);
	s->v = v_minus(r->orig, s->apex);
	s->k = (qd->h * qd->h) / (qd->h * qd->h + (qd->dia * 0.5)
			* (qd->dia * 0.5));
	s->da = v_dot(r->dir, s->axis);
	s->va = v_dot(s->v, s->axis);
	q->a = s->da * s->da - s->k * v_dot(r->dir, r->dir);
	q->b = 2.0 * (s->da * s->va - s->k * v_dot(s->v, r->dir));
	q->c = v_dot(s->v, s->axis);
	q->c = s->va * s->va - s->k * v_dot(s->v, s->v);
	if (!solve_quadratic(q))
		return (0);
	s->t = q->t0;
	if (s->t < T_MIN)
		s->t = q->t1;
	if (s->t < T_MIN)
		return (0);
	s->v = v_add(s->v, v_scale(r->dir, s->t));
	s->ca = v_dot(s->v, s->axis);
	s->n = v_norm(v_minus(v_scale(s->axis, s->ca), v_scale(s->v, s->k)));
	return (1);
}

int	hit_cone(t_ray *r, t_qd *qd, t_hit *hit_result)
{
	t_ray_cone	s;
	t_quadratic	q;

	if (!hit_cone2(r, qd, &s, &q))
		return (0);
	if (v_dot(s.n, r->dir) > 0.0)
	{
		s.n = v_scale(s.n, -1.0);
		hit_result->inside = 1;
	}
	else
		hit_result->inside = 0;
	hit_result->t = s.t;
	hit_result->p = v_add(r->orig, v_scale(r->dir, s.t));
	hit_result->n = s.n;
	hit_result->c = qd->c;
	hit_result->obj = qd;
	hit_result->type = cone;
	return (1);
}
