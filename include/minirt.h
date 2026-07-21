#ifndef MINIRT_H
# define MINIRT_H

# include <stdbool.h>
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>
# include "libft/libft.h"

void	*gc_malloc(size_t size, t_minirt *rt);

// VECTOR
typedef struct s_vec3
{
	double	y;
	double	x;
	double	z;
}	t_vec3;

// makes a copy of v
inline	t_vec3	*vec_dup(t_vec3 *v);
// add src to dst, result is stored in dst, dst is returned
inline	t_vec3	*vec_add(t_vec3 *dst, const t_vec3 *src);
// add f to dst, result gets stored in dst, dst is returned
inline	t_vec3	*vec_add_scalar(t_vec3 *dst, double f);
// scalar product of dst and f, result is stored in dst, dst is returned
inline	t_vec3	*vec_pscalar(t_vec3 *dst, double mult);
// cross product of v1 and v2, result is stored in v1, v1 is returned
inline	t_vec3	*vec_pcross(t_vec3 *v1, const t_vec3 *v2);
//magnitude of the vector v
inline	double	vec_magnitude(t_vec3 *vec);
// dot product of two vectors
inline	double	vec_pdot(t_vec3 *v1, t_vec3 *v2);

// RAY
typedef struct s_ray
{
	t_vec3	origin;
	t_vec3	direction;
}	t_ray;

// returns point on r that is d units in front of r's origin.
inline t_vec3	ray_at(t_ray *r, double d);

// SPHERE
typedef struct s_sphere
{
	t_vec3	center;
	double	radius;
}	t_sphere;

// returns true if there is an intersection between ray and sp, stores the
// coords of the intersection in intersection_point
bool	sp_get_intersection(const t_sphere *sp, const t_ray *ray,
					t_vec3 *intersection_point);

// CYLINDER
typedef struct s_cylinder
{
	t_vec3	center;
	t_vec3	top;
	double	radius;
	double	height;
}	t_cylinder;

// returns true if there is an intersection between ray and cy, stores the
// coords of the intersection in intersection_point
bool	cy_get_intersection(const t_cylinder *cy, const t_ray *ray,
					t_vec3 *intersection_point);

// PLANE
typedef struct s_plane
{
	t_vec3	center;
	t_vec3	top;
	double	width;
	double	height;
}	t_plane;

// returns true if there is an intersection between ray and pl, stores the
// coords of the intersection in intersection_point
bool	pl_get_intersection(const t_plane *pl, const t_ray *ray,
					t_vec3 *intersection_point);



typedef	struct	s_minirt
{
	void	*mlx_ptr;
	void	*mlx_win;
	t_list	*garbage_collector; // change the name of this if neccesary
}	t_minirt;

#endif
