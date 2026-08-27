/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 17:19:14 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/26 15:35:35 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RENDER_H
# define RENDER_H


# define VIEWPORT_DISTANCE		1
# define EPSILON				1e10-6


typedef struct s_quadratic_solution
{
	double	a;
	double	b;
	double	c;
	double	t1;
	double	t2;
}	t_quad;

inline double	degree_to_radian(double degree);


#endif
