/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minirt.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:07:46 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/09 22:20:49 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIRT_H
# define MINIRT_H

# include "libft.h"
# include "mlx.h"
# include <errno.h>
# include <inttypes.h>
# include <math.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdio.h>
# include <stdlib.h>

# define WINDOW_NAME "MiniRT"
# define WIN_WIDTH 1920.0
# define WIN_HEIGHT 1080.0
# define KEY_ESC 65307

# define WHITE 0xFFFFFF
# define BLACK 0

# define EPSILON 1e-9

// VECTOR
typedef struct s_vec3
{
	double			x;
	double			y;
	double			z;
}					t_vec3;

// use for when it's point and not a vector
typedef t_vec3		t_point3;
typedef t_vec3          t_color3;

double fast_inv_sqrt(double number);
double		square(double xo);
// add src to dst
t_vec3				vec_add(t_vec3 dst, t_vec3 src);
// subtract v1 from v2
t_vec3				vec_sub(t_vec3 v1, t_vec3 v2);
// scalar product of dst and f
t_vec3				vec_scalar(t_vec3 dst, double mult);
// cross product of v1 and v2
t_vec3				vec_cross(t_vec3 v1, t_vec3 v2);
// magnitude of the vector v
double				vec_magnitude(t_vec3 vec);
// dot product of two vectors
double				vec_dot(t_vec3 v1, t_vec3 v2);
// normlizing a vector
t_vec3				vec_normalize(t_vec3 src);

double				distance(t_vec3 *a, t_vec3 *b);

// not sure if it'll be needed
bool				is_parallel_cross(t_vec3 v1, t_vec3 v2);

bool				is_parallel_dot(t_vec3 v1, t_vec3 v2);

// RAY
typedef struct s_ray
{
	t_point3		origin;
	t_vec3			direction;
}					t_ray;

// returns point on r that is d units in front of r's origin.
t_point3			ray_at(t_ray *r, double d);

// SPHERE
typedef struct s_sphere
{
	t_point3		center;
	double			radius;
	int				rgb;
      t_color3                normalized_rgb;
}					t_sphere;

// returns true if there is an intersection between ray and sp, stores the
// point of the intersection in hit_point
bool				sp_get_intersection(const t_sphere *sp, t_ray *ray,
						t_point3 *hit_point);

// CYLINDER
typedef struct s_cylinder
{
	t_point3		center;
	t_vec3			normal;
	double			radius;
	double			height;
	int				rgb;
      t_color3                normalized_rgb;
}					t_cylinder;

// returns true if there is an intersection between ray and cy, stores the
// point of the intersection in hit_point
bool				cy_get_intersection(const t_cylinder *cy, t_ray *ray,
						t_point3 *hit_point);

// PLANE
typedef struct s_plane
{
	t_point3		center;
	t_vec3			normal;
	int				rgb;
      t_color3                normalized_rgb;
}					t_plane;

// returns true if there is an intersection between ray and pl, stores the
// point of the intersection in hit_point
bool				pl_get_intersection(const t_plane *pl, t_ray *ray,
						t_point3 *hit_point);

typedef struct s_light
{
	t_point3		center;
	float			brightness;
	int				rgb;
      t_color3                normalized_rgb;
}					t_light;

typedef struct s_ambient_light
{
	double			brightness;
	int				rgb;
      t_color3                normalized_rgb;
}					t_ambient_light;

typedef struct s_camera
{
	double			fov;
	t_point3		viewpoint;
	t_vec3			orientation;
	t_vec3			forward;
	t_vec3 right; /* vec pointing horizontally across camera's view */
	t_vec3 up;    /* camera's actual up direction */
}					t_camera;

typedef struct s_viewport
{
	t_point3		center;
	t_vec3 top_left; /* choosen cuz mlx_image coordinates start at (0,
		0) top-left */
	double			width;
	double			height;
	double			pxl_width;
	double			pxl_height;
}					t_viewport;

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

void				scene_free(t_scene *scene);
bool				parse_rt_file(int fd, t_scene *sc);
void				print_scene(const t_scene *scene);

typedef struct s_img
{
	void			*ptr;
	char			*addr;
	int bpp; // bits per pixel
	int				line_len;
	int				endian;
}					t_img;

typedef struct s_mlx_data
{
	void			*mlx_ptr;
	void			*win_ptr;
	t_img			img;
}					t_mlx;

// to init the mlx_win
bool				init_mlx(t_mlx *data);
int					handle_key(int keycode, void *param);
int					handle_close(t_mlx *data);
void				put_pixel(t_img *img, int x, int y, int color);

// This simply encodes red, green, and blue values into returned integer.
int					encode_rgb(int red, int green, int blue);
t_vec3				decode_rgb(int color);
void normalize_all_colors(t_scene *sc);

double				degree_to_radian(double degree);
void				init_camera(t_camera *camera);
void				init_viewport(t_viewport *viewport, t_camera *camera);
t_point3			get_pixel_point(t_camera *camera, t_viewport *vp, int x,
						int y);
void				test_rays(t_camera *cam, t_viewport *vp, int x, int y);

t_ray				make_ray(t_camera *camera, t_point3 pixel_point);
int					raytracer(t_scene *sc, t_ray ray);

#endif
