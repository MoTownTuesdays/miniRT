/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops_1.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:17 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/20 14:53:03 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

t_vec3	*normalize(t_vec3 *src)
{
	double	magnitude;
	t_vec3	*out;

	out = malloc (sizeof(t_vec3));
	if (!out)
		return (NULL);
	magnitude = vec_magnitude(src);
	if (magnitude == 0)
		return (NULL);
	out->x = src->x / magnitude;
	out->y = src->y / magnitude;
	out->z = src->z / magnitude;
	return (out);
}
