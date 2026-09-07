/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raytracer.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:56:17 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/07 15:29:48 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYTRACER_H
# define RAYTRACER_H

# include "../../include/minirt.h"

# define DEFAULT_ALBEDO 1
# define FLOATING_POINT_TOLERANCE 0.01

typedef enum e_spatial_type
{
	SphereType,
	CylinderType,
	PlaneType,
}					t_spatial_type;

typedef struct s_spatial
{
	t_spatial_type	type;
	double			distance;
	void			*ptr;
}					t_spatial;

t_ray				ray_from_camera(t_camera *cam, t_viewport *vp, int u,
						int v);
bool				find_closest_intersection(t_ray ray, t_scene *sc,
						t_spatial *target, t_point3 *intersection);
int					multiply_colors(int a, int b, double intensity);
int					add_ambient(int rgb, t_ambient_light *ambient_light);
bool				is_lighted(t_scene *sc, t_point3 point);
t_vec3				get_surface_normal(t_spatial *spatial, t_point3 point);
t_vec3				get_direct_light(t_scene *sc, t_vec3 surface_normal,
						t_point3 point);
int					trace_ray(t_scene *sc, t_ray ray, int rgb,
						int bounces_left);

#endif
