/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:54:56 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/16 19:42:26 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

#include "minirt.h"

# define VIEWPORT_DISTANCE 1

typedef struct s_quadratic_solution
{
	float	a;
	float	b;
	float	c;
	float	t1;
	float	t2;
	float	discriminant;
	float	d_dot_n;
	float	oc_dot_n;
}			t_quad;

bool		set_closest_solution(float t1, float t2, float *solution);
bool		solve_quadratic(t_quad *quad);

#endif
