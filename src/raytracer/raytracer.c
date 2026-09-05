#include "raytracer.h"

t_ray ray_from_camera(t_camera *cam, t_viewport *vp, int u, int v) {
      t_ray out;
      out.origin = cam->viewpoint;
      out.direction = vec_normalize(get_pixel_point(cam, vp, u, v));

      return out;
}

double distance(t_vec3 *a, t_vec3 *b) {
      return sqrt(pow(a->x - b->x, 2) + pow(a->y - b->y, 2) +
                  pow(a->z - b->z, 2));
}

bool find_closest_intersection(t_ray ray, t_scene *sc, t_spatial *target,
                               t_point3 *intersection) {
      int i;
      target->ptr = NULL;
      double cur_dist = -1;
      double d;

      i = 0;
      while (sc->planes[i]) {
            if (pl_get_intersection(sc->planes[i], &ray, intersection)) {
                  d = distance(&ray.origin, intersection);
                  if (cur_dist < 0 || d < cur_dist) {
                        cur_dist = d;
                        target->type = PlaneType;
                        target->ptr = sc->planes[i];
                  }
            }
            i++;
      }
      i = 0;
      while (sc->cylinders[i]) {
            if (cy_get_intersection(sc->cylinders[i], &ray, intersection)) {
                  d = distance(&ray.origin, intersection);
                  if (cur_dist < 0 || d < cur_dist) {
                        cur_dist = d;
                        target->type = CylinderType;
                        target->ptr = sc->cylinders[i];
                  }
            }
            i++;
      }
      i = 0;
      while (sc->spheres[i]) {
            if (sp_get_intersection(sc->spheres[i], &ray, intersection)) {
                  d = distance(&ray.origin, intersection);
                  if (cur_dist < 0 || d < cur_dist) {
                        cur_dist = d;
                        target->type = SphereType;
                        target->ptr = sc->spheres[i];
                  }
            }
            i++;
      }
      return target->ptr != NULL;
}

int multiply_colors(int a, int b, double intensity) {
      t_vec3 a_decoded;
      t_vec3 b_decoded;

      a_decoded = decode_rgb(a);
      b_decoded = decode_rgb(b);

      return encode_rgb(a_decoded.x * b_decoded.x * intensity,
                        a_decoded.y * b_decoded.y * intensity,
                        a_decoded.z * b_decoded.z * intensity);
}

int add_ambient(int rgb, t_ambient_light *ambient_light) {
      t_vec3 rgb_decoded = decode_rgb(rgb);
      t_vec3 ambient_decoded = decode_rgb(ambient_light->rgb);
      rgb_decoded.x = fmin(
          rgb_decoded.x + ambient_decoded.x * ambient_light->brightness, 255);
      rgb_decoded.y = fmin(
          rgb_decoded.y + ambient_decoded.y * ambient_light->brightness, 255);
      rgb_decoded.z = fmin(
          rgb_decoded.z + ambient_decoded.z * ambient_light->brightness, 255);
      return encode_rgb(rgb_decoded.x, rgb_decoded.y, rgb_decoded.z);
}

bool is_lighted(t_scene *sc, t_point3 point) {
      t_ray ray;
      t_spatial spatial;
      t_point3 intersection;
      ray.origin = point;
      ray.direction = vec_normalize(sc->light.center);
      return !find_closest_intersection(ray, sc, &spatial, &intersection);
}

t_vec3 get_surface_normal(t_spatial *spatial, t_point3 point) {
      if (spatial->type == SphereType)
            return vec_normalize(
                vec_sub(point, ((t_sphere *)spatial->ptr)->center));
      if (spatial->type == CylinderType) {
            t_cylinder *cy = (t_cylinder *)spatial->ptr;
            double t = vec_dot(vec_sub(point, cy->center), cy->normal);
            if (fabs(t - cy->height / 2) <= FLOATING_POINT_TOLERANCE)
                  return cy->normal;
            if (fabs(t + cy->height / 2) <= FLOATING_POINT_TOLERANCE)
                  return vec_scalar(cy->normal, -1);

            t_vec3 axis_point = vec_add(cy->center, vec_scalar(cy->normal, t));
            return vec_normalize(vec_sub(point, axis_point));
      }
      return ((t_plane *)spatial->ptr)->normal;
}

t_vec3 get_direct_light(t_scene *sc, t_vec3 surface_normal, t_point3 point) {
      t_vec3 light_color = decode_rgb(sc->light.rgb);
      t_vec3 light_dir = vec_normalize(vec_sub(sc->light.center, point));
      double d = distance(&sc->light.center, &point);
      double diffuse = fmax(0.0, vec_dot(surface_normal, light_dir));
      double attenuation = 1.0 / (d * d);
      return vec_scalar(
          vec_scalar(vec_scalar(light_color, attenuation), diffuse),
          DEFAULT_ALBEDO);
}

int trace_ray(t_scene *sc, t_ray ray, int rgb, int bounces_left) {
      t_spatial spatial;
      t_point3 intersection;
      t_vec3 out;
      t_vec3 surface_normal;

      out = decode_rgb(rgb);
      if (bounces_left <= 0 ||
          !find_closest_intersection(ray, sc, &spatial, &intersection))
            return BLACK;

      surface_normal = get_surface_normal(&spatial, intersection);
      if (is_lighted(sc, intersection))
            out = get_direct_light(sc, surface_normal, intersection);

      return add_ambient(encode_rgb(out.x, out.y, out.z), &sc->ambient_light);
}
