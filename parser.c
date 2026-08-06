#include "get_next_line/get_next_line_bonus.h"
#include "libft/libft.h"
#include "minirt.h"
#include <errno.h>
#include <fcntl.h>
#include <float.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define AMBIENT_LIGHTING "A"
#define CAMERA "C"
#define LIGHT "L"
#define SPHERE "sp"
#define PLANE "pl"
#define CYLINDER "cy"

bool ft_isspace(char c) { return (c == 32 || (c >= 8 && c <= 11)); }

bool skip_spaces(char **s) {
      if (!s || !*s)
            return false;

      while (ft_isspace(**s))
            (*s)++;
      return **s != 0;
}

int atoi_range(char **s, int lower, int upper);

float atof_range(char **s, float lower, float upper) {
      int int_part = atoi_range(s, 0, 0);
      if (**s != '.' || errno == EINVAL)
            return (float)int_part;

      int fraction_part = ft_atoi(++(*s));
      while (ft_isdigit(**s))
            (*s)++;
      float out = int_part + 0.1 * fraction_part;

      if ((out < lower || out > upper) && lower != upper)
            errno = EINVAL;

      return out;
}

int atoi_range(char **s, int lower, int upper) {
      bool digit_present = false;
      int out = ft_atoi(*s);
      while (ft_isspace(**s))
            (*s)++;
      *s += **s == '-';
      while (ft_isdigit(**s)) {
            digit_present = true;
            (*s)++;
      }
      if (!digit_present || ((out < lower || out > upper) && lower != upper))
            errno = EINVAL;
      return out;
}

bool parse_coords(char **s, t_vec3 *target, float lower, float upper) {
      target->x = atof_range(s, 0, 0);
      if (**s != ',')
            return false;
      (*s)++;
      if (!ft_isdigit(**s) && **s != '-')
            return false;
      target->y = atof_range(s, 0, 0);
      if (**s != ',')
            return false;
      (*s)++;
      if (!ft_isdigit(**s) && **s != '-')
            return false;
      target->z = atof_range(s, 0, 0);

      if (target->x < lower || target->x > upper || target->y < lower ||
          target->y > upper || target->z < lower || target->z > upper)
            return lower == upper;

      return true;
}

int parse_color(char *s) {
      int r;
      int g;
      int b;
      r = ft_atoi(s);
      if (r < 0 || r > 255)
            return -1;
      while (s && *s != ',')
            s++;
      if (!s)
            return -1;
      g = ft_atoi(++s);
      if (g < 0 || g > 255)
            return -1;
      while (s && *s != ',')
            s++;
      if (!s)
            return -1;
      b = ft_atoi(++s);
      if (b < 0 || b > 255)
            return -1;
      // printf("colors: %d, %d, %d\n", r, g, g);
      return (r << 16) | (g << 8) | b;
}

bool parse_ambient_lighting(char *s, t_ambient_light *ambient_light) {
      float ratio;
      if (*s != '-' && !ft_isdigit(*s) && !ft_isspace(*s))
            return false;
      errno = 0;
      ratio = atof_range(&s, 0.0, 1.0);
      s++;
      if (errno == EINVAL || !skip_spaces(&s))
            return false;
      int color = parse_color(s);
      if (color < 0)
            return false;
      ambient_light->brightness = ratio;
      ambient_light->rgb = color;
      return true;
}

bool parse_camera(char *s, t_camera *camera) {
      if (*s != '-' && !ft_isdigit(*s) && !ft_isspace(*s))
            return false;

      if (!parse_coords(&s, &camera->viewpoint, 0, 0))
            return false;

      if (!parse_coords(&s, &camera->orientation_vector, 0.0, 1.0))
            return false;

      errno = 0;
      camera->fov = atoi_range(&s, 0, 180);
      return errno != EINVAL;
}

bool parse_light(char *s, t_light *light) {
      if (*s != '-' && !ft_isdigit(*s) && !ft_isspace(*s))
            return false;

      if (!parse_coords(&s, &light->center, 0, 0))
            return false;

      errno = 0;
      light->brightness = atof_range(&s, 0.0, 1.0);
      light->rgb = parse_color(s);

      return light->rgb >= 0 && errno == 0;
}

bool parse_plane(char *s, t_plane ***planes) {
      int size;
      size = 0;
      while (*planes && (*planes)[size])
            size++;
      t_plane **nplanes = ft_calloc(size + 2, sizeof(t_plane *));
      if (!nplanes)
            return false;
      ft_memcpy(nplanes, *planes, size * sizeof(t_plane *));
      free(*planes);
      *planes = nplanes;
      nplanes[size] = malloc(sizeof(t_plane));
      t_plane *pl = nplanes[size];
      if (!pl)
            return false;
      if (!parse_coords(&s, &pl->point, 0, 0))
            return false;
      if (!parse_coords(&s, &pl->normal_vec, -1.0, 1.0))
            return false;
      pl->rgb = parse_color(s);
      return pl->rgb >= 0;
}

