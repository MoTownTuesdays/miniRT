/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:54:56 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/07 14:55:27 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "../../include/minirt.h"

# define VIEWPORT_DISTANCE 1
# define EPSILON 1e-9

typedef struct s_quadratic_solution
{
	double	a;
	double	b;
	double	c;
	double	t1;
	double	t2;
	double	discriminant;
}			t_quad;

bool		set_closest_solution(double t1, double t2, double *solution);
bool		solve_quadratic(t_quad *quad);
void		cy_set_quadratic_values(const t_cylinder *cy, const t_ray *ray,
				t_vec3 *oc, t_quad *quad);

#endif
