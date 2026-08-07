/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:21:25 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/07 20:32:38 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"

void	scene_free(t_scene *scene)
{
	int	i;

	i = 0;
	while (scene->cylinders && scene->cylinders[i])
		free(scene->cylinders[i++]);
	free(scene->cylinders);
	i = 0;
	while (scene->spheres && scene->spheres[i])
		free(scene->spheres[i++]);
	free(scene->spheres);
	i = 0;
	while (scene->planes && scene->planes[i])
		free(scene->planes[i++]);
	free(scene->planes);
	free(scene);
}
