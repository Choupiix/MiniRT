/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/18 22:39:32 by yanli             #+#    #+#             */
/*   Updated: 2025/08/27 17:19:14 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

/*
	/usr/include/X11/X.h tells the x11 event numbers
	mlx_init(): call this at the beginning to initialize
	mlx_new_window(): create a new windows
	mlx_do_sync(): sync
	load_textures(): load image files
	draw_map(): display the map on the game window
	mlx_key_hook(): move the game if press WSAD or ESC
	mlx_hook(): if event 17 triggered, close the game
	mlx_loop(): make the game wait for input
*/
int	main(int argc, char **argv, char **envp)
{
	t_map	map;
	t_app	app;

	ft_memset(&map, 0, sizeof(t_map));
	ft_memset(&app, 0, sizeof(t_app));
	if (ft_init(argc, argv, envp, &map))
		return (1);
	if (app_init(&app, WIN_WIDTH, WIN_HEIGHT))
		ft_error_exit(ERROR5, &map);
	if (cam_from_map(&app.cam, &map.cam_cfg))
		ft_error_exit(ERROR6, &map);
	if (cam_build(&app.cam, app.w, app.h))
		ft_error_exit(ERROR7, &map);
	render(&app, &map);
	ft_clean_all(&map);
	return (0);
}
