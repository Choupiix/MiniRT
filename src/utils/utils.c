/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 16:35:41 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 15:43:07 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

t_vec	v_fill(double x, double y, double z)
{
	t_vec	vec;

	vec.x = x;
	vec.y = y;
	vec.z = z;
	return (vec);
}

static int	solve_quadratic2(t_quadratic *cfg)
{
	cfg->t0 = cfg->q / cfg->a;
	if (cfg->q == 0.0)
		cfg->t1 = cfg->t0;
	else
		cfg->t1 = cfg->c / cfg->q;
	if (cfg->t0 > cfg->t1)
	{
		cfg->temp = cfg->t0;
		cfg->t0 = cfg->t1;
		cfg->t1 = cfg->temp;
	}
	return (1);
}

/*	A quadratic equation is : 
	a*t^2 + b*t + c = 0;
	so the discriminant delta is b^2 - 4*a*c;
	and so t is (-b +/- sqrt(delta)) / (2*a).
	In ray tracing, it's normal that b^2 >> 4*a*c:
	example: t^2 - 10^16*t + 1 = 0;
	delta = 10^32 - 4, rounded to 10^32;
	sqrt(delta) is rounded to 10^16 - 2 * 10^(-16);
	then we will get t = 10^(-16);
	If the compute is absolutely precise, this doesn't matter.
	
	However, in reality, even if I use double instead of float to
	preserve precision, 10^(-16) is still too small, so after doing 
	10^(-16) / (10^(-16) - EPS), either we get zero or we get bullshit.

	Solution: q trick: set q = -0.5 * (b + sign(b)*(sqrt(delta)).
	then the 2 roots become q/a and c/q. This avoids the above problem.
*/
int	solve_quadratic(t_quadratic *cfg)
{
	if (fabs(cfg->a) < EPS)
	{
		if (fabs(cfg->b) < EPS)
			return (0);
		cfg->t0 = -(cfg->c) / (cfg->b);
		cfg->t1 = cfg->t0;
		return (1);
	}
	cfg->d = cfg->b * cfg->b - 4.0 * cfg->a * cfg->c;
	if (cfg->d < -EPS)
		return (0);
	if (cfg->d < 0.0)
		cfg->d = 0.0;
	cfg->s = sqrt(cfg->d);
	if (cfg->b >= 0.0)
		cfg->q = -0.5 * (cfg->b + cfg->s);
	else
		cfg->q = -0.5 * (cfg->b - cfg->s);
	return (solve_quadratic2(cfg));
}

t_vec	rgb_to_unit(t_rgb c)
{
	return (v_fill(c.r / 255.0, c.g / 255.0, c.b / 255.0));
}

t_rgb	unit_to_rgb(t_vec v)
{
	t_rgb	c;

	c.r = (size_t)(255.0 * clamp(v.x, 0.0, 1.0) + 0.5);
	c.g = (size_t)(255.0 * clamp(v.y, 0.0, 1.0) + 0.5);
	c.b = (size_t)(255.0 * clamp(v.z, 0.0, 1.0) + 0.5);
	return (c);
}
