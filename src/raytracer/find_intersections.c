/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_intersections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 15:29:33 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/08 17:32:15 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

static void	update_closest(t_ray *ray, t_spatial *target,
		t_point3 *intersection, t_spatial *candidate)
{
	double	d;

	d = distance(&ray->origin, intersection);
	if (target->ptr == NULL || d < target->distance || target->distance == -1)
	{
		target->distance = d;
		target->type = candidate->type;
		target->ptr = candidate->ptr;
	}
}

static void	find_planes(t_ray *ray, t_scene *sc, t_spatial *target,
		t_point3 *intersection)
{
	int			i;
	t_spatial	candidate;

	i = 0;
	while (sc->planes && sc->planes[i])
	{
		candidate.type = PlaneType;
		candidate.ptr = sc->planes[i];
		if (pl_get_intersection(sc->planes[i], ray, intersection))
			update_closest(ray, target, intersection, &candidate);
		i++;
	}
}

static void	find_cylinders(t_ray *ray, t_scene *sc, t_spatial *target,
		t_point3 *intersection)
{
	int			i;
	t_spatial	candidate;

	i = 0;
	while (sc->cylinders && sc->cylinders[i])
	{
		candidate.type = CylinderType;
		candidate.ptr = sc->cylinders[i];
		if (cy_get_intersection(sc->cylinders[i], ray, intersection))
			update_closest(ray, target, intersection, &candidate);
		i++;
	}
}

static void	find_spheres(t_ray *ray, t_scene *sc, t_spatial *target,
		t_point3 *intersection)
{
	int			i;
	t_spatial	candidate;

	i = 0;
	while (sc->spheres && sc->spheres[i])
	{
		candidate.type = SphereType;
		candidate.ptr = sc->spheres[i];
		if (sp_get_intersection(sc->spheres[i], ray, intersection))
			update_closest(ray, target, intersection, &candidate);
		i++;
	}
}

bool	find_closest_intersection(t_ray ray, t_scene *sc, t_spatial *target,
		t_point3 *intersection)
{
	target->ptr = NULL;
	target->distance = -1;
	find_planes(&ray, sc, target, intersection);
	find_spheres(&ray, sc, target, intersection);
	find_cylinders(&ray, sc, target, intersection);
	return (target->ptr != NULL);
}
