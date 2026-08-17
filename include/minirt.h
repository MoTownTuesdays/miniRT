#ifndef MINIRT_H
# define MINIRT_H

# include <stdbool.h>
# include <fcntl.h>
# include <stdlib.h>
# include <stdio.h>
# include <math.h>
# include <stdint.h> // for uint8_t1
# include "libft/libft.h"
# include "minilibx-linux/mlx.h"

# define WIN_WIDTH		1920
# define WIN_HEIGHT		1080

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


# define KEY_ESC		65307
# define MLX_ERROR		-1

typedef	struct	s_mlx_data
{
	void	*mlx_ptr;
	void	*win_ptr;
	void	*img;
}	t_mlx_data;

// to init the mlx_win
int			init_mlx_win(t_mlx_data *rt);

//This code will simply encode
// the red, green, and blue values into the returned integer.
inline int	encode_rgb(uint8_t red, uint8_t green, uint8_t blue);


#endif
