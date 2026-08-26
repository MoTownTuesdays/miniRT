#include "minirt.h"

void	inti_mlx_win(t_minirt *rt)
{
	rt->mlx_ptr = mlx_init();
	rt->mlx_win = mlx_new_window(rt->mlx_ptr ,WIN_WIDTH, WIN_HEIGHT, "miniRT");
}


