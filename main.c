#include <stdio.h>
#include <stdlib.h>
#include "system_of_particles.h"



int main(int argc, char *argv[]){
  
  /* Check that the user provided a filename as argument */  
  if (argc < 2) 
  { 
    fprintf(stderr, "Usage: %s file.csv\n", argv[0]); return 1; 
  }
  FILE *file_particle = fopen(argv[1], "r");
  const char *mass = (argc > 2) ? argv [2]: "";
  const char *distance = (argc > 3) ? argv[3]: "";
  if (file_particle == NULL) return 2;

  /* Dynamic array: starts with capacity 100, doubles when full */

  int number_of_particle = 0;
  int capacity = 100;
  particle particle_tmp;
  particle *array_particles= (particle*) malloc(capacity*sizeof(particle));
  if (array_particles == NULL)
  { fclose(file_particle);
    return 3;
  }

  /* Read particles one by one, reallocating if needed */
  while (fscanf(file_particle, "%lf, %lf, %lf, %lf", &particle_tmp.m, &particle_tmp.x, &particle_tmp.y, &particle_tmp.z) == 4) {
    
    if (capacity == number_of_particle) 
    {
      capacity *= 2;
      particle *tmp= (particle *) realloc(array_particles, capacity*sizeof(particle));
      if (tmp == NULL) 
      {
        free (array_particles);
        fclose(file_particle);
        return 3;
      }
    
    
      array_particles = tmp;
    }

    array_particles[number_of_particle] = particle_tmp;
    number_of_particle++;
  }

  /* Check that the file contained at least one valid particle */
  if (number_of_particle == 0) 
  {
    fprintf(stderr, "No particles found.\n");
    free(array_particles);
    fclose(file_particle);
    return 2;
  } 

  /* Compute the center of mass */
  particle center_of_mass;
  if (calculate_center_of_mass(array_particles, number_of_particle, &center_of_mass) != 0)
  {
    fprintf(stderr, "Total mass is zero.\n");
    free(array_particles);
    fclose(file_particle);
    return 4;
  } 
   
  /* Print results */
  printf("\n---------- RESULTS ----------\n");
  printf("particles: %d\n", number_of_particle);
  printf("Total mass: %.3lf %s\n", center_of_mass.m, mass);
  printf("Xcm: %.3lf %s\n", center_of_mass.x, distance);
  printf("Ycm: %.3lf %s\n", center_of_mass.y, distance);
  printf("Zcm: %.3lf %s\n", center_of_mass.z, distance);
  
  // Close the file and free the memory 

  fclose (file_particle);
  free(array_particles);
  return 0;
}
