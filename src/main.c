/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 12:34:57 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/26 14:20:29 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minirt.h"
#include <fcntl.h>

int	main(int argc, char **argv)
{
	int		fd;
	t_scene	sc;

	if (argc < 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (parse_rt_file (fd, &sc) == false)
	{
		close (fd);
		printf(PARSER_FAILURE_MSG);
		exit(EXIT_FAILURE);
	}
	close(fd);
	//print_scene(sc);
	scene_free(&sc);
	return (0);
}
