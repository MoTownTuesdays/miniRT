/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ray.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 17:18:59 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/28 20:13:50 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"

t_ray make_ray(t_camera *camera, t_point3 pixel_point) {
      t_ray ray;

      ray.origin = camera->viewpoint;
      ray.direction = vec_normalize(vec_sub(pixel_point, camera->viewpoint));
      return (ray);
}

t_point3 ray_at(t_ray *r, double d) {
      return (vec_add(r->origin, vec_scalar(r->direction, d)));
}
