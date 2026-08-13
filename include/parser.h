/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:09:54 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/12 16:56:19 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "../../include/minirt.h"
# include <float.h>

# define AMBIENT_LIGHTING	"A"
# define CAMERA				"C"
# define LIGHT				"L"
# define SPHERE				"sp"
# define PLANE				"pl"
# define CYLINDER			"cy"

bool	ft_isspace(char c);
bool	skip_spaces(char **s);

int		atoi_range(char **s, int lower, int upper);
float	atof_range(char **s, float lower, float upper);

bool	parse_coords(char **s, t_vec3 *target, float lower, float upper);
int		parse_color(char *s);
bool	parse_ambient_lighting(char *s, t_ambient_light *ambient_light);
bool	parse_camera(char *s, t_camera *camera);
bool	parse_light(char *s, t_light *light);
bool	parse_plane(char *s, t_plane ***planes);
bool	parse_cylinder(char *s, t_cylinder ***cylinders);
bool	parse_sphere(char *s, t_sphere ***spheres);

bool	check_duplicate(char *identifier);
char	*get_identifier(char **s);

bool	parse_by_identifier(char *s, t_scene *scene);
t_scene	*parse_rt_file(int fd);

#endif
