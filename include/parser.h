/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:09:54 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/17 16:48:17 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARSER_H
# define PARSER_H

# include "minirt.h"

# define AMBIENT_LIGHTING "A"
# define CAMERA "C"
# define LIGHT "L"
# define SPHERE "sp"
# define PLANE "pl"
# define CYLINDER "cy"
# define COMMENT "#"

bool			ft_isspace(char c);
bool			skip_spaces(char **s);

unsigned int	atou_range(char **s, int lower, int upper, int *sign);
double			atof_range(char **s, double lower, double upper);

bool			parse_coords(char **s, t_vec3 *target, double lower,
					double upper);
int				parse_color(char *s);
bool			parse_ambient_lighting(char *s, t_ambient_light *ambient_light);
bool			parse_camera(char *s, t_camera *camera);
bool			parse_light(char *s, t_light *light);
bool			parse_plane(char *s, t_plane ***planes);
bool			parse_cylinder(char *s, t_cylinder ***cylinders);
bool			parse_sphere(char *s, t_sphere ***spheres);
bool			verify_range(double n, double lower, double upper);

bool			check_duplicate(char *identifier);
char			*get_identifier(char **s);

void			drain_gnl(int fd);

bool			parse_by_identifier(char *s, t_scene *scene);
#endif
