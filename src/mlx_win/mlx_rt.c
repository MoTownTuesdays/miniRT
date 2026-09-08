/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_rt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:45 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/08 20:00:07 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

bool	init_mlx(t_mlx *data)
{
	data->mlx_ptr = mlx_init();
	if (!data->mlx_ptr)
		return (false);
	data->win_ptr = mlx_new_window(
			data->mlx_ptr, (int)WIN_WIDTH, (int)WIN_HEIGHT, WINDOW_NAME);
	if (!data->win_ptr)
		return (false);
	data->img.ptr = mlx_new_image(
			data->mlx_ptr, (int)WIN_WIDTH, (int)WIN_HEIGHT);
	if (!data->img.ptr)
		return (false);
	data->img.addr = mlx_get_data_addr(data->img.ptr, &data->img.bpp,
			&data->img.line_len, &data->img.endian);
	if (!data->img.addr)
		return (false);
	return (true);
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	dst = img->addr + (y * img->line_len + x * (img->bpp / 8));
	*(unsigned int *)dst = color;
}
