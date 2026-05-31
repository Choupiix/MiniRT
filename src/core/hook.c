/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hook.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 16:24:53 by yanli             #+#    #+#             */
/*   Updated: 2025/08/26 17:42:36 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	exit_app(t_app *app, int code)
{
	(void)code;
	if (app && app->mlx)
		mlx_loop_end(app->mlx);
}

int	on_key(int keycode, void *param)
{
	t_app	*app;

	app = (t_app *)param;
	if (keycode == KEY_ESC)
		exit_app(app, 0);
	return (0);
}

int	on_destroy(void *param)
{
	t_app	*app;

	app = (t_app *)param;
	exit_app(app, 0);
	return (0);
}
