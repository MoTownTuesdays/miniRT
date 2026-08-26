/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_parser.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pbindl <pbindl@student.42berlin.de>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/08/07 19:14:31 by pbindl            #+#    #+#             */
/*   Updated: 2026/08/07 19:17:15 by pbindl           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "parser.h"

static void	print_vec3(const t_vec3 *v)
{
	printf("(%.3f, %.3f, %.3f)", v->x, v->y, v->z);
}

static void	print_rgb(int rgb)
{
	printf("#%06X", rgb & 0xFFFFFF);
}

void	print_scene(const t_scene *scene)
{
	size_t	i;

	if (!scene)
	{
		printf("Scene: NULL\n");
		return ;
	}
	printf("========== SCENE ==========\n\n");
	printf("Ambient light\n");
	printf("  Brightness: %.3f\n", scene->ambient_light.brightness);
	printf("  Color: ");
	print_rgb(scene->ambient_light.rgb);
	printf("\n\n");
	printf("Camera\n");
	printf("  FOV: %d\n", scene->camera.fov);
	printf("  Viewpoint: ");
	print_vec3(&scene->camera.viewpoint);
	printf("\n");
	printf("  Orientation: ");
	print_vec3(&scene->camera.orientation_vector);
	printf("\n\n");
	printf("Light\n");
	printf("  Brightness: %.3f\n", scene->light.brightness);
	printf("  Color: ");
	print_rgb(scene->light.rgb);
	printf("\n  Position: ");
	print_vec3(&scene->light.center);
	printf("\n\n");
	printf("Spheres\n");
	if (!scene->spheres)
		printf("  (none)\n");
	else
	{
		for (i = 0; scene->spheres[i] != NULL; i++)
		{
			printf("  [%zu]\n", i);
			printf("    Center: ");
			print_vec3(&scene->spheres[i]->center);
			printf("\n");
			printf("    Radius: %.3f\n", scene->spheres[i]->radius);
			printf("    Color: ");
			print_rgb(scene->spheres[i]->rgb);
			printf("\n");
		}
	}
	printf("\nCylinders\n");
	if (!scene->cylinders)
		printf("  (none)\n");
	else
	{
		for (i = 0; scene->cylinders[i] != NULL; i++)
		{
			printf("  [%zu]\n", i);
			printf("    Center: ");
			print_vec3(&scene->cylinders[i]->center);
			printf("\n");
			printf("    Axis: ");
			print_vec3(&scene->cylinders[i]->axis);
			printf("\n");
			printf("    Radius: %.3f\n", scene->cylinders[i]->radius);
			printf("    Height: %.3f\n", scene->cylinders[i]->height);
			printf("    Color: ");
			print_rgb(scene->cylinders[i]->rgb);
			printf("\n");
		}
	}
	printf("\nPlanes\n");
	if (!scene->planes)
		printf("  (none)\n");
	else
	{
		for (i = 0; scene->planes[i] != NULL; i++)
		{
			printf("  [%zu]\n", i);
			printf("    Point: ");
			print_vec3(&scene->planes[i]->point);
			printf("\n");
			printf("    Normal vector: ");
			print_vec3(&scene->planes[i]->normal_vec);
			printf("\n");
			printf("    Color: ");
			print_rgb(scene->planes[i]->rgb);
			printf("\n");
		}
	}
	printf("\n===========================\n");
}
