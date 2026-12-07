# PS 41  ·  Water pumping allocation — Practical study guide

## 1. Original problem statement
A municipality supplies water to five residential areas through a network of pipelines
and pumps. Each area has a different water demand, and pumping water incurs energy
costs.
Develop a PSO-based optimization system to minimize pumping energy while satisfying
the water demand of all residential areas.
Requirements:
• Represent particles as water flow allocations.
• Define fitness using total pumping energy.
• Consider pipeline capacity constraints.
• Ensure minimum water demand is satisfied.
• Display the optimized water distribution.
Expected output: Energy-efficient water distribution plan.

## 2. Understanding the question

Five genes 0–10 represent requested fraction of each area demand from pump A.

**What are we trying to achieve?** Round demand*gene/10, clamp A to demand−6 through 7, B=demand−A. Energy=sum((1+.1*j)*A²+1.4*B²).

**Model used by the supplied program:** Two pipes serve each of five areas. Each flow gene sets the fraction requested from pump A. Clamp that flow so both pipes stay within capacity, then send the remaining demand through B. Quadratic energy models increasing pumping losses. Two independent supply choices per area; no shared hydraulic network.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Five genes 0–10 represent requested fraction of each area demand from pump A.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Five integer water demands, one per area (0–13). Pipe A can handle seven units and B six per area.

Five area demands; each must fit the combined pump capacity of 13.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `areaDemand` | 5 | 0 to 13 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
8 9 7 10 6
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
#define D 5
#define LEVELS 11
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Round demand*gene/10, clamp A to demand−6 through 7, B=demand−A. Energy=sum((1+.1*j)*A²+1.4*B²).

```c
double score(const int a[], int show) {

    int demand[]={8, 9, 7, 10, 6};
    double energy=0;
    if(custom){
        memcpy(demand, areaDemand, sizeof demand);
    }
    for(int j=0;j < D;j++){
        int q=(int)round(demand[j] * a[j] / 10.0);
        q=(int)fmax(demand[j] - 6, fmin(7, q));
        int other=demand[j] - q;
        energy+=(1 + .1 * j) * q * q + 1.4 * other * other;
        if(show){
            printf("Area %d A %d B %d demand %d\n", j, q, other, demand[j]);
        }
    }
    if(show){
        printf("Energy %.2f\n", energy);
    }
    return energy;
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

    int demand[]={8, 9, 7, 10, 6};
    double energy=0;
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
    if(!readValues(areaDemand, 5, 0, 13)){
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

For every printed area, A+B must equal its demand. If area 0 receives A=4,B=4, energy contribution is 16+22.4=38.4.

## 8. Exact sample output

```text
Initial
Area 0 A 2 B 6 demand 8
Area 1 A 5 B 4 demand 9
Area 2 A 5 B 2 demand 7
Area 3 A 7 B 3 demand 10
Area 4 A 1 B 5 demand 6
Energy 252.60
Best found
Area 0 A 5 B 3 demand 8
Area 1 A 5 B 4 demand 9
Area 2 A 4 B 3 demand 7
Area 3 A 5 B 5 demand 10
Area 4 A 3 B 3 demand 6
Energy 212.00
```

## 9. Understanding the output

For every printed area, A+B must equal its demand. If area 0 receives A=4,B=4, energy contribution is 16+22.4=38.4.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
2 2 2 2 2
```

Output:

```text
Initial
Area 0 A 0 B 2 demand 2
Area 1 A 1 B 1 demand 2
Area 2 A 1 B 1 demand 2
Area 3 A 1 B 1 demand 2
Area 4 A 0 B 2 demand 2
Energy 19.00
Best found
Area 0 A 1 B 1 demand 2
Area 1 A 1 B 1 demand 2
Area 2 A 1 B 1 demand 2
Area 3 A 1 B 1 demand 2
Area 4 A 1 B 1 demand 2
Energy 13.00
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

Five genes 0–10 represent requested fraction of each area demand from pump A.

**Q: What is the objective and how are constraints handled?**

Round demand*gene/10, clamp A to demand−6 through 7, B=demand−A. Energy=sum((1+.1*j)*A²+1.4*B²).

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

For every printed area, A+B must equal its demand. If area 0 receives A=4,B=4, energy contribution is 16+22.4=38.4.

**Q: What is the main limitation?**

Two independent supply choices per area; no shared hydraulic network.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Round demand*gene/10, clamp A to demand−6 through 7, B=demand−A. Energy=sum((1+.1*j)*A²+1.4*B²).

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