bool parse_cylinder(char *s, t_cylinder ***cylinders) {
      int size;
      size = 0;
      while (*cylinders && (*cylinders)[size])
            size++;
      t_cylinder **ncylinders = ft_calloc(size + 2, sizeof(t_cylinder *));
      if (!ncylinders)
            return false;
      ft_memcpy(ncylinders, *cylinders, size * sizeof(t_cylinder *));
      free(*cylinders);
      *cylinders = ncylinders;
      ncylinders[size] = malloc(sizeof(t_cylinder));
      t_cylinder *cy = ncylinders[size];
      if (!cy)
            return false;
      if (!parse_coords(&s, &cy->center, 0, 0))
            return false;
      if (!parse_coords(&s, &cy->axis, -1.0, 1.0))
            return false;
      errno = 0;
      cy->radius = atof_range(&s, 0, FLT_MAX) / 2;
      cy->height = atof_range(&s, 0, FLT_MAX);
      cy->rgb = parse_color(s);
      return cy->rgb >= 0 && errno == 0;
}

bool parse_sphere(char *s, t_sphere ***spheres) {
      int size;
      size = 0;
      while (*spheres && (*spheres)[size])
            size++;
      t_sphere **nspheres = ft_calloc(size + 2, sizeof(t_sphere *));
      if (!nspheres)
            return false;
      ft_memcpy(nspheres, *spheres, size * sizeof(t_sphere *));
      free(*spheres);
      *spheres = nspheres;
      nspheres[size] = malloc(sizeof(t_sphere));
      t_sphere *sp = nspheres[size];
      if (!sp)
            return false;
      if (!parse_coords(&s, &sp->center, 0, 0))
            return false;
      errno = 0;
      sp->radius = atof_range(&s, 0, FLT_MAX) / 2;
      sp->rgb = parse_color(s);
      return sp->rgb >= 0 && errno == 0;
}

bool check_duplicate(char *identifier) {
      static bool camera = false;
      static bool ambient_light = false;
      static bool light = false;

      bool duplicate;
      duplicate = (camera && *identifier == *CAMERA) ||
                  (ambient_light && *identifier == *AMBIENT_LIGHTING) ||
                  (light && *identifier == *LIGHT);

      camera = camera || *identifier == *CAMERA;
      ambient_light = ambient_light || *identifier == *AMBIENT_LIGHTING;
      light = light || *identifier == *LIGHT;

      return duplicate;
}

bool parse_by_identifier(char *s, t_scene *scene) {
      if (check_duplicate(s))
            return false;
      if (*s == *AMBIENT_LIGHTING) {
            s++;
            if (!skip_spaces(&s))
                  return false;
            if (!parse_ambient_lighting(s, &scene->ambient_light))
                  return false;
      } else if (*s == *CAMERA) {
            s++;
            if (!skip_spaces(&s))
                  return false;
            if (!parse_camera(s, &scene->camera))
                  return false;
      } else if (*s == *LIGHT) {
            s++;
            if (!skip_spaces(&s))
                  return false;
            if (!parse_light(s, &scene->light))
                  return false;
      } else if (s[0] == PLANE[0] && s[1] == PLANE[1]) {
            s += 2;
            if (!skip_spaces(&s))
                  return false;
            if (!parse_plane(s, &scene->planes))
                  return false;
      } else if (s[0] == CYLINDER[0] && s[1] == CYLINDER[1]) {
            s += 2;
            if (!skip_spaces(&s))
                  return false;
            if (!parse_cylinder(s, &scene->cylinders))
                  return false;
      } else if (s[0] == SPHERE[0] && s[1] == SPHERE[1]) {
            s += 2;
            if (!skip_spaces(&s))
                  return false;
            if (!parse_sphere(s, &scene->spheres))
                  return false;
      } else
            return !skip_spaces(&s);
      return true;
}

void scene_free(t_scene *scene) {
      int i;
      i = 0;
      while (scene->cylinders && scene->cylinders[i])
            free(scene->cylinders[i++]);
      free(scene->cylinders);
      i = 0;
      while (scene->spheres && scene->spheres[i])
            free(scene->spheres[i++]);
      free(scene->spheres);
      i = 0;
      while (scene->planes && scene->planes[i])
            free(scene->planes[i++]);
      free(scene->planes);
      free(scene);
}

// TODO error printing
t_scene *parse_rt_file(int fd) {
      t_scene *out;
      out = ft_calloc(1, sizeof(t_scene));
      if (!out)
            return NULL;

      char *line = get_next_line(fd);
      while (line) {
            if (!parse_by_identifier(line, out))
                  return (free(line), scene_free(out), NULL);
            free(line);
            line = get_next_line(fd);
      }
      return out;
}

// BEGIN of genereated garbage
static void print_vec3(const t_vec3 *v) {
      printf("(%.3f, %.3f, %.3f)", v->x, v->y, v->z);
}

static void print_rgb(int rgb) { printf("#%06X", rgb & 0xFFFFFF); }

void print_scene(const t_scene *scene) {
      size_t i;

      if (!scene) {
            printf("Scene: NULL\n");
            return;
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
      else {
            for (i = 0; scene->spheres[i] != NULL; i++) {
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
      else {
            for (i = 0; scene->cylinders[i] != NULL; i++) {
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
      else {
            for (i = 0; scene->planes[i] != NULL; i++) {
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
// END of generated garbage

int main(int argc, char **argv) {
      if (argc < 2)
            return 1;

      int fd = open(argv[1], O_RDONLY);
      t_scene *sc = parse_rt_file(fd);
      close(fd);
      if (!sc) {
            printf("Failure\n");
            return 1;
      }
      print_scene(sc);
      scene_free(sc);
      return 0;
}
