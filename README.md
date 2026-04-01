# Particle Center of Mass Analyzer 

This C project is a high-performance kinematic analyzer. The program processes CSV files containing data on particle clouds (mass and 3D spatial coordinates) to calculate their exact center of mass in the reference frame.

The I/O reading algorithm is optimized for datasets of unknown sizes: it uses dynamic memory allocation (`malloc`/`realloc`) in a single $O(N)$ pass, minimizing CPU overhead and preventing RAM waste or buffer overflows.

##  Project Structure

* `main.c`: The core of the application; handles Data Acquisition (DAQ), dynamic memory allocation, and user I/O.
* `functions.c`: Contains the mathematical engine and physics calculation functions.
* `system_of_particles.h`: The header file that defines the particle data structure and function signatures.
##  Prerequisites and Compilation

To compile the project, you need a Unix-like environment with the `gcc` (GNU Compiler Collection) installed.

Clone this repository, open your terminal in the project folder, and compile the source files with the following command:

```bash
gcc main.c functions.c -o system_of_particles -lm
```
Note: The -lm flag is essential to properly link the standard C math library.

### Usage
After successfully compiling the executable, you can run the analyzer by passing the path to your CSV file as the first argument.

``` bash
./system_of_particles name_of_the_file.csv [unit_of_mass] [unit_of_distance]
```

Example 
Without units
```bash
./system_of_particles name_of_the_file.csv 
```

With units
```bash
./system_of_particles name_of_the_file.csv MeV/c^2 fm
```


Dataset Format (CSV)
The program expects a file where each row represents a single particle, strictly formatted with four floating-point values separated by commas:
Mass, X_Coordinate, Y_Coordinate, Z_Coordinate

Example:

6.575,-47.499,-22.497,-27.679
7.496,17.67,39.218,-41.306
4.508,-47.02,-28.136,0.536

# Error Handling
The program integrates error handling and will return specific exit codes if something goes wrong during execution:

Exit Code 1: Input file not specified.

Exit Code 2: Cannot open or read the CSV file (e.g., file not found or empty).

Exit Code 3: Critical RAM allocation error.

Exit Code 4: Physics error (Total mass of the system is zero, division by zero prevented).
