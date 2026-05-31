/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op2.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 16:30:37 by yanli             #+#    #+#             */
/*   Updated: 2025/08/26 16:30:38 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*	if v_cross(a, b) = (0, 0, 0) then the 2 vectors are parallel each other.
	this function computes the vector r which is perpendicular to both a and b;
	this function is used to build camera basis
*/
t_vec	v_cross(t_vec a, t_vec b)
{
	t_vec	r;

	r.x = a.y * b.z - a.z * b.y;
	r.y = a.z * b.x - a.x * b.z;
	r.z = a.x * b.y - a.y * b.x;
	return (r);
}

t_vec	v_norm(t_vec a)
{
	t_vec	r;
	double	len;

	len = v_len(a);
	if (len == 0.0)
		return (v_fill(0.0, 0.0, 0.0));
	r = v_scale(a, 1.0 / len);
	return (r);
}

/*	clamp = value limit control
*/
double	clamp(double value, double low, double high)
{
	if (value > high)
		return (high);
	if (value < low)
		return (low);
	return (value);
}

/*	any vector v can be splited into 2 vectors (projection and rejection)
	projection is a vector pararrel to u and rejection perpendicular to u
*/
t_vec	v_proj_on_vec(t_vec v, t_vec u)
{
	t_vec	r;
	double	k;
	double	x;

	x = v_dot(u, u);
	if (x < EPS)
	{
		r.x = 0.0;
		r.y = 0.0;
		r.z = 0.0;
		return (r);
	}
	k = v_dot(v, u) / x;
	r = v_scale(u, k);
	return (r);
}

t_vec	v_reject_from_vec(t_vec v, t_vec u)
{
	t_vec	proj;
	t_vec	r;

	proj = v_proj_on_vec(v, u);
	r = v_minus(v, proj);
	return (r);
}
