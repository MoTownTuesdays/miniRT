/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 18:24:41 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/07 20:36:50 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <fcntl.h>
// Norminette missdetects the "float" in float.h,
// see https://github.com/42School/norminette/issues/470
#include "parser.h"

bool	ft_isspace(char c)
{
	return (c == 32 || (c >= 8 && c <= 11));
}

bool	check_duplicate(char *identifier)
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

char	*get_identifier(char **s)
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

t_scene	*parse_rt_file(int fd)
{
	t_scene	*out;
	char	*line;

	out = ft_calloc(1, sizeof(t_scene));
	if (!out)
		return (NULL);
	line = get_next_line(fd);
	while (line)
	{
		if (!parse_by_identifier(line, out))
			return (free(line), scene_free(out), NULL);
		free(line);
		line = get_next_line(fd);
	}
	return (out);
}
