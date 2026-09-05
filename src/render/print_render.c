/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_render.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/25 15:58:44 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/25 16:18:08 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"

static void	print_vec(t_vec3 v);
static void	print_point(t_point3 p);


static void	print_point(t_point3 p)
{
	printf("Point: x=%f, y=%f, z=%f\n", p.x, p.y, p.z);
}

static void	print_vec(t_vec3 v)
{
	printf("Vector: x=%f, y=%f, z=%f\n", v.x, v.y, v.z);
}

