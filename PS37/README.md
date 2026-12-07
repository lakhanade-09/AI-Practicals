# PS 37  ·  Virtual machine allocation — Practical study guide

## 1. Original problem statement
A cloud service provider has 10 virtual machines and 20 incoming computational tasks.
Each task has different CPU and memory requirements.
Develop a PSO-based resource allocation system to distribute tasks among virtual
machines while minimizing load imbalance and resource wastage.
Requirements:
• Represent each particle as a task-to-VM allocation.
• Define fitness using CPU utilization, memory utilization and load imbalance.
• Consider VM capacity constraints.
• Implement velocity and position updates.
• Identify the best task allocation.
• Compare resource utilization before and after optimization.
Expected output: Optimized VM allocation and balanced resource utilization.

## 2. Understanding the question

Twenty genes assign tasks to ten VM IDs.

**What are we trying to achieve?** Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

**Model used by the supplied program:** Twenty tasks have deterministic CPU and RAM demands shown in the listing. Each of ten VMs has 12 units of each resource. Minimize overload, load imbalance and unused capacity on active VMs. Overload is penalized and may remain in an infeasible result.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Twenty genes assign tasks to ten VM IDs.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Ten pairs of VM capacities (CPU, RAM), then twenty task-demand pairs in the same units.

Ten CPU/RAM capacity pairs, then twenty CPU/RAM task demand pairs.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `capacities` | 20 | 1 to 100 |
| `demands` | 40 | 1 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
12 12
12 12
12 12
12 12
12 12
12 12
12 12
12 12
12 12
12 12
1 1
2 4
3 3
4 2
1 1
2 4
3 3
4 2
1 1
2 4
3 3
4 2
1 1
2 4
3 3
4 2
1 1
2 4
3 3
4 2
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
#define D 20
#define LEVELS 10
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

```c
double score(const int a[], int show) {

    int totalCpu=0, totalRam=0, activeCpu=0, activeRam=0;
    int cpu[10]={0}, ram[10]={0}, over=0, active=0, waste=0;
    double imbalance=0;
    for(int j=0;j < D;j++){
        int c=custom ? demands[2 * j] : 1 + j % 4,
            r=custom ? demands[2 * j + 1] : 1 + (j * 3) % 4;
        cpu[a[j]]+=c;
        ram[a[j]]+=r;
        totalCpu+=c;
        totalRam+=r;
        if(show){
            printf("Task %d -> VM %d\n", j, a[j]);
        }
    }
    for(int m=0;m < 10;m++){
        int cc=custom ? capacities[2 * m] : 12, rc=custom ? capacities[2 * m + 1] : 12;
        if(cpu[m] || ram[m]){
            active++;
            activeCpu+=cc;
            activeRam+=rc;
            waste+=(int)(fmax(0, cc - cpu[m]) + fmax(0, rc - ram[m]));
        }
        over+=(int)(fmax(0, cpu[m] - cc) + fmax(0, ram[m] - rc));
        imbalance+=pow(cpu[m] - totalCpu / 10.0, 2) + pow(ram[m] - totalRam / 10.0, 2);
    }
    if(show){
        printf(
            "Active %d | CPU %.1f%% RAM %.1f%% (active pool) | imbalance %.0f | overload %d\n",
            active, 100.0 * totalCpu / activeCpu, 100.0 * totalRam / activeRam, imbalance,
            over);
    }
    if(show && over){
        puts("Capacity exceeded: infeasible candidate");
    }
    return 1e8 * over + imbalance + .1 * waste;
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

    int totalCpu=0, totalRam=0, activeCpu=0, activeRam=0;
    int cpu[10]={0}, ram[10]={0}, over=0, active=0, waste=0;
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
    if(!readValues(capacities, 20, 1, 100)){
        return 0;
    }
    if(!readValues(demands, 40, 1, 100)){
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

Add CPU and RAM demands of tasks assigned to each VM. Compare totals with capacity 12/12 in the sample. Utilization is total demand divided by active-pool capacity.

## 8. Exact sample output

```text
Initial
Task 0 -> VM 2
Task 1 -> VM 4
Task 2 -> VM 6
Task 3 -> VM 6
Task 4 -> VM 1
Task 5 -> VM 5
Task 6 -> VM 2
Task 7 -> VM 8
Task 8 -> VM 3
Task 9 -> VM 4
Task 10 -> VM 2
Task 11 -> VM 7
Task 12 -> VM 0
Task 13 -> VM 2
Task 14 -> VM 2
Task 15 -> VM 3
Task 16 -> VM 7
Task 17 -> VM 7
Task 18 -> VM 2
Task 19 -> VM 2
Active 9 | CPU 46.3% RAM 46.3% (active pool) | imbalance 552 | overload 14
Capacity exceeded: infeasible candidate
Best found
Task 0 -> VM 4
Task 1 -> VM 0
Task 2 -> VM 0
Task 3 -> VM 7
Task 4 -> VM 2
Task 5 -> VM 6
Task 6 -> VM 9
Task 7 -> VM 1
Task 8 -> VM 7
Task 9 -> VM 6
Task 10 -> VM 1
Task 11 -> VM 4
Task 12 -> VM 8
Task 13 -> VM 5
Task 14 -> VM 2
Task 15 -> VM 3
Task 16 -> VM 1
Task 17 -> VM 9
Task 18 -> VM 8
Task 19 -> VM 5
Active 10 | CPU 41.7% RAM 41.7% (active pool) | imbalance 52 | overload 0
```

## 9. Understanding the output

Add CPU and RAM demands of tasks assigned to each VM. Compare totals with capacity 12/12 in the sample. Utilization is total demand divided by active-pool capacity.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
24 24
24 24
24 24
24 24
24 24
24 24
24 24
24 24
24 24
24 24
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
1 1
```

Output:

```text
Initial
Task 0 -> VM 2
Task 1 -> VM 4
Task 2 -> VM 6
Task 3 -> VM 6
Task 4 -> VM 1
Task 5 -> VM 5
Task 6 -> VM 2
Task 7 -> VM 8
Task 8 -> VM 3
Task 9 -> VM 4
Task 10 -> VM 2
Task 11 -> VM 7
Task 12 -> VM 0
Task 13 -> VM 2
Task 14 -> VM 2
Task 15 -> VM 3
Task 16 -> VM 7
Task 17 -> VM 7
Task 18 -> VM 2
Task 19 -> VM 2
Active 9 | CPU 9.3% RAM 9.3% (active pool) | imbalance 68 | overload 0
Best found
Task 0 -> VM 8
Task 1 -> VM 1
Task 2 -> VM 0
Task 3 -> VM 3
Task 4 -> VM 0
Task 5 -> VM 6
Task 6 -> VM 6
Task 7 -> VM 2
Task 8 -> VM 7
Task 9 -> VM 1
Task 10 -> VM 5
Task 11 -> VM 4
Task 12 -> VM 5
Task 13 -> VM 4
Task 14 -> VM 2
Task 15 -> VM 3
Task 16 -> VM 3
Task 17 -> VM 9
Task 18 -> VM 9
Task 19 -> VM 7
Active 10 | CPU 8.3% RAM 8.3% (active pool) | imbalance 4 | overload 0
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

Twenty genes assign tasks to ten VM IDs.

**Q: What is the objective and how are constraints handled?**

Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

Add CPU and RAM demands of tasks assigned to each VM. Compare totals with capacity 12/12 in the sample. Utilization is total demand divided by active-pool capacity.

**Q: What is the main limitation?**

Overload is penalized and may remain in an infeasible result.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
