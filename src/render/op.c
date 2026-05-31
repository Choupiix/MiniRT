/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   op.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: asritz <asritz@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 14:10:26 by yanli             #+#    #+#             */
/*   Updated: 2026/02/09 16:54:02 by asritz           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec	v_add(t_vec a, t_vec b)
{
	t_vec	r;

	r.x = a.x + b.x;
	r.y = a.y + b.y;
	r.z = a.z + b.z;
	return (r);
}

t_vec	v_minus(t_vec a, t_vec b)
{
	t_vec	r;

	r.x = a.x - b.x;
	r.y = a.y - b.y;
	r.z = a.z - b.z;
	return (r);
}

t_vec	v_scale(t_vec a, double s)
{
	t_vec	r;

	r.x = a.x * s;
	r.y = a.y * s;
	r.z = a.z * s;
	return (r);
}

/*	dot prodcut is also called scalar product
	if v_dot < 0, then the light is behind the surface, which means
	diffuse = 0;
	if v_dot = 0, then the 2 vectors are perpendicular each other
*/
double	v_dot(t_vec a, t_vec b)
{
	double	r;

	r = a.x * b.x + a.y * b.y + a.z * b.z;
	return (r);
}

double	v_len(t_vec a)
{
	double	r;

	r = sqrt(v_dot(a, a));
	return (r);
}

