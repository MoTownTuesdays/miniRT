/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:26:03 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/09 22:42:33 by pbindl           ###   ########.fr       */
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

double	atof_range(char **s, double lower, double upper)
{
	int		int_part;
	int		sign;
	double	fraction_part;
	double	out;

	int_part = atou_range(s, 0, 0, &sign);
	if (**s != '.' || errno == EINVAL)
		return ((double)int_part);
	fraction_part = (double)ft_atoi(++(*s));
	while (ft_isdigit(**s))
		(*s)++;
	out = abs(int_part);
	if (fraction_part != 0)
		out += fraction_part / pow(10.0, floor(log10(fraction_part)) + 1);
	if (!verify_range(out, lower, upper))
		errno = EINVAL;
	return (out * sign);
}

unsigned int	atou_range(char **s, int lower, int upper, int *sign)
{
	bool	digit_present;
	int		out;

	digit_present = false;
	out = ft_atoi(*s);
	while (ft_isspace(**s))
		(*s)++;
	*sign = ((**s == '-') * -1) + (**s != '-');
	*s += (**s == '-');
	while (ft_isdigit(**s))
	{
		digit_present = true;
		(*s)++;
	}
	if (!digit_present || !verify_range(out * (*sign), lower, upper))
	{
		errno = EINVAL;
		printf("%f: %d, %d\n", (double)out, lower, upper);
	}
	return (out);
}

bool	parse_coords(char **s, t_vec3 *target, double lower, double upper)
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
	if (!verify_range(target->x, lower, upper) || !verify_range(target->y,
			lower, upper) || !verify_range(target->z, lower, upper))
		return (false);
	return (errno == 0);
}

int	parse_color(char *s)
{
	t_vec3	values;

	if (!parse_coords(&s, &values, 0, 255))
		return (-1);
	return (encode_rgb(values.x, values.y, values.z));
}
