/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_unique_structures.c                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:23:31 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/07 15:53:47 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

bool	parse_ambient_lighting(char *s, t_ambient_light *ambient_light)
{
	float	ratio;
	int		color;

	if (*s != '-' && !ft_isdigit(*s) && !ft_isspace(*s))
		return (false);
	errno = 0;
	ratio = atof_range(&s, 0.0, 1.0);
	s++;
	if (errno == EINVAL || !skip_spaces(&s))
		return (false);
	color = parse_color(s);
	if (color < 0)
		return (false);
	ambient_light->brightness = ratio;
	ambient_light->rgb = color;
	return (true);
}

bool	parse_camera(char *s, t_camera *camera)
{
	int	sign;

	printf("CAMERA\n");
	if (*s != '-' && !ft_isdigit(*s) && !ft_isspace(*s))
		return (false);
	printf("CAMERA after digits parsed\n");
	if (!parse_coords(&s, &camera->viewpoint, 0, 0))
		return (false);
	printf("CAMERA after viewpoint parsed\n");
	if (!parse_coords(&s, &camera->orientation, 0, 0))
		return (false);
	printf("CAMERA after coords parsed\n");
	errno = 0;
	camera->fov = (int) atou_range(&s, 0, 180, &sign);
	return (errno != EINVAL);
}

bool	parse_light(char *s, t_light *light)
{
	if (*s != '-' && !ft_isdigit(*s) && !ft_isspace(*s))
		return (false);
	printf("skipped spaces\n");
	if (!parse_coords(&s, &light->center, 0, 0))
		return (false);
	printf("parsed coords\n");
	errno = 0;
	light->brightness = atof_range(&s, 0.0, 1.0);
	light->rgb = parse_color(s);
	return (light->rgb >= 0 && errno == 0);
}
