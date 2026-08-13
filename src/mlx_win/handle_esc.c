#include "minirt.h"

void	handle_esc(int key_event, t_mlx_data *data)
{
	if (key_event == KEY_ESC)
	{
		mlx_destroy_window(data->mlx_ptr, data->mlx_win);
		// other things could sit here later on
	}
	// freeing things
}
