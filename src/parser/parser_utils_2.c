/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils_2.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mhamedin <mhamedin@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/19 12:30:47 by mhamedin          #+#    #+#             */
/*   Updated: 2026/09/07 15:35:44 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

void	drain_gnl(int fd)
{
	char	*line;

	line = get_next_line(fd);
	while (line)
	{
		free(line);
		line = get_next_line(fd);
	}
}

bool	ft_isspace(char c)
{
	return (c == 32 || (c >= 8 && c <= 11));
}
