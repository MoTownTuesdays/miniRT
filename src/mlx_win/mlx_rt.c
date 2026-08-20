/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_rt.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:45 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/19 17:18:48 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

bool	init_mlx_win(t_mlx *data)
{
	data->mlx_ptr = mlx_init();
	if (!data->mlx_ptr)
		return (false);
	data->win_ptr = mlx_new_window
		(data->mlx_ptr, WIN_WIDTH, WIN_HEIGHT, "miniRT");
	if (!data->win_ptr)
		return (false);
	data->img.ptr = mlx_new_image(data->mlx_ptr, WIN_WIDTH, WIN_HEIGHT);
	if (!data->img.ptr)
		return (false);
	data->img.addr = mlx_get_data_addr
		(data->img.ptr, &data->img.bpp, &data->img.line_len, &data->img.endian);
	if (!data->img.addr)
		return (false);
}

int	encode_rgb(uint8_t red, uint8_t green, uint8_t blue)
{
	return (red >> 16 | green >> 8 | blue);
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	// this is a replacment for the mlx_put_pixel function.
}
