/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_geometry.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:20:13 by pbindl            #+#    #+#             */
/*   Updated: 2026/09/16 19:20:22 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "limits.h"
#include "parser.h"

bool	parse_plane(char *s, t_plane ***planes)
{
	int		size;
	t_plane	**nplanes;
	t_plane	*pl;

	size = 0;
	while (*planes && (*planes)[size])
		size++;
	nplanes = ft_calloc(size + 2, sizeof(t_plane *));
	if (!nplanes)
		return (false);
	ft_memcpy(nplanes, *planes, size * sizeof(t_plane *));
	free(*planes);
	*planes = nplanes;
	nplanes[size] = malloc(sizeof(t_plane));
	pl = nplanes[size];
	if (!pl)
		return (false);
	if (!parse_coords(&s, &pl->center, 0, 0))
		return (false);
	if (!parse_coords(&s, &pl->normal, -1.0, 1.0))
		return (false);
	pl->normal = vec_normalize(pl->normal);
	pl->rgb = parse_color(s);
	return (pl->rgb >= 0);
}

bool	parse_cylinder(char *s, t_cylinder ***cylinders)
{
	int			size;
	t_cylinder	**ncylinders;
	t_cylinder	*cy;

	size = 0;
	while (*cylinders && (*cylinders)[size])
		size++;
	ncylinders = ft_calloc(size + 2, sizeof(t_cylinder *));
	if (!ncylinders)
		return (false);
	ft_memcpy(ncylinders, *cylinders, size * sizeof(t_cylinder *));
	free(*cylinders);
	*cylinders = ncylinders;
	ncylinders[size] = malloc(sizeof(t_cylinder));
	cy = ncylinders[size];
	if (!cy || !parse_coords(&s, &cy->center, 0, 0))
		return (false);
	if (!parse_coords(&s, &cy->normal, -1.0, 1.0))
		return (false);
	cy->normal = vec_normalize(cy->normal);
	errno = 0;
	cy->radius = atof_range(&s, 0, INFINITY) / 2;
	cy->height = atof_range(&s, 0, INFINITY);
	cy->rgb = parse_color(s);
	return (cy->rgb >= 0 && errno == 0);
}

bool	parse_sphere(char *s, t_sphere ***spheres)
{
	int			size;
	t_sphere	**nspheres;
	t_sphere	*sp;

	size = 0;
	while (*spheres && (*spheres)[size])
		size++;
	nspheres = ft_calloc(size + 2, sizeof(t_sphere *));
	if (!nspheres)
		return (false);
	ft_memcpy(nspheres, *spheres, size * sizeof(t_sphere *));
	free(*spheres);
	*spheres = nspheres;
	nspheres[size] = malloc(sizeof(t_sphere));
	sp = nspheres[size];
	if (!sp)
		return (false);
	if (!parse_coords(&s, &sp->center, 0, 0))
		return (false);
	errno = 0;
	sp->radius = atof_range(&s, 0, INFINITY) / 2;
	sp->rgb = parse_color(s);
	return (sp->rgb >= 0 && errno == 0);
}
