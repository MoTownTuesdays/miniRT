/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 19:05:04 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/10 18:17:12 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

static t_color3	add_colors(t_color3 a, t_color3 b)
{
	a.x *= b.x;
	a.y *= b.y;
	a.z *= b.z;
	return (a);
}

// this function needs to get the rgb colors from the structs without the decoding
t_color3	get_color(t_spatial *spatial)
{
	if (spatial->type == PlaneType)
		return (vec_scalar(decode_rgb(((t_plane *)spatial->ptr)->rgb), 1.0
				/ 255));
	else if (spatial->type == CylinderType)
		return (vec_scalar(decode_rgb(((t_cylinder *)spatial->ptr)->rgb), 1.0
				/ 255));
	else
		return (vec_scalar(decode_rgb(((t_sphere *)spatial->ptr)->rgb), 1.0
				/ 255));
}

t_color3	get_ambient(t_spatial *spatial, t_color3 ambient_color)
{
	t_color3	surface_color_vec;

	surface_color_vec = get_color(spatial);
	return (add_colors(surface_color_vec, ambient_color));
}

t_color3	get_diffuse(t_spatial *spatial, t_light *light, t_point3 point)
{
	t_color3	surface_color_vec;
	t_color3	out;
	t_vec3		light_dir;
	t_vec3		normal;
	double		diffuse_factor;

	normal = get_surface_normal(spatial, point);
	surface_color_vec = get_color(spatial);
	light_dir = vec_normalize(vec_sub(light->center, point));
	diffuse_factor = fmax(0, vec_dot(normal, light_dir));
	out = add_colors(surface_color_vec, light->color);
	out = vec_scalar(out, diffuse_factor);
	return (out);
}

int	raytracer(t_scene *sc, t_ray ray)
{
	t_spatial	spatial;
	t_point3	intersection;
	t_vec3		out;

	if (!find_closest_intersection(ray, sc, &spatial, &intersection))
		return (BLACK);
	if (is_lighted(sc, intersection))
		out = get_diffuse(&spatial, &sc->light, intersection);
	else
		out = (t_vec3){0, 0, 0};
	out = vec_add(out, get_ambient(&spatial, sc->ambient_light.color));
	return (encode_rgb(out.x * 255, out.y * 255, out.z * 255));
}
