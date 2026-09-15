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

static void normalize_color(t_color3 *dst, int src, double brightness) {
      
 *dst = vec_scalar(decode_rgb(src),brightness * 1.0 / 255.0);
}

void normalize_all_colors(t_scene *sc) {
      int i;


      normalize_color(&sc->ambient_light.normalized_rgb, sc->ambient_light.rgb, sc->ambient_light.brightness);
      normalize_color(&sc->light.normalized_rgb, sc->light.rgb, sc->light.brightness);

      i = 0;
      while(sc->planes && sc->planes[i]) {
            normalize_color(&sc->planes[i]->normalized_rgb, sc->planes[i]->rgb, 1.0);
            i++;
      }

      i = 0;
      while(sc->cylinders && sc->cylinders[i]) {
            normalize_color(&sc->cylinders[i]->normalized_rgb, sc->cylinders[i]->rgb, 1.0);
            i++;
      }

      i = 0;
      while(sc->spheres && sc->spheres[i]) {
            normalize_color(&sc->spheres[i]->normalized_rgb, sc->spheres[i]->rgb, 1.0);
            i++;
      }
}
