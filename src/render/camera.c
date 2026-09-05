/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 18:01:01 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/04 14:50:20 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"
#include "render.h"

void init_camera(t_camera *camera) {
      t_vec3 world_up;

      camera->forward = vec_normalize(camera->orientation);
      world_up = (t_vec3){0, 1, 0};
      if (is_parallel_dot(camera->forward, world_up)) {
            world_up = (t_vec3){1, 0, 0};
            if (is_parallel_dot(camera->forward, world_up))
                  world_up = (t_vec3){0, 0, 1};
      }
      camera->right = vec_normalize(vec_cross(camera->forward, world_up));
      camera->up = vec_cross(camera->forward, camera->right);
}

void init_viewport(t_viewport *viewport, t_camera *camera) {
      viewport->center = (t_point3)vec_add(
          camera->viewpoint, vec_scalar(camera->forward, VIEWPORT_DISTANCE));
      viewport->width =
          2 * VIEWPORT_DISTANCE * tan(degree_to_radian(camera->fov) / 2);
      viewport->height = viewport->width * (WIN_HEIGHT / WIN_WIDTH);
      viewport->pxl_width = viewport->width / WIN_WIDTH;
      viewport->pxl_height = viewport->height / WIN_HEIGHT;
      /*viewport->top_left = viewport->center -
                           camera->right * (viewport->width / 2) +
                           camera->up * (viewport->height / 2);*/

      viewport->top_left =
          vec_add(vec_sub(viewport->center,
                          vec_scalar(camera->right, viewport->width / 2)),
                  vec_scalar(camera->up, viewport->height / 2));
}

t_point3 get_pixel_point(t_camera *camera, t_viewport *vp, int x, int y) {
      t_point3 point;
      double x_offset;
      double y_offset;

      x_offset = (x + 0.5) * vp->pxl_width;
      // this 0.5 so we tray to pass the ray through the center of the pixel
      y_offset = (y + 0.5) * vp->pxl_height;
      point = vp->top_left;
      point = vec_add(point, vec_scalar(camera->right, x_offset));
      point = vec_add(point, vec_scalar(camera->up, -y_offset));
      return (point);
}
