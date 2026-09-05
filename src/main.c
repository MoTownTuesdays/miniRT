/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 12:34:57 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/04 14:40:24 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minirt.h"
#include <fcntl.h>
#include <unistd.h>

#define PARSER_FAILURE_MSG "parser failed\n"
#define MAX_BOUNCES 5

int main(int argc, char **argv) {
      int fd;
      t_scene sc;

      if (argc < 2)
            return (1);
      fd = open(argv[1], O_RDONLY);
      if (parse_rt_file(fd, &sc) == false) {
            close(fd);
            printf(PARSER_FAILURE_MSG);
            exit(EXIT_FAILURE);
      }
      close(fd);
      // print_scene(sc);

      int u;
      int v;
      int pixel_color;
      t_ray initial_ray;
      t_viewport vp;
      t_mlx mlx;
      init_camera(&sc.camera);
      init_viewport(&vp, &sc.camera);
      init_mlx_win(&mlx);

      u = 0;
      while (u < WIN_WIDTH) {
            v = 0;
            while (v < WIN_HEIGHT) {
                  initial_ray = make_ray(
                      &sc.camera, get_pixel_point(&sc.camera, &vp, u, v));
                  pixel_color =
                      trace_ray(&sc, initial_ray, 0xFFFFFF, MAX_BOUNCES);
                  put_pixel(&mlx.img, u, v, pixel_color);
                  v++;
            }
            u++;
      }

      scene_free(&sc);
      mlx_put_image_to_window(&mlx.mlx_ptr, mlx.mlx_ptr, &mlx.img, 0, 0);

      return (0);
}
