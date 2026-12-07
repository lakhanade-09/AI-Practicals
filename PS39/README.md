# PS 39  ·  Generator dispatch — Practical study guide

## 1. Original problem statement
A power generation company operates five generators with different generation
capacities and operating costs.
The company must generate a specified amount of electricity while minimizing the total
generation cost.
Develop a PSO-based economic load dispatch optimization system.
Requirements:
• Represent each particle as the power output of five generators.
• Define fitness using the total generation cost.
• Consider minimum and maximum generator capacities.
• Ensure total generation meets the required electricity demand.
• Implement PSO velocity and position updates.
• Display the optimal power distribution and generation cost.
Expected output: Minimum-cost power generation schedule.

## 2. Understanding the question

Five genes request generator outputs; clamp to individual limits then repair total demand.

**What are we trying to achieve?** Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

**Model used by the supplied program:** The five output genes request integer MW. Clamp to unit ranges, then repair the sum to the required 90 MW. Minimize quadratic operating cost. Simplified quadratic cost, no transmission losses or ramp limits.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Five genes request generator outputs; clamp to individual limits then repair total demand.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Requested total generation in integer MW (30–149). The five generators retain their stated demo limits and cost curves.

90 is the total required MW, not a per-generator target.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `demandMW` | 1 | 30 to 149 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
90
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
#define LEVELS 31
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

```c
double score(const int a[], int show) {

    int low[]={5, 8, 4, 6, 7}, high[]={32, 28, 34, 25, 30}, out[5], sum=0;
    double rate[]={2, 3, 2.4, 1.8, 2.5}, cost=0;
    int demand=custom ? demandMW[0] : 90;
    for(int i=0;i < D;i++){
        out[i]=(int)fmin(high[i], low[i] + a[i]);
        sum+=out[i];
    }
    for(int i=0;i < D && sum!=demand;i++){
        int delta=sum < demand ? (int)fmin(demand - sum, high[i] - out[i])
                                 : -(int)fmin(sum - demand, out[i] - low[i]);
        out[i]+=delta;
        sum+=delta;
    }
    for(int i=0;i < D;i++){
        cost+=rate[i] * out[i] + .04 * out[i] * out[i];
        if(show){
            printf("Generator %d: %d MW\n", i, out[i]);
        }
    }
    if(show){
        printf("Total %d MW | cost %.2f\n", sum, cost);
    }
    return cost;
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

    int low[]={5, 8, 4, 6, 7}, high[]={32, 28, 34, 25, 30}, out[5], sum=0;
    double rate[]={2, 3, 2.4, 1.8, 2.5}, cost=0;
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
    if(!readValues(demandMW, 1, 30, 149)){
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

Demand is 90 MW. Add printed generator outputs to verify 90; for generator 0 at 5 MW cost=2*5+0.04*25=11.

## 8. Exact sample output

```text
Initial
Generator 0: 6 MW
Generator 1: 22 MW
Generator 2: 25 MW
Generator 3: 25 MW
Generator 4: 12 MW
Total 90 MW | cost 289.56
Best found
Generator 0: 22 MW
Generator 1: 10 MW
Generator 2: 17 MW
Generator 3: 25 MW
Generator 4: 16 MW
Total 90 MW | cost 269.96
```

## 9. Understanding the output

Demand is 90 MW. Add printed generator outputs to verify 90; for generator 0 at 5 MW cost=2*5+0.04*25=11.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
30
```

Output:

```text
Initial
Generator 0: 5 MW
Generator 1: 8 MW
Generator 2: 4 MW
Generator 3: 6 MW
Generator 4: 7 MW
Total 30 MW | cost 79.50
Best found
Generator 0: 5 MW
Generator 1: 8 MW
Generator 2: 4 MW
Generator 3: 6 MW
Generator 4: 7 MW
Total 30 MW | cost 79.50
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

Five genes request generator outputs; clamp to individual limits then repair total demand.

**Q: What is the objective and how are constraints handled?**

Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

Demand is 90 MW. Add printed generator outputs to verify 90; for generator 0 at 5 MW cost=2*5+0.04*25=11.

**Q: What is the main limitation?**

Simplified quadratic cost, no transmission losses or ramp limits.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
