#ifndef MINIRT_H
#define MINIRT_H

#include <stdbool.h>

typedef struct s_vec3 {
      float x;
      float y;
      float z;
} t_vec3;

// makes a copy of v
inline t_vec3 *vec_dup(t_vec3 *v);
// add src to dst, result is stored in dst, dst is returned
inline t_vec3 *vec_combine(t_vec3 *dst, const t_vec3 *src);
// add f to dst, result gets stored in dst, dst is returned
inline t_vec3 *vec_add(t_vec3 *dst, float f);
// scalar product of dst and f, result is stored in dst, dst is returned
inline t_vec3 *vec_pscalar(t_vec3 *dst, float mult);
// cross product of v1 and v2, result is stored in v1, v1 is returned
inline t_vec3 *vec_pcross(t_vec3 *v1, const t_vec3 *v2);

typedef struct s_ray {
      t_vec3 origin;
      t_vec3 direction;
} t_ray;

// returns point on r that is d units in front of r's origin.
inline t_vec3 ray_at(t_ray *r, float d);

#endif
