#ifndef SYSTEM_OF_PARTICLES_H 
#define SYSTEM_OF_PARTICLES_H

typedef struct{
  double x;
  double y;
  double z;
  double m;
}particle;


int calculate_center_of_mass(particle *array, int n_particles, particle *result);


#endif // !


