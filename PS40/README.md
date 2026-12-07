# PS 40  ·  Production allocation — Practical study guide

## 1. Original problem statement
A manufacturing company produces multiple products using different machines. Each
machine has a limited operating capacity, and each product requires a specific
amount of processing time.
Develop a PSO-based optimization system to minimize the total production cost and
processing time.
Requirements:
• Represent each particle as a production allocation.
• Define a fitness function based on production cost and completion time.
• Consider machine capacity constraints.
•  Update particle positions and velocities.
•  Identify the best production allocation.
Expected output: Optimized production plan.

## 2. Understanding the question

Six genes assign products to three machines.

**What are we trying to achieve?** Loss=cost+makespan+1e6*overtime; sum assigned durations per machine and multiply by rate.

**Model used by the supplied program:** Assign six products to three machines, each limited to 12 time units. Processing time depends on the product and machine. The loss combines cost, makespan and a large overtime penalty. Independent products, no multi-operation dependencies.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Six genes assign products to three machines.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Three machine time limits, then three hourly rates, then eighteen durations (one per product-machine combination, in product order).

Three machine capacity limits, three operating rates, then six rows of three alternative processing durations.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `limits` | 3 | 1 to 200 |
| `rates` | 3 | 1 to 100 |
| `durations` | 18 | 1 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
12 12 12
2 3 4
2 3 4
3 4 5
4 5 2
5 2 3
2 3 4
3 4 5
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
#define D 6
#define LEVELS 3
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=cost+makespan+1e6*overtime; sum assigned durations per machine and multiply by rate.

```c
double score(const int a[], int show) {

    int time[3]={0}, rate[]={2, 3, 4}, cost=0, over=0, end=0;
    for(int j=0;j < D;j++){
        int m=a[j], d=custom ? durations[3 * j + m] : 2 + (j + m) % 4;
        time[m]+=d;
        cost+=(custom ? rates[m] : rate[m]) * d;
        if(show){
            printf("Product %d machine %d\n", j, m);
        }
    }
    for(int m=0;m < 3;m++){
        int cap=custom ? limits[m] : 12;
        if(time[m] > cap){
            over+=time[m] - cap;
        }
        if(time[m] > end){
            end=time[m];
        }
    }
    if(show){
        printf("Cost %d makespan %d overtime %d\n", cost, end, over);
    }
    if(show && over){
        puts("Machine capacity exceeded: infeasible candidate");
    }
    return cost + end + 1e6 * over;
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

    int time[3]={0}, rate[]={2, 3, 4}, cost=0, over=0, end=0;
    for(int j=0;j < D;j++){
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
    if(!readValues(limits, 3, 1, 200)){
        return 0;
    }
    if(!readValues(rates, 3, 1, 100)){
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

For each printed product-machine pair, look up its duration in that product row. Sum durations per machine; maximum is makespan and excess above limits is overtime.

## 8. Exact sample output

```text
Initial
Product 0 machine 0
Product 1 machine 1
Product 2 machine 1
Product 3 machine 1
Product 4 machine 0
Product 5 machine 1
Cost 53 makespan 15 overtime 3
Machine capacity exceeded: infeasible candidate
Best found
Product 0 machine 0
Product 1 machine 0
Product 2 machine 2
Product 3 machine 1
Product 4 machine 0
Product 5 machine 0
Cost 34 makespan 10 overtime 0
```

## 9. Understanding the output

For each printed product-machine pair, look up its duration in that product row. Sum durations per machine; maximum is makespan and excess above limits is overtime.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
20 20 20
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
```

Output:

```text
Initial
Product 0 machine 0
Product 1 machine 1
Product 2 machine 1
Product 3 machine 1
Product 4 machine 0
Product 5 machine 1
Cost 6 makespan 4 overtime 0
Best found
Product 0 machine 0
Product 1 machine 1
Product 2 machine 2
Product 3 machine 0
Product 4 machine 2
Product 5 machine 1
Cost 6 makespan 2 overtime 0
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

Six genes assign products to three machines.

**Q: What is the objective and how are constraints handled?**

Loss=cost+makespan+1e6*overtime; sum assigned durations per machine and multiply by rate.

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

For each printed product-machine pair, look up its duration in that product row. Sum durations per machine; maximum is makespan and excess above limits is overtime.

**Q: What is the main limitation?**

Independent products, no multi-operation dependencies.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Loss=cost+makespan+1e6*overtime; sum assigned durations per machine and multiply by rate.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
