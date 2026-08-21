/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 18:01:01 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/21 17:53:28 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"

void	init_camera(t_camera *camera)
{
	t_vec3	world_up;

	camera->forward = vec_normalize(camera->orientation);
	world_up = (t_vec3){0, 1, 0};
	if (is_parallel_dot(camera->forward, world_up))
	{
		world_up = (t_vec3){1, 0 ,0};
		if (is_parallel_dot(camera->forward, world_up))
			world_up = (t_vec3){0, 0, 1};
	}
	camera->right = vec_normalize(vec_cross(camera->forward, world_up));
	camera->up = vec_cross(camera->forward, camera->right);
}

void	init_viewport(t_viewport *viewport, t_camera *camera)
{
	viewport->center = (t_point3)
		vec_add(camera->viewpoint, vec_scalar(camera->forward, VP_ARBITRARY));

}
