/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 12:34:57 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/15 17:06:16 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include <fcntl.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define PARSER_FAILURE_MSG "parser failed\n"
#define MAX_BOUNCES 5

void	run_algo(t_scene *sc, t_img *img, t_viewport *vp)
{
	int		u;
	int		v;
	int		pixel_color;
	t_ray	initial_ray;

	u = 0;
	while (u < (int)WIN_WIDTH)
	{
		v = 0;
		while (v < (int)WIN_HEIGHT)
		{
			initial_ray = make_ray(&sc->camera, get_pixel_point(&sc->camera, vp,
						u, v));
			pixel_color = raytracer(sc, initial_ray);
			put_pixel(img, u, v, pixel_color);
			v++;
		}
		u++;
	}
}

double	get_time_ms(void)
{
	struct timespec	ts;

	clock_gettime(CLOCK_MONOTONIC, &ts);
	return (ts.tv_sec * 1000.0 + ts.tv_nsec / 1e6);
}

void	start_render(t_scene *sc, t_viewport *vp, t_mlx *mlx)
{
	double	start;
	double	end;

	init_camera(&sc->camera);
	init_viewport(vp, &sc->camera);
	normalize_all_colors(sc);
	init_mlx(mlx);
	// print_scene(&sc);
	start = get_time_ms();
	run_algo(sc, &mlx->img, vp);
	end = get_time_ms();
	printf("Render time: %.2f", end - start);
	scene_free(sc);
	mlx_put_image_to_window(mlx->mlx_ptr, mlx->win_ptr, mlx->img.ptr, 0, 0);
	mlx_key_hook(mlx->win_ptr, handle_key, mlx);
	mlx_hook(mlx->win_ptr, 17, 0, handle_close, mlx);
	mlx_loop(mlx->mlx_ptr);
}

int	main(int argc, char **argv)
{
	int			fd;
	t_scene		sc;
	t_mlx		mlx;
	t_viewport	vp;

	if (argc < 2)
		return (1);
	ft_bzero(&sc, sizeof(t_scene));
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (printf("File not found.\n"), EXIT_FAILURE);
	if (!parse_rt_file(fd, &sc))
	{
		close(fd);
		printf(PARSER_FAILURE_MSG);
		exit(EXIT_FAILURE);
	}
	normalize_all_colors(&sc);
	close(fd);
	start_render(&sc, &vp, &mlx);
	return (0);
}
