/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shadow.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/15 13:24:50 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/17 17:10:36 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

// here we need to use EPS_HIGH to keep noise to minimum

static bool	sh_find_planes(t_ray *ray, t_scene *sc, double max_distance)
{
	int		i;
	double	candidate_t;

	i = 0;
	while (sc->planes && sc->planes[i])
	{
		if (pl_get_intersection(sc->planes[i], ray, &candidate_t)
			&& candidate_t < max_distance - EPS_HIGH)
			return (true);
		i++;
	}
	return (false);
}

static bool	sh_find_cylinders(t_ray *ray, t_scene *sc, double max_distance)
{
	int		i;
	double	candidate_t;

	i = 0;
	while (sc->cylinders && sc->cylinders[i])
	{
		if (cy_get_intersection(sc->cylinders[i], ray, &candidate_t)
			&& candidate_t < max_distance - EPS_HIGH)
			return (true);
		i++;
	}
	return (false);
}

static bool	sh_find_spheres(t_ray *ray, t_scene *sc, double max_distance)
{
	int		i;
	double	candidate_t;

	i = 0;
	while (sc->spheres && sc->spheres[i])
	{
		if (sp_get_intersection(sc->spheres[i], ray, &candidate_t)
			&& candidate_t < max_distance - EPS_HIGH)
			return (true);
		i++;
	}
	return (false);
}

static bool	shadow_ray_is_blocked(t_ray ray, t_scene *sc, double max_dist)
{
	if (sh_find_planes(&ray, sc, max_dist))
		return (true);
	if (sh_find_spheres(&ray, sc, max_dist))
		return (true);
	if (sh_find_cylinders(&ray, sc, max_dist))
		return (true);
	return (false);
}

bool	is_lighted(t_scene *sc, t_point3 point)
{
	t_ray	ray;
	double	max_distance;

	ray.origin = sc->light.center;
	ray.direction = vec_normalize(vec_sub(point, sc->light.center));
	max_distance = vec_magnitude(vec_sub(point, sc->light.center));
	return (!shadow_ray_is_blocked(ray, sc, max_distance));
}
