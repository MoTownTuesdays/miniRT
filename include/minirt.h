/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:07:46 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/04 14:41:22 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include "../get_next_line/get_next_line.h"
# include "../libft/libft.h"
# include <errno.h>
# include <stdbool.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>
# include <stdint.h> // for uint8_t1
# include <errno.h>
# include "libft/libft.h"
# include "minilibx-linux/mlx.h"

//mlx window Width
# define WIN_WIDTH			1920
//mlx window height
# define WIN_HEIGHT			1080

// VECTOR
typedef struct s_vec3
{
	float			x;
	float			y;
	float			z;
}					t_vec3;

// use for when it's point and not a vector
typedef t_vec3	t_point3;

inline	double	square(double x);
// add src to dst
inline	t_vec3	vec_add(t_vec3 dst, t_vec3 src);
// subtract v1 from v2
inline	t_vec3	vec_sub(t_vec3 v1, t_vec3 v2);
// scalar product of dst and f
inline	t_vec3	vec_scalar(t_vec3 dst, double mult);
// cross product of v1 and v2
inline t_vec3	vec_cross(t_vec3 v1, t_vec3 v2);
//magnitude of the vector v
inline	double	vec_magnitude(t_vec3 vec);
// dot product of two vectors
inline	double	vec_dot(t_vec3 v1, t_vec3 v2);
// normlizing a vector
t_vec3	vec_normalize(t_vec3 src);

// not sure if it'll be needed
bool	is_parallel_cross(t_vec3 v1, t_vec3 v2);

inline bool	is_parallel_dot(t_vec3 v1, t_vec3 v2);

// RAY
typedef struct s_ray
{
	t_point3	origin;
	t_vec3		direction;
}	t_ray;

// returns point on r that is d units in front of r's origin.
inline t_point3		ray_at(t_ray *r, double d);

// SPHERE
typedef struct s_sphere
{
	t_point3	center;
	double		radius;
	int			rgb;
}	t_sphere;

// returns true if there is an intersection between ray and sp, stores the
// point of the intersection in hit_point
bool				sp_get_intersection(const t_sphere *sp, const t_ray *ray,
						t_point3 *hit_point);

// CYLINDER
typedef struct s_cylinder
{
	t_point3	center;
	t_vec3		normal;
	double		radius;
	double		height;
	int			rgb;
}	t_cylinder;

// returns true if there is an intersection between ray and cy, stores the
// point of the intersection in hit_point
bool				cy_get_intersection(const t_cylinder *cy, const t_ray *ray,
						t_point3 *hit_point);

// PLANE
typedef struct s_plane
{
	t_point3	center;
	t_vec3		normal;
	int			rgb;
}	t_plane;

// returns true if there is an intersection between ray and pl, stores the
// point of the intersection in hit_point
bool				pl_get_intersection(const t_plane *pl, const t_ray *ray,
						t_point3 *hit_point);

typedef struct s_light
{
	t_point3	center;
	float		brightness;
	int			rgb;
}	t_light;

typedef struct s_ambient_light
{
	double	brightness;
	int		rgb;
}	t_ambient_light;

typedef struct s_camera
{
	double		fov;
	t_point3	viewpoint;
	t_vec3		orientation;
	t_vec3		forward;
	t_vec3		right; /* vec pointing horizontally across camera's view */
	t_vec3		up; /* camera's actual up direction */
}	t_camera;

typedef struct s_viewport
{
	t_point3	center;
	t_vec3		top_left; /* choosen cuz mlx_image coordinates start at (0, 0) top-left */
	double		width;
	double		height;
	double		pxl_width;
	double		pxl_height;
}	t_viewport;

typedef struct s_scene
{
	t_cylinder		**cylinders;
	t_sphere		**spheres;
	t_plane			**planes;
	t_light			light;
	t_ambient_light	ambient_light;
	t_camera		camera;
	t_viewport		viewport;
}					t_scene;

void	scene_free(t_scene *scene);
bool	parse_rt_file(int fd, t_scene *sc);
void	print_scene(const t_scene *scene);


# define KEY_ESC		65307


typedef struct s_img
{
	void	*ptr;
	char	*addr;
	int		bpp; //bits per pixel
	int		line_len;
	int		endian;
}	t_img;

typedef struct s_mlx_data
{
	void	*mlx_ptr;
	void	*win_ptr;
	t_img	img;
}	t_mlx;

// to init the mlx_win
bool	init_mlx_win(t_mlx *data);

//This simply encodes red, green, and blue values into returned integer.
inline int	encode_rgb(uint8_t red, uint8_t green, uint8_t blue);

inline double	degree_to_radian(double degree);
void			init_camera(t_camera *camera);
void			init_viewport(t_viewport *viewport, t_camera *camera);
t_point3		get_pixel_point(t_camera *camera, t_viewport viewport, int x, int y);
void			test_rays(t_camera *cam, t_viewport *vp, int x, int y);


t_ray	make_ray(t_camera *camera, t_point3 pixel_point);

#endif
