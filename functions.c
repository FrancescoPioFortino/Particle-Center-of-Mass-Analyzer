#include "system_of_particles.h"
#include <math.h>

int calculate_center_of_mass(particle *array, int n_particle, particle *result){
  particle center_of_mass;
  center_of_mass.x = 0;
  center_of_mass.y = 0;
  center_of_mass.z = 0;
  center_of_mass.m = 0;

  for (int i = 0; i < n_particle; i++){
    center_of_mass.x += (array[i].m*array[i].x);
    center_of_mass.y += (array[i].m*array[i].y);
    center_of_mass.z += (array[i].m*array[i].z);
    center_of_mass.m += array[i].m;
  }
  if (fabs(center_of_mass.m) <1e-9) return -1; 
  center_of_mass.x /= center_of_mass.m;
  center_of_mass.y /= center_of_mass.m;
  center_of_mass.z /= center_of_mass.m;
  *result = center_of_mass;
  return 0;
}
