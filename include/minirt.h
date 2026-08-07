/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:07:46 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/07 20:37:44 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include "../get_next_line/get_next_line.h"
# include "../libft/libft.h"
# include <errno.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

// VECTOR
typedef struct s_vec3
{
	float			x;
	float			y;
	float			z;
}					t_vec3;

// makes a copy of v
inline t_vec3		*vec_dup(t_vec3 *v);
// add src to dst, result is stored in dst, dst is returned
inline t_vec3		*vec_combine(t_vec3 *dst, const t_vec3 *src);
// add f to dst, result gets stored in dst, dst is returned
inline t_vec3		*vec_add(t_vec3 *dst, float f);
// scalar product of dst and f, result is stored in dst, dst is returned
inline t_vec3		*vec_pscalar(t_vec3 *dst, float mult);
// cross product of v1 and v2, result is stored in v1, v1 is returned
inline t_vec3		*vec_pcross(t_vec3 *v1, const t_vec3 *v2);

// RAY
typedef struct s_ray
{
	t_vec3			origin;
	t_vec3			direction;
}					t_ray;

// returns point on r that is d units in front of r's origin.
inline t_vec3		ray_at(t_ray *r, float d);

// SPHERE
typedef struct s_sphere
{
	t_vec3			center;
	float			radius;
	int				rgb;
}					t_sphere;

// returns true if there is an intersection between ray and sp, stores the
// coords of the intersection in intersection_point
bool				sp_get_intersection(const t_sphere *sp, const t_ray *ray,
						t_vec3 *intersection_point);

// CYLINDER
typedef struct s_cylinder
{
	t_vec3			center;
	t_vec3			axis;
	float			radius;
	float			height;
	int				rgb;
}					t_cylinder;

// returns true if there is an intersection between ray and cy, stores the
// coords of the intersection in intersection_point
bool				cy_get_intersection(const t_cylinder *cy, const t_ray *ray,
						t_vec3 *intersection_point);

// PLANE
typedef struct s_plane
{
	t_vec3			point;
	t_vec3			normal_vec;
	int				rgb;
}					t_plane;

// returns true if there is an intersection between ray and pl, stores the
// coords of the intersection in intersection_point
bool				pl_get_intersection(const t_plane *pl, const t_ray *ray,
						t_vec3 *intersection_point);

typedef struct s_light
{
	t_vec3			center;
	float			brightness;
	int				rgb;
}					t_light;

typedef struct s_ambient_light
{
	float			brightness;
	int				rgb;
}					t_ambient_light;

typedef struct s_camera
{
	int				fov;
	t_vec3			viewpoint;
	t_vec3			orientation_vector;
}					t_camera;

typedef struct s_scene
{
	t_cylinder		**cylinders;
	t_sphere		**spheres;
	t_plane			**planes;
	t_light			light;
	t_ambient_light	ambient_light;
	t_camera		camera;
}					t_scene;

void				scene_free(t_scene *scene);
t_scene				*parse_rt_file(int fd);
void				print_scene(const t_scene *scene);

#endif
