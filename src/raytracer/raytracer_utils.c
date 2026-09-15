/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 15:11:27 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/15 16:47:11 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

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
		if (fabs(t - cy->height / 2) <= EPSILON)
			return (cy->normal);
		if (fabs(t + cy->height / 2) <= EPSILON)
			return (vec_scalar(cy->normal, -1));
		axis_point = vec_add(cy->center, vec_scalar(cy->normal, t));
		return (vec_normalize(vec_sub(point, axis_point)));
	}
	return (((t_plane *)spatial->ptr)->normal);
}

static double	distance_sqrd(t_point3 *a, t_point3 *b)
{
	return (square(a->x - b->x) + square(a->y - b->y) + square(a->z - b->z));
}

t_vec3	get_direct_light(t_scene *sc, t_vec3 surface_normal, t_point3 point)
{
	t_vec3	light_dir;
	double	d;
	double	diffuse;
	double	attenuation;

	light_dir = vec_normalize(vec_sub(sc->light.center, point));
	d = distance_sqrd(&sc->light.center, &point);
	// distance was changed to distance_sqrd so to avoid the unncesaary sqrt here
	diffuse = fmax(0.0, vec_dot(surface_normal, light_dir));
	attenuation = 1.0 / d;
	return (vec_scalar(
			vec_scalar(sc->light.color, diffuse),
			DEFAULT_ALBEDO * attenuation));
}
