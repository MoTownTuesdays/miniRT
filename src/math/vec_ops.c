/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   vec_ops.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:24 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/19 11:50:26 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

double	vec_magnitude(t_vec3 *vec)
{
	return (sqrt(pow(vec->x, 2) + pow(vec->y, 2) + pow(vec->z, 2)));
}

double	vec_pdot(t_vec3 *v1, t_vec3 *v2)
{
	return ((v1->x * v2->x) + (v1->y * v2->y) + (v1->z * v2->z));
}

t_vec3	*vec_dup(t_vec3 *vec)
{

}

t_vec3	*vec_add_scalar(t_vec3 *vec, double f)
{
	return (vec->x += f, vec->y += f,vec->z += f, vec);
}

t_vec3	*vec_add(t_vec3 *dst, const t_vec3 *src)
{
	return (dst->x += src->x, dst->y += src->y, dst->z += src->z, dst);
}
