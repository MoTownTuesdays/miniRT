/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 15:11:27 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/09 21:53:40 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

int	multiply_colors(int a, int b, double intensity)
{
	t_vec3	a_decoded;
	t_vec3	b_decoded;

	a_decoded = decode_rgb(a);
	b_decoded = decode_rgb(b);
	return (encode_rgb(a_decoded.x * b_decoded.x * intensity, a_decoded.y
			* b_decoded.y * intensity, a_decoded.z * b_decoded.z * intensity));
}

int	add_ambient(int rgb, t_ambient_light *ambient_light)
{
	t_vec3	rgb_decoded;
	t_vec3	ambient_decoded;

	rgb_decoded = decode_rgb(rgb);
	ambient_decoded = decode_rgb(ambient_light->rgb);
	rgb_decoded.x = fmin(rgb_decoded.x + ambient_decoded.x
			* ambient_light->brightness, 255);
	rgb_decoded.y = fmin(rgb_decoded.y + ambient_decoded.y
			* ambient_light->brightness, 255);
	rgb_decoded.z = fmin(rgb_decoded.z + ambient_decoded.z
			* ambient_light->brightness, 255);
	return (encode_rgb(rgb_decoded.x, rgb_decoded.y, rgb_decoded.z));
}

bool	is_lighted(t_scene *sc, t_point3 point)
{
	t_ray		ray;
	t_spatial	spatial;
	t_point3	intersection;

	ray.origin = sc->light.center;
	ray.direction = vec_normalize(vec_sub(point, sc->light.center));
	if (!find_closest_intersection(ray, sc, &spatial, &intersection))
		return (true);
	return (vec_magnitude(point) - vec_magnitude(intersection) <= EPSILON);
}

t_vec3	get_surface_normal(t_spatial *spatial, t_point3 point)
{
	t_cylinder	*cy;
	double		t;
	t_vec3		axis_point;

	if (spatial->type == SphereType)
		return (vec_normalize(vec_sub(point,
					((t_sphere *)spatial->ptr)->center)));
	if (spatial->type == CylinderType)
	{
		cy = (t_cylinder *)spatial->ptr;
		t = vec_dot(vec_sub(point, cy->center), cy->normal);
		if (fabs(t - cy->height / 2) <= FLOATING_POINT_TOLERANCE)
			return (cy->normal);
		if (fabs(t + cy->height / 2) <= FLOATING_POINT_TOLERANCE)
			return (vec_scalar(cy->normal, -1));
		axis_point = vec_add(cy->center, vec_scalar(cy->normal, t));
		return (vec_normalize(vec_sub(point, axis_point)));
	}
	return (((t_plane *)spatial->ptr)->normal);
}

t_vec3	get_direct_light(t_scene *sc, t_vec3 surface_normal, t_point3 point)
{
	t_vec3	light_color;
	t_vec3	light_dir;
	double	d;
	double	diffuse;
	double	attenuation;

	light_color = decode_rgb(sc->light.rgb);
	light_color = vec_scalar(light_color, 1 / 255.0);
	light_dir = vec_normalize(vec_sub(sc->light.center, point));
	d = distance(&sc->light.center, &point);
	diffuse = fmax(0.0, vec_dot(surface_normal, light_dir));
	attenuation = 1.0 / (d * d);
	return (vec_scalar(vec_scalar(vec_scalar(light_color, attenuation),
				diffuse), DEFAULT_ALBEDO));
}
