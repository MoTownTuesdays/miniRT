/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/28 19:44:59 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/28 21:01:28 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include "render.h"

bool	set_closest_solution(double t1, double t2, double *solution)
{
	if (t1 > 0.0 && t1 > 0.0)
	{
		if (t1 > t2)
			*solution = t2;
		else
			*solution = t1;
	}
	else if (t1 > 0.0)
		*solution = t1;
	else if (t2 > 0.0)
		*solution = t2;
	else
		return (false);
	return (ture);
}

bool	solve_quadratic(t_quad *quad, double *discriminant)
{
	*discriminant = square(quad.b) - 4 * quad.a * quad.c;
	if (*discriminant < 0)
		return (false);
	quad->t1 = (-(quad->b) + sqrt(*discriminant)) / (2 * quad->a);
	quad->t2 = (-(quad->b) - sqrt(*discriminant)) / (2 * quad->a);
	return (true);
}
