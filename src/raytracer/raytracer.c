/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/09 19:05:04 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/15 16:33:41 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

static t_vec3	vec_evil_mult(t_vec3 a, t_vec3 b)
{
	a.x *= b.x;
	a.y *= b.y;
	a.z *= b.z;
	return (a);
}

t_vec3	get_color(t_spatial *spatial)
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

t_vec3	get_ambient(t_spatial *spatial, t_vec3 ambient_color)
{
	t_vec3	surface_color_vec;

	surface_color_vec = get_color(spatial);
	return (vec_evil_mult(surface_color_vec, ambient_color));
}

t_vec3	get_diffuse(t_spatial *spatial, t_light *light, t_vec3 light_color,
		t_point3 point)
{
	t_vec3	surface_color_vec;
	t_vec3	out;
	t_vec3	light_dir;
	t_vec3	normal;
	double	diffuse_factor;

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
	t_vec3		color_light_direct;
	t_vec3		color_light_ambient;
	t_vec3		out;

	if (!find_closest_intersection(ray, sc, &spatial, &intersection))
		return (BLACK);
	color_light_direct = vec_scalar(decode_rgb(sc->light.rgb),
			sc->light.brightness * 1.0 / 255.0);
	color_light_ambient = vec_scalar(decode_rgb(sc->ambient_light.rgb),
			sc->ambient_light.brightness * 1.0 / 255.0);
	if (is_lighted(sc, intersection))
		out = get_diffuse(&spatial, &sc->light, color_light_direct,
				intersection);
	else
		out = (t_vec3){0, 0, 0};
	out = vec_add(out, get_ambient(&spatial, color_light_ambient));
	return (encode_rgb(out.x * 255, out.y * 255, out.z * 255));
}
