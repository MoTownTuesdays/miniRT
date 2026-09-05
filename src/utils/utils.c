/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/21 14:24:48 by mhamedin          #+#    #+#             */
/*   Updated: 2026/08/26 15:01:50 by mhamedin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minirt.h"

int encode_rgb(uint8_t red, uint8_t green, uint8_t blue) {
      return (red >> 16 | green >> 8 | blue);
}

t_vec3 decode_rgb(int color) {
      t_vec3 out;
      out.x = (color >> 16) & 0xFF;
      out.y = (color >> 8) & 0xFF;
      out.z = color & 0xFF;

      return out;
}

double degree_to_radian(double degree) { return (degree * M_PI / 180); }
double square(double x) { return (x * x); }
