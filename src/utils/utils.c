/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 14:24:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/09 23:53:22 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

int	encode_rgb(int red, int green, int blue)
{
	red = red * (red <= 255) + (red > 255) * 255;
	green = green * (green <= 255) + (green > 255) * 255;
	blue = blue * (blue <= 255) + (blue > 255) * 255;
	return ((red << 16) | (green << 8) | blue);
}

t_vec3	decode_rgb(int color)
{
	t_vec3	out;

	out.x = (double)((color >> 16) & 0xFF);
	out.y = (double)((color >> 8) & 0xFF);
	out.z = (double)(color & 0xFF);
	return (out);
}

double	degree_to_radian(double degree)
{
	return (degree * M_PI / 180);
}
