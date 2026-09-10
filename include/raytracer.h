/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:56:17 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/10 18:19:11 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYTRACER_H
# define RAYTRACER_H

# include "minirt.h"

# define DEFAULT_ALBEDO 1

typedef enum e_spatial_type
{
	SphereType,
	CylinderType,
	PlaneType,
}	t_spatial_type;

typedef struct s_spatial
{
	t_spatial_type	type;
	double			distance;
	void			*ptr;
}	t_spatial;

// squared so we avoid sqrt. only used in one function so far.
double		distance_sqrd(t_point3 *a, t_point3 *b);

bool	find_closest_intersection(t_ray ray, t_scene *sc,
			t_spatial *target, t_point3 *intersection);
void	find_spheres(t_ray *ray, t_scene *sc, t_spatial *target);
void	find_cylinders(t_ray *ray, t_scene *sc, t_spatial *target);
void	find_planes(t_ray *ray, t_scene *sc, t_spatial *target);

bool	is_lighted(t_scene *sc, t_point3 point);
t_vec3	get_surface_normal(t_spatial *spatial, t_point3 point);
t_vec3	get_direct_light(t_scene *sc, t_vec3 surface_normal, t_point3 point);

#endif
