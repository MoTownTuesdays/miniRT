/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:09:54 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/25 16:35:16 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "minirt.h"
# include <float.h>
// Norminette missdetects the "float" in float.h,
// see https://github.com/42School/norminette/issues/470

# define PARSER_FAILURE_MSG		"The Config File is of bad Format.\n"

# define AMBIENT_LIGHTING		"A"
# define CAMERA					"C"
# define LIGHT					"L"
# define SPHERE					"sp"
# define PLANE					"pl"
# define CYLINDER				"cy"

bool	ft_isspace(char c);
bool	skip_spaces(char **s);
void	drain_gnl(int fd);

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

bool	parse_rt_file(int fd, t_scene *sc);

#endif
