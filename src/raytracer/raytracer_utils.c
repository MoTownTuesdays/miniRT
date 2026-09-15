/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 15:11:27 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/15 16:30:41 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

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

static double	distance_sqrd(t_point3 *a, t_point3 *b)
{
	return (square(a->x - b->x) + square(a->y - b->y) + square(a->z - b->z));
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
