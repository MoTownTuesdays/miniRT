/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 19:05:04 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/17 16:47:48 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

static t_color3	vec_evil_mult(t_vec3 a, t_vec3 b)
{
	a.x *= b.x;
	a.y *= b.y;
	a.z *= b.z;
	return (a);
}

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

t_color3	get_ambient(t_spatial *spatial, t_vec3 ambient_color)
{
	t_vec3	surface_color_vec;

	surface_color_vec = get_color(spatial);
	return (vec_evil_mult(surface_color_vec, ambient_color));
}

t_color3	get_diffuse(t_spatial *spatial, t_light *light, t_vec3 light_color,
		t_point3 point)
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
	out = vec_evil_mult(surface_color_vec, light_color);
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
		out = get_diffuse(&spatial, &sc->light, sc->light.normalized_rgb,
				intersection);
	else
		out = (t_vec3){0, 0, 0};
	out = vec_add(out, get_ambient(&spatial, sc->ambient_light.normalized_rgb));
	return (encode_rgb(out.x * 255, out.y * 255, out.z * 255));
}
