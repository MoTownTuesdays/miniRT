/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hooks.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 11:50:34 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/19 17:58:44 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"

void handle_esc(int key_event, t_mlx *data) {
      if (key_event == KEY_ESC) {
            mlx_destroy_image(data->mlx_ptr, &data->img);
            mlx_destroy_window(data->mlx_ptr, data->win_ptr);
            mlx_destroy_display(data->mlx_ptr);
            // other things could sit here later on
      }
      // freeing things
}

// to change diameter and\or width of an object we will assign "tab key" for
// object selection and +/- to change diameter and up/down to change height. we
// can also have a small section of window to display what are new diameter and
// height.
