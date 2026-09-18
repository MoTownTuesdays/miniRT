/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 12:34:57 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/18 14:17:08 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include <fcntl.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define ERROR_TEMPLATE "Error\n%s"
#define PARSER_FAILURE_MSG "parser failed\n"
#define MAX_BOUNCES 5

void	run_algo(t_scene *sc, t_img *img, t_viewport *vp)
{
	int		x;
	int		y;
	int		pixel_color;
	t_ray	initial_ray;

	y = 0;
	while (y < (int)WIN_HEIGHT)
	{
		x = 0;
		while (x < (int)WIN_WIDTH)
		{
			initial_ray = make_ray(&sc->camera, get_pixel_point(&sc->camera, vp,
						x, y));
			pixel_color = raytracer(sc, initial_ray);
			put_pixel(img, x, y, pixel_color);
			x++;
		}
		y++;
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
		return (printf(ERROR_TEMPLATE, "File not found.\n"), EXIT_FAILURE);
	if (!parse_rt_file(fd, &sc))
	{
		close(fd);
		printf(ERROR_TEMPLATE, PARSER_FAILURE_MSG);
		exit(EXIT_FAILURE);
	}
	//print_scene(&sc);
	normalize_all_colors(&sc);
	close(fd);
	start_render(&sc, &vp, &mlx);
	return (0);
}
