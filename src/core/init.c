/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/19 00:13:59 by yanli             #+#    #+#             */
/*   Updated: 2025/08/26 15:25:52 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	ft_init(int argc, char **argv, char **envp, t_map *map)
{
	if (argc != 2 || !argv[1] || !argv[1][0])
		return (ft_putstr_fd(ERROR2, 2), 1);
	if (!envp || !*envp || !**envp)
		return (ft_putstr_fd(ERROR1, 2), 1);
	if (map_sanitizer(argv[1], map))
		return (1);
	return (map_parser(map));
}
