/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/07 14:54:56 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/17 16:48:40 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H

# include "minirt.h"

# define VIEWPORT_DISTANCE 1

typedef struct s_quadratic_solution
{
	double	a;
	double	b;
	double	c;
	double	t1;
	double	t2;
	double	discriminant;
	double	d_dot_n;
	double	oc_dot_n;
}			t_quad;

bool		set_closest_solution(double t1, double t2, double *solution);
bool		solve_quadratic(t_quad *quad);

#endif
