#include "minirt.h"

t_vec3	*vec_pscalar(t_vec3 *dst, double mult)
{
	return (dst->x *= mult, dst->y *= mult, dst->z *= mult, dst);
}

t_vec3	*vec_pcross(t_vec3 *v1, const t_vec3 *v2)
{
	t_vec3	tmp;

	return (tmp = *v1, v1->x = tmp.y * v2->z - tmp.z * v2->y,
		v1->y = tmp.z * v2->x - tmp.x * v2->z,
		v1->z = tmp.x * v2->y - tmp.y * v2->x, v1);
}

