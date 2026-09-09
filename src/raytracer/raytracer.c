/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:55:53 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/09 19:58:33 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "raytracer.h"

int	add_surface_color(int rgb, t_spatial *spatial, double intensity)
{
	int	surface_color;

	if (spatial->type == PlaneType)
		surface_color = ((t_plane *)spatial->ptr)->rgb;
	else if (spatial->type == CylinderType)
		surface_color = ((t_cylinder *)spatial->ptr)->rgb;
	else
		surface_color = ((t_sphere *)spatial->ptr)->rgb;
	return (multiply_colors(rgb, surface_color, intensity));
}

int	trace_ray(t_scene *sc, t_ray ray, int rgb)
{
	t_spatial	spatial;
	t_point3	intersection;
	t_vec3		out;
	t_vec3		surface_normal;

	out = decode_rgb(rgb);
	if (!find_closest_intersection(ray, sc, &spatial, &intersection))
		return (BLACK);
	surface_normal = get_surface_normal(&spatial, intersection);
	if (is_lighted(sc, intersection))
		out = get_direct_light(sc, surface_normal, intersection);
	return (add_ambient(add_surface_color(encode_rgb(out.x, out.y, out.z),
				&spatial, sc->light.brightness), &sc->ambient_light));
}
