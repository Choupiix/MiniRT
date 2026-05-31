/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atod.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/09 17:48:21 by yanli             #+#    #+#             */
/*   Updated: 2025/08/10 16:18:44 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

double	ft_atod2(char *s, t_atod *cfg)
{
	if (!s[cfg->i])
		return (cfg->sign * cfg->ret);
	if (s[cfg->i] == '.')
		(cfg->i)++;
	while (s[cfg->i] && ft_isdigit(s[cfg->i]))
	{
		cfg->n = cfg->n * 10.0 + (s[cfg->i] - '0');
		(cfg->i)++;
		(cfg->k)++;
	}
	cfg->denom = 1.0;
	while (cfg->j < cfg->k)
	{
		cfg->denom *= 10.0;
		(cfg->j)++;
	}
	cfg->ret += cfg->n / cfg->denom;
	return (cfg->sign * cfg->ret);
}

double	ft_atod(char *s)
{
	t_atod	cfg;

	if (!s)
		return (0);
	ft_memset(&cfg, 0, sizeof(t_atod));
	cfg.i = 0;
	cfg.sign = 1;
	cfg.ret = 0;
	while (s[cfg.i] && ft_isspace(s[cfg.i]))
		cfg.i++;
	if (s[cfg.i] && (s[cfg.i] == '+' || s[cfg.i] == '-'))
	{
		if (s[cfg.i] == '-')
			cfg.sign = -cfg.sign;
		cfg.i++;
	}
	while (s[cfg.i] && ft_isdigit(s[cfg.i]))
		cfg.ret = cfg.ret * 10 + (s[cfg.i++] - '0');
	return (ft_atod2(s, &cfg));
}
