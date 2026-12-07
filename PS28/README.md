# PS 28  ·  Virtual machine allocation — Practical study guide

## 1. Original problem statement
A cloud service provider has 10 virtual machines and 20 incoming computational tasks.
Each task has different CPU and memory requirements.
The objective is to allocate tasks to virtual machines to minimize resource wastage and
load imbalance.
Develop a Genetic Algorithm for optimal task allocation.
Requirements:
• Represent task-to-VM assignments as chromosomes.
• Define fitness using CPU and memory utilization.
• Penalize overloaded virtual machines.
• Apply selection, crossover and mutation.
• Compare resource utilization before and after optimization.
Expected output: Optimized task allocation with improved resource utilization.

## 2. Understanding the question

Twenty genes assign tasks to ten VM IDs.

**What are we trying to achieve?** Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

**Model used by the supplied program:** Twenty tasks have deterministic CPU and RAM demands shown in the listing. Each of ten VMs has 12 units of each resource. Minimize overload, load imbalance and unused capacity on active VMs. Overload is penalized and may remain in an infeasible result.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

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

1. Read generation count and scenario data.
2. Initialize 16 random chromosomes with genes in the allowed range.
3. Evaluate every chromosome with score(); lower loss wins.
4. Select each parent by a two-candidate tournament.
5. Copy the global best unchanged (elitism).
6. Choose a single crossover point and combine parents; replace each offspring gene randomly with probability 12%.
7. Replace population and repeat; print the best candidate found.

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

### Elitism

```c
        memcpy(next[0], best, sizeof best);
        for(int a=1;a < POP;a++){
            int p=pick(POP), q=pick(POP), r=pick(POP), s=pick(POP);
            if(loss[q] < loss[p]){
```

Copies the best chromosome unchanged into the next population.

### Input bounds

```c
    if(!readValues(capacities, 20, 1, 100)){
        return 0;
    }
    if(!readValues(demands, 40, 1, 100)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `loss[a]=score(pop[a], 0);` — Evaluate the current chromosome without printing its details; the resulting loss is used for selection.
- `if(loss[q] < loss[p]){` — The lower-loss contestant wins the first parent tournament.
- `int cut=pick(D);` — Choose the boundary between genes inherited from the first and second parent.
- `if(unit() < .12){` — Each offspring gene independently has a 12% chance of being replaced with a random legal value.
- `memcpy(pop, next, sizeof pop);` — Replace the old population with the new one after all offspring have been constructed.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Add CPU and RAM demands of tasks assigned to each VM. Compare totals with capacity 12/12 in the sample. Utilization is total demand divided by active-pool capacity.

## 8. Exact sample output

```text
Initial
Task 0 -> VM 2
Task 1 -> VM 8
Task 2 -> VM 4
Task 3 -> VM 2
Task 4 -> VM 7
Task 5 -> VM 3
Task 6 -> VM 6
Task 7 -> VM 2
Task 8 -> VM 1
Task 9 -> VM 5
Task 10 -> VM 5
Task 11 -> VM 3
Task 12 -> VM 2
Task 13 -> VM 0
Task 14 -> VM 8
Task 15 -> VM 4
Task 16 -> VM 3
Task 17 -> VM 5
Task 18 -> VM 4
Task 19 -> VM 7
Active 9 | CPU 46.3% RAM 46.3% (active pool) | imbalance 216 | overload 0
Best found
Task 0 -> VM 7
Task 1 -> VM 0
Task 2 -> VM 8
Task 3 -> VM 2
Task 4 -> VM 1
Task 5 -> VM 1
Task 6 -> VM 4
Task 7 -> VM 0
Task 8 -> VM 7
Task 9 -> VM 5
Task 10 -> VM 3
Task 11 -> VM 8
Task 12 -> VM 7
Task 13 -> VM 6
Task 14 -> VM 6
Task 15 -> VM 7
Task 16 -> VM 4
Task 17 -> VM 2
Task 18 -> VM 9
Task 19 -> VM 5
Active 10 | CPU 41.7% RAM 41.7% (active pool) | imbalance 40 | overload 0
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
Task 1 -> VM 8
Task 2 -> VM 4
Task 3 -> VM 2
Task 4 -> VM 7
Task 5 -> VM 3
Task 6 -> VM 6
Task 7 -> VM 2
Task 8 -> VM 1
Task 9 -> VM 5
Task 10 -> VM 5
Task 11 -> VM 3
Task 12 -> VM 2
Task 13 -> VM 0
Task 14 -> VM 8
Task 15 -> VM 4
Task 16 -> VM 3
Task 17 -> VM 5
Task 18 -> VM 4
Task 19 -> VM 7
Active 9 | CPU 9.3% RAM 9.3% (active pool) | imbalance 28 | overload 0
Best found
Task 0 -> VM 6
Task 1 -> VM 2
Task 2 -> VM 1
Task 3 -> VM 2
Task 4 -> VM 3
Task 5 -> VM 1
Task 6 -> VM 8
Task 7 -> VM 0
Task 8 -> VM 3
Task 9 -> VM 5
Task 10 -> VM 4
Task 11 -> VM 7
Task 12 -> VM 7
Task 13 -> VM 7
Task 14 -> VM 5
Task 15 -> VM 6
Task 16 -> VM 8
Task 17 -> VM 0
Task 18 -> VM 2
Task 19 -> VM 4
Active 9 | CPU 9.3% RAM 9.3% (active pool) | imbalance 12 | overload 0
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O((G+1)*P*(D+F)) time, where F is one score evaluation cost; O(P*D) optimizer storage plus scenario/evaluation arrays.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Twenty genes assign tasks to ten VM IDs.

**Q: What is the objective and how are constraints handled?**

Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Add CPU and RAM demands of tasks assigned to each VM. Compare totals with capacity 12/12 in the sample. Utilization is total demand divided by active-pool capacity.

**Q: What is the main limitation?**

Overload is penalized and may remain in an infeasible result.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Loss=1e8*overload+sum squared CPU/RAM deviations from mean+0.1*unused active capacity.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
