/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:34 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/07 15:55:28 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"

void	handle_esc(int key_event, t_mlx *data)
{
	if (key_event == KEY_ESC)
	{
		mlx_destroy_image(data->mlx_ptr, &data->img);
		mlx_destroy_window(data->mlx_ptr, data->win_ptr);
		mlx_destroy_display(data->mlx_ptr);
	}
}

// to change diameter and\or width of an object we will assign "tab key" for
// object selection and +/- to change diameter and up/down to change height. we
// can also have a small section of window to display what are new diameter and
// height.
