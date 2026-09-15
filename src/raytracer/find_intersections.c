/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_intersections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 15:29:33 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/15 17:36:06 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "raytracer.h"

static void	update_closest(t_spatial *target, t_spatial *candidate,
		double candidate_t)
{

	if (target->ptr == NULL || candidate_t < target->distance)
	{
		target->distance = candidate_t;
		target->type = candidate->type;
		target->ptr = candidate->ptr;
	}
}

static void	find_planes(t_ray *ray, t_scene *sc, t_spatial *target)
{
	int			i;
	t_spatial	candidate;
	double		candidate_t;

	i = 0;
	while (sc->planes && sc->planes[i])
	{
		candidate.type = PlaneType;
		candidate.ptr = sc->planes[i];
		if (pl_get_intersection(sc->planes[i], ray, &candidate_t))
			update_closest(target, &candidate, candidate_t);
		i++;
	}
}

static void	find_cylinders(t_ray *ray, t_scene *sc, t_spatial *target)
{
	int			i;
	t_spatial	candidate;
	double		candidate_t;

	i = 0;
	while (sc->cylinders && sc->cylinders[i])
	{
		candidate.type = CylinderType;
		candidate.ptr = sc->cylinders[i];
		if (cy_get_intersection(sc->cylinders[i], ray, &candidate_t))
			update_closest(target, &candidate, candidate_t);
		i++;
	}
}

static void	find_spheres(t_ray *ray, t_scene *sc, t_spatial *target)
{
	int			i;
	t_spatial	candidate;
	double		candidate_t;

	i = 0;
	while (sc->spheres && sc->spheres[i])
	{
		candidate.type = SphereType;
		candidate.ptr = sc->spheres[i];
		if (sp_get_intersection(sc->spheres[i], ray, &candidate_t))
			update_closest(target, &candidate, candidate_t);
		i++;
	}
}

bool	find_closest_intersection(t_ray ray, t_scene *sc,
		t_spatial *target, t_point3 *intersection)
{
	target->ptr = NULL;
	target->distance = -1;
	find_planes(&ray, sc, target);
	find_spheres(&ray, sc, target);
	find_cylinders(&ray, sc, target);
	if (target->ptr == NULL)
		return (false);
	*intersection = ray_at(&ray, target->distance);
	return (true);
}
