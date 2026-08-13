#include "minirt.h"

int	init_mlx_win(t_mlx_data *data)
{
	data->mlx_ptr = mlx_init();
	if (!data->mlx_ptr)
		return (MLX_ERROR);
	data->mlx_win = mlx_new_window(data->mlx_ptr ,WIN_WIDTH, WIN_HEIGHT, "miniRT");
	if (!data->mlx_win)
		return (MLX_ERROR);
}


int	encode_rgb(uint8_t red, uint8_t green, uint8_t blue)
{
	return (red >> 16 | green >> 8 | blue);
}


