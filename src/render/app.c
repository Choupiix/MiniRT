/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   app.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 15:32:06 by yanli             #+#    #+#             */
/*   Updated: 2025/08/26 17:18:26 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

static int	win_create(t_app *app, int w, int h, char *title)
{
	app->mlx = mlx_init();
	if (!app->mlx)
		return (ft_putstr_fd("Error\nmlx_init() failed\n", 2), 1);
	app->win = mlx_new_window(app->mlx, w, h, title);
	if (!app->win)
		return (ft_putstr_fd("Error\nmlx_new_window() failed\n", 2), 1);
	return (0);
}

int	app_init(t_app *app, int w, int h)
{
	if (win_create(app, w, h, "miniRT"))
		return (1);
	if (img_init(&app->img, app->mlx, w, h))
		return (1);
	app->w = w;
	app->h = h;
	return (0);
}

void	app_end(t_app *app)
{
	if (app->img.ptr)
		mlx_destroy_image(app->mlx, app->img.ptr);
	if (app->win)
		mlx_destroy_window(app->mlx, app->win);
	if (app->mlx)
	{
		mlx_destroy_display(app->mlx);
		free(app->mlx);
	}
	app->mlx = NULL;
	app->win = NULL;
	app->img.ptr = NULL;
}
