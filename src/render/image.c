/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   image.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yanli <yanli@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 16:14:45 by yanli             #+#    #+#             */
/*   Updated: 2025/08/28 09:57:42 by yanli            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	img_init(t_img *img, void *mlx, int w, int h)
{
	img->mlx = mlx;
	img->w = w;
	img->h = h;
	img->ptr = mlx_new_image(mlx, w, h);
	if (!img->ptr)
		return (1);
	img->addr = mlx_get_data_addr(img->ptr, &img->bpp,
			&img->line_len, &img->endian);
	if (!img->addr)
		return (1);
	return (0);
}

/*	We are on ubuntu 22.04 with X11, so 32-bpp pixel is on B G R X;
	X is unused but setting it to 0xFF is appropriate because
	if for whatever reason the system starts to use alpha this value
	doesn't blow up the image
*/
void	img_put_pixel(t_img *img, int x, int y, t_rgb c)
{
	char	*dest;
	int		o;

	if (x < 0 || y < 0 || x >= img->w || y >= img->h)
		return ;
	o = y * img->line_len + x * (img->bpp / 8);
	dest = img->addr + o;
	dest[0] = (unsigned char)c.b;
	dest[1] = (unsigned char)c.g;
	dest[2] = (unsigned char)c.r;
	dest[3] = (unsigned char)0xFF;
}
