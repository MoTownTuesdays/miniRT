/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:55:53 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/07 15:30:25 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

int	trace_ray(t_scene *sc, t_ray ray, int rgb, int bounces_left)
{
	t_spatial	spatial;
	t_point3	intersection;
	t_vec3		out;
	t_vec3		surface_normal;

	out = decode_rgb(rgb);
	if (bounces_left <= 0 || !find_closest_intersection(ray, sc, &spatial,
			&intersection))
		return (BLACK);
	surface_normal = get_surface_normal(&spatial, intersection);
	if (is_lighted(sc, intersection))
		out = get_direct_light(sc, surface_normal, intersection);
	return (add_ambient(encode_rgb(out.x, out.y, out.z), &sc->ambient_light));
}
