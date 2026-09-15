/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   math.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:24 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/09 18:16:41 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double fast_inv_sqrt(double number) {
      long i;
      float x2;
      float y;

      x2 = ((float)number) * 0.5F;
      y = number;
      i = *(long *) &y;
      i  = 0x5f3759df - ( i >> 1 );
      y = *(float *) &i;
      y = y * (1.5F - (x2 * y * y));

      return (double)y;
}

inline double	vec_magnitude(t_vec3 vec)
{
	return (sqrt(pow(vec.x, 2) + pow(vec.y, 2) + pow(vec.z, 2)));
}

inline double	vec_dot(t_vec3 v1, t_vec3 v2)
{
	return ((v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z));
}

inline t_vec3	vec_add(t_vec3 dst, t_vec3 src)
{
	return ((t_vec3){dst.x += src.x, dst.y += src.y, dst.z += src.z});
}

inline t_vec3	vec_scalar(t_vec3 dst, double mult)
{
	return ((t_vec3){dst.x *= mult, dst.y *= mult, dst.z *= mult});
}

inline t_vec3	vec_sub(t_vec3 v1, t_vec3 v2)
{
	return ((t_vec3){v1.x -= v2.x, v1.y -= v2.y, v1.z -= v2.z});
}
