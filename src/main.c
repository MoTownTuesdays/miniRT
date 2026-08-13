#include "../include/minirt.h"
#include <fcntl.h>

int	main(int argc, char **argv)
{
	int		fd;
	t_scene	*sc;

	if (argc < 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	sc = parse_rt_file(fd);
	close(fd);
	if (!sc)
	{
		printf("Failure\n");
		return (1);
	}
	print_scene(sc);
	scene_free(sc);
	return (0);
}
