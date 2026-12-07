# PS 38  ·  Sensor coordinates — Practical study guide

## 1. Original problem statement
A wireless sensor network must monitor a geographical area using a limited number of
sensors. Each sensor has a fixed sensing radius, and the objective is to maximize the
geographical area covered by the sensors.
Develop a PSO-based sensor placement system.
Requirements:
• Represent each particle as the coordinates of sensor nodes.
• Initialize particle positions randomly.
• Define fitness using percentage of area covered.
• Implement pBest and gBest.
• Apply boundary constraints to sensor positions.
• Display the optimized sensor positions and coverage area.
Expected output: Optimal sensor locations and maximum coverage percentage.

## 2. Understanding the question

Eight integer coordinates represent four sensor positions on a 10×10 grid.

**What are we trying to achieve?** Loss=100−covered grid points; a point is covered if within the radius of any sensor.

**Model used by the supplied program:** Place four sensors in a 10 × 10 grid with integer coordinates and radius 3. A grid point counts once if any sensor covers it. Coverage is sampled at 100 grid points, not continuous area.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Eight integer coordinates represent four sensor positions on a 10×10 grid.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Sensing radius in grid units for all four sensors.

One sensing radius for all four sensors.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `radius` | 1 | 1 to 20 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
3
```

## 5. Step-by-step solution

1. Read iteration count and scenario.
2. Initialize 16 particles, velocities and best losses.
3. Decode positions into integer genes and evaluate score().
4. Update personal best and global best whenever loss decreases.
5. Update v = 0.65*v + 1.5*r1*(pBest−x) + 1.5*r2*(gBest−x).
6. Update x=x+v and clamp to the gene range; round for evaluation.
7. Repeat and decode the global best for final printing.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define D 8
#define LEVELS 10
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=100−covered grid points; a point is covered if within the radius of any sensor.

```c
double score(const int a[], int show) {

    int covered=0;
    for(int x=0;x < 10;x++){
        for(int y=0;y < 10;y++){
            for(int j=0;j < D;j+=2){
                if(hypot(x - a[j], y - a[j + 1])<=(custom ? radius[0] : 3)){
                    covered++;
                    break;
                }
            }
        }
    }
    if(show){
        printf("Sensors");
        for(int j=0;j < D;j+=2){
            printf(" (%d,%d)", a[j], a[j + 1]);
        }
        printf(" | covered %d/100 = %d%%\n", covered, covered);
    }
    return 100 - covered;
}
```

Read the loop as a decoder: each gene determines a choice, the scenario data determine its contribution, and the return value is the quantity minimized. Printed metrics may differ from the internal loss when penalties or transformations are used.

### Input and validation

```c
    if(!readScenario(&rounds)){
        puts("Invalid input. Use: rounds [custom], followed by the documented scenario data.");
        return 1;
    }
```

Reads the scenario before optimization; invalid data exits instead of entering the solver.

### Candidate evaluation

```c
double score(const int a[], int show) {

    int covered=0;
    for(int x=0;x < 10;x++){
```

The score function converts a candidate into the scenario-specific loss described above. The show flag enables console reporting.

### Best-so-far tracking

```c
            if(loss < record){
                record=loss;
                memcpy(global, x[a], sizeof global);
            }
```

A strict improvement replaces the recorded solution; equal scores keep the earlier candidate.

### Velocity update

```c
                v[a][j]=.65 * v[a][j] + 1.5 * unit() * (personal[a][j] - x[a][j]) +
                          1.5 * unit() * (global[j] - x[a][j]);
                x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));
            }
```

Combines inertia, attraction to personal best and attraction to global best.

### Input bounds

```c
    if(!readValues(radius, 1, 1, 20)){
        return 0;
    }
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `gene[j]=(int)floor(x[a][j] + .5);` — Round the continuous particle coordinate to the nearest integer for the discrete scenario decoder.
- `if(loss < best[a]){` — Update the personal best only when this particle improves its previous record.
- `memcpy(global, x[a], sizeof global);` — Save the position of the best particle found by the entire swarm.
- `x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));` — Clamp the new particle coordinate to its legal range so rounding cannot create an invalid gene.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

For each point (x,y), test distance to the four printed sensor coordinates. Break at the first covering sensor so overlaps are not double-counted.

## 8. Exact sample output

```text
Initial
Sensors (2,4) (6,6) (1,5) (2,8) | covered 64/100 = 64%
Best found
Sensors (7,7) (2,2) (7,2) (2,7) | covered 100/100 = 100%
```

## 9. Understanding the output

For each point (x,y), test distance to the four printed sensor coordinates. Break at the first covering sensor so overlaps are not double-counted.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
20
```

Output:

```text
Initial
Sensors (2,4) (6,6) (1,5) (2,8) | covered 100/100 = 100%
Best found
Sensors (2,4) (6,6) (1,5) (2,8) | covered 100/100 = 100%
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O((G+1)*P*(D+F)) time; O(P*D) swarm storage plus scenario/evaluation arrays.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Eight integer coordinates represent four sensor positions on a 10×10 grid.

**Q: What is the objective and how are constraints handled?**

Loss=100−covered grid points; a point is covered if within the radius of any sensor.

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

For each point (x,y), test distance to the four printed sensor coordinates. Break at the first covering sensor so overlaps are not double-counted.

**Q: What is the main limitation?**

Coverage is sampled at 100 grid points, not continuous area.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Loss=100−covered grid points; a point is covered if within the radius of any sensor.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
