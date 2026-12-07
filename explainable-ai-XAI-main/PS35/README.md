# PS 35  ·  Traffic signal timing — Practical study guide

## 1. Original problem statement
A smart city has four interconnected traffic signals. Each signal controls traffic moving
in different directions. Traffic density varies throughout the day, resulting in different
vehicle waiting times.
Develop a PSO-based optimization system to determine the optimal green signal
duration for each traffic signal to minimize the average waiting time of vehicles.
Requirements:
• Represent each particle as a set of green signal durations.
• Initialize particle positions and velocities randomly.
• Define a fitness function based on average vehicle waiting time.
• Implement personal best (pBest) and global best (gBest).
• Update particle velocity and position using PSO equations.
• Apply minimum and maximum signal duration constraints.
• Plot the fitness improvement over iterations.
Expected output: Optimized traffic signal timings and minimum average waiting time.

## 2. Understanding the question

Four genes 0–40 decode to main-road green=10+gene; cross-road green=60−main green.

**What are we trying to achieve?** Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

**Model used by the supplied program:** Each of four signals has a fixed 60-second cycle with two opposing phases. Choose a main green of 10–50 seconds. Uniform arrivals give mean delay red²/(2 × cycle); weight both approaches by volume. This simplified model omits queues and offsets. Uniform arrivals, fixed 60-second cycle; no queue spillback or offsets.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Four genes 0–40 decode to main-road green=10+gene; cross-road green=60−main green.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Four main-road traffic volumes, then four cross-road volumes (vehicles per common observation period).

Main-road volumes 8,3,6,4 and cross-road volumes 3,7,4,6; each column refers to one signal.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `mainVolume` | 4 | 1 to 1000 |
| `crossVolume` | 4 | 1 to 1000 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
8 3 6 4
3 7 4 6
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
#define D 4
#define LEVELS 41
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

```c
double score(const int a[], int show) {

    int mainFlow[]={8, 3, 6, 4}, crossFlow[]={3, 7, 4, 6}, vehicles=0;
    if(custom){
        memcpy(mainFlow, mainVolume, sizeof mainFlow);
        memcpy(crossFlow, crossVolume, sizeof crossFlow);
    }
    double delay=0;
    for(int i=0;i < D;i++){
        int green=10 + a[i], red=60 - green;
        delay+=(mainFlow[i] * red * red + crossFlow[i] * green * green) / 120.0;
        vehicles+=mainFlow[i] + crossFlow[i];
        if(show){
            printf("Signal %d green %d s\n", i + 1, green);
        }
    }
    delay/=vehicles;
    if(show){
        printf("Average wait %.3f s\n", delay);
    }
    return delay;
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

    int mainFlow[]={8, 3, 6, 4}, crossFlow[]={3, 7, 4, 6}, vehicles=0;
    if(custom){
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
    if(!readValues(mainVolume, 4, 1, 1000)){
        return 0;
    }
    if(!readValues(crossVolume, 4, 1, 1000)){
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

The initial greens are 20,28,39,37 and the best are 44,18,36,24. Substitute each in the weighted waiting formula; the reported means are 8.459 and 6.646 seconds.

| Stage | Signal | Green | Red | Weighted wait |
|---|---:|---:|---:|---:|
| Initial | 1 | 20 | 40 | 116.666667 |
| Initial | 2 | 28 | 32 | 71.333333 |
| Initial | 3 | 39 | 21 | 72.750000 |
| Initial | 4 | 37 | 23 | 86.083333 |
| Best | 1 | 44 | 16 | 65.466667 |
| Best | 2 | 18 | 42 | 63.000000 |
| Best | 3 | 36 | 24 | 72.000000 |
| Best | 4 | 24 | 36 | 72.000000 |

Divide each stage total by 41: 8.459350 and 6.645528 seconds. Improvement = 21.44% (derived, not printed).

## 8. Exact sample output

```text
Initial
Signal 1 green 20 s
Signal 2 green 28 s
Signal 3 green 39 s
Signal 4 green 37 s
Average wait 8.459 s
  0 0.12182 ##########################################
  5 0.12989 #############################################
 10 0.13072 #############################################
 15 0.13080 #############################################
 20 0.13080 #############################################
Best found
Signal 1 green 44 s
Signal 2 green 18 s
Signal 3 green 36 s
Signal 4 green 24 s
Average wait 6.646 s
```

## 9. Understanding the output

The initial greens are 20,28,39,37 and the best are 44,18,36,24. Substitute each in the weighted waiting formula; the reported means are 8.459 and 6.646 seconds.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
9 9 9 9
1 1 1 1
```

Output:

```text
Initial
Signal 1 green 20 s
Signal 2 green 28 s
Signal 3 green 39 s
Signal 4 green 37 s
Average wait 7.588 s
  0 0.18905 ############################################################
  5 0.26087 ############################################################
 10 0.26087 ############################################################
 15 0.26087 ############################################################
 20 0.26087 ############################################################
Best found
Signal 1 green 50 s
Signal 2 green 50 s
Signal 3 green 50 s
Signal 4 green 50 s
Average wait 2.833 s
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

Four genes 0–40 decode to main-road green=10+gene; cross-road green=60−main green.

**Q: What is the objective and how are constraints handled?**

Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

The initial greens are 20,28,39,37 and the best are 44,18,36,24. Substitute each in the weighted waiting formula; the reported means are 8.459 and 6.646 seconds.

**Q: What is the main limitation?**

Uniform arrivals, fixed 60-second cycle; no queue spillback or offsets.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
