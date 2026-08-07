/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:26:03 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/07 19:27:56 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

bool	skip_spaces(char **s)
{
	if (!s || !*s)
		return (false);
	while (ft_isspace(**s))
		(*s)++;
	return (**s != 0);
}

float	atof_range(char **s, float lower, float upper)
{
	int		int_part;
	int		fraction_part;
	float	out;

	int_part = atoi_range(s, 0, 0);
	if (**s != '.' || errno == EINVAL)
		return ((float)int_part);
	fraction_part = ft_atoi(++(*s));
	while (ft_isdigit(**s))
		(*s)++;
	out = int_part + 0.1 * fraction_part;
	if ((out < lower || out > upper) && lower != upper)
		errno = EINVAL;
	return (out);
}

int	atoi_range(char **s, int lower, int upper)
{
	bool	digit_present;
	int		out;

	digit_present = false;
	out = ft_atoi(*s);
	while (ft_isspace(**s))
		(*s)++;
	*s += **s == '-';
	while (ft_isdigit(**s))
	{
		digit_present = true;
		(*s)++;
	}
	if (!digit_present || ((out < lower || out > upper) && lower != upper))
		errno = EINVAL;
	return (out);
}

bool	parse_coords(char **s, t_vec3 *target, float lower, float upper)
{
	target->x = atof_range(s, 0, 0);
	if (**s != ',')
		return (false);
	(*s)++;
	if (!ft_isdigit(**s) && **s != '-')
		return (false);
	target->y = atof_range(s, 0, 0);
	if (**s != ',')
		return (false);
	(*s)++;
	if (!ft_isdigit(**s) && **s != '-')
		return (false);
	target->z = atof_range(s, 0, 0);
	if (target->x < lower || target->x > upper || target->y < lower
		|| target->y > upper || target->z < lower || target->z > upper)
		return (lower == upper);
	return (true);
}

int	parse_color(char *s)
{
	int	r;
	int	g;
	int	b;

	r = ft_atoi(s);
	if (r < 0 || r > 255)
		return (-1);
	while (s && *s != ',')
		s++;
	if (!s)
		return (-1);
	g = ft_atoi(++s);
	if (g < 0 || g > 255)
		return (-1);
	while (s && *s != ',')
		s++;
	if (!s)
		return (-1);
	b = ft_atoi(++s);
	if (b < 0 || b > 255)
		return (-1);
	return ((r << 16) | (g << 8) | b);
}
