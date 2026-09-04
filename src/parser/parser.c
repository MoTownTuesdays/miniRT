/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 18:24:41 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/04 14:42:42 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static bool	parse_by_identifier(char *s, t_scene *scene);
static bool	check_duplicate(char *identifier);
static char	*get_identifier(char **s);

bool	parse_rt_file(int fd, t_scene *sc)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		if (!parse_by_identifier(line, sc))
		{
			drain_gnl(fd);
			return (NULL);
		}
		free(line);
		line = get_next_line(fd);
	}
	return (sc);
}

bool	parse_by_identifier(char *s, t_scene *scene)
{
	char	*identifier;

	if (check_duplicate(s))
		return (false);
	identifier = get_identifier(&s);
	if (!identifier)
		return (false);
	if (*identifier == *AMBIENT_LIGHTING)
		return (parse_ambient_lighting(s, &scene->ambient_light));
	else if (*identifier == *CAMERA)
		return (parse_camera(s, &scene->camera));
	else if (*identifier == *LIGHT)
		return (parse_light(s, &scene->light));
	else if (identifier[0] == PLANE[0] && identifier[1] == PLANE[1])
		return (parse_plane(s, &scene->planes));
	else if (identifier[0] == CYLINDER[0] && identifier[1] == CYLINDER[1])
		return (parse_cylinder(s, &scene->cylinders));
	else if (identifier[0] == SPHERE[0] && identifier[1] == SPHERE[1])
		return (parse_sphere(s, &scene->spheres));
	else
		return (!skip_spaces(&s));
}

static bool	check_duplicate(char *identifier)
{
	static bool	camera = false;
	static bool	ambient_light = false;
	static bool	light = false;
	bool		duplicate;

	duplicate = (camera && *identifier == *CAMERA) || (ambient_light
			&& *identifier == *AMBIENT_LIGHTING) || (light
			&& *identifier == *LIGHT);
	camera = camera || *identifier == *CAMERA;
	ambient_light = ambient_light || *identifier == *AMBIENT_LIGHTING;
	light = light || *identifier == *LIGHT;
	return (duplicate);
}

static char	*get_identifier(char **s)
{
	char	*start;

	start = *s;
	if (!ft_isspace(**s))
	{
		(*s)++;
		if (!ft_isspace(**s))
			(*s)++;
		if (!ft_isspace(**s) || !skip_spaces(s))
			return (NULL);
	}
	return (start);
}
