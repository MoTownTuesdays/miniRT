#ifndef RAYTRACER_H
#define RAYTRACER_H

#include "../../include/minirt.h"
#include <sys/time.h>

#define WHITE 0xFFFFFF
#define BLACK 0
#define DEFAULT_ALBEDO 0.85
#define FLOATING_POINT_TOLERANCE 0.01

typedef enum e_spatial_type {
      SphereType,
      CylinderType,
      PlaneType,
} t_spatial_type;

typedef struct s_spatial {
      t_spatial_type type;
      void *ptr;
} t_spatial;

#endif
