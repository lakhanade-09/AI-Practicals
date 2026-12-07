# PS 27  ·  Production makespan — Practical study guide

## 1. Original problem statement
A manufacturing company produces five different products using three machines.
Each product requires a specific sequence of operations, and each machine has
limited availability.
Develop a Genetic Algorithm to minimize the total production time (makespan).
Requirements:
• Represent production schedules as chromosomes.
• Define fitness using total completion time.
• Consider machine availability and operation dependencies.
• Apply suitable crossover and mutation operators.
• Generate the optimized production schedule.
Expected output: Production schedule with minimum makespan.

## 2. Understanding the question

A permutation orders five products, each with three prescribed machine operations.

**What are we trying to achieve?** For each operation start=max(previous operation finish,machine ready); makespan=max finish.

**Model used by the supplied program:** A chromosome orders five products. Decode each product into its ordered operations on three machines. Each machine handles one operation at a time and has a release time. Append-only machine scheduling; not all possible gap-insertion schedules are explored.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

The representation is important: A permutation orders five products, each with three prescribed machine operations.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Three machine release times, then 15 pairs (machine ID 0–2, duration 1–100), in product and operation order.

Three machine release times, then five rows of three machine/duration pairs.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `release` | 3 | 0 to 100 |
| `operations` | 30 | 0 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
0 1 0
0 1 1 2 2 3
1 3 2 4 0 5
2 5 0 1 1 2
0 2 1 3 2 4
1 4 2 5 0 1
```

## 5. Step-by-step solution

1. Read generation count and scenario data.
2. Initialize 16 shuffled permutations.
3. Evaluate every chromosome with score(); lower loss wins.
4. Select each parent by a two-candidate tournament.
5. Copy the global best unchanged (elitism).
6. Copy a segment from parent 1, fill unused values in parent 2 order; swap two genes with probability 25%.
7. Replace population and repeat; print the best candidate found.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define D 5
#define LEVELS 5
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

For each operation start=max(previous operation finish,machine ready); makespan=max finish.

```c
double score(const int a[], int show) {

    int ready[]={0, 1, 0}, end=0;
    if(custom){
        memcpy(ready, release, sizeof ready);
    }
    for(int j=0;j < D;j++){
        int k=a[j], t=0;
        for(int op=0;op < 3;op++){
            int idx=2 * (3 * k + op);
            int m=custom ? operations[idx] : (k + op) % 3,
                d=custom ? operations[idx + 1] : 1 + (k * 2 + op) % 5;
            if(t < ready[m]){
                t=ready[m];
            }
            if(show){
                printf("Product %d machine %d [%d,%d)\n", k, m, t, t + d);
            }
            t+=d;
            ready[m]=t;
            if(t > end){
                end=t;
            }
        }
    }
    if(show){
        printf("Makespan %d\n", end);
    }
    return end;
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

    int ready[]={0, 1, 0}, end=0;
    if(custom){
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
    if(!readValues(release, 3, 0, 100)){
        return 0;
    }
    if(!readValues(operations, 30, 0, 100)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `loss[a]=score(pop[a], 0);` — Evaluate the current chromosome without printing its details; the resulting loss is used for selection.
- `if(loss[q] < loss[p]){` — The lower-loss contestant wins the first parent tournament.
- `if(unit() < .25){` — A permutation child has a 25% chance of a swap mutation, preserving unique IDs.
- `memcpy(pop, next, sizeof pop);` — Replace the old population with the new one after all offspring have been constructed.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Initial product 2 uses M2 [0,5), M0 [5,6), M1 [6,8). Product 0 then starts M0 at 6 because it is busy until 6.

## 8. Exact sample output

```text
Initial
Product 2 machine 2 [0,5)
Product 2 machine 0 [5,6)
Product 2 machine 1 [6,8)
Product 0 machine 0 [6,7)
Product 0 machine 1 [8,10)
Product 0 machine 2 [10,13)
Product 4 machine 1 [10,14)
Product 4 machine 2 [14,19)
Product 4 machine 0 [19,20)
Product 3 machine 0 [20,22)
Product 3 machine 1 [22,25)
Product 3 machine 2 [25,29)
Product 1 machine 1 [25,28)
Product 1 machine 2 [29,33)
Product 1 machine 0 [33,38)
Makespan 38
Best found
Product 0 machine 0 [0,1)
Product 0 machine 1 [1,3)
Product 0 machine 2 [3,6)
Product 3 machine 0 [1,3)
Product 3 machine 1 [3,6)
Product 3 machine 2 [6,10)
Product 1 machine 1 [6,9)
Product 1 machine 2 [10,14)
Product 1 machine 0 [14,19)
Product 4 machine 1 [9,13)
Product 4 machine 2 [14,19)
Product 4 machine 0 [19,20)
Product 2 machine 2 [19,24)
Product 2 machine 0 [24,25)
Product 2 machine 1 [25,27)
Makespan 27
```

## 9. Understanding the output

Initial product 2 uses M2 [0,5), M0 [5,6), M1 [6,8). Product 0 then starts M0 at 6 because it is busy until 6.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
0 0 0
0 1 1 1 2 1
0 1 1 1 2 1
0 1 1 1 2 1
0 1 1 1 2 1
0 1 1 1 2 1
```

Output:

```text
Initial
Product 2 machine 0 [0,1)
Product 2 machine 1 [1,2)
Product 2 machine 2 [2,3)
Product 0 machine 0 [1,2)
Product 0 machine 1 [2,3)
Product 0 machine 2 [3,4)
Product 4 machine 0 [2,3)
Product 4 machine 1 [3,4)
Product 4 machine 2 [4,5)
Product 3 machine 0 [3,4)
Product 3 machine 1 [4,5)
Product 3 machine 2 [5,6)
Product 1 machine 0 [4,5)
Product 1 machine 1 [5,6)
Product 1 machine 2 [6,7)
Makespan 7
Best found
Product 2 machine 0 [0,1)
Product 2 machine 1 [1,2)
Product 2 machine 2 [2,3)
Product 0 machine 0 [1,2)
Product 0 machine 1 [2,3)
Product 0 machine 2 [3,4)
Product 4 machine 0 [2,3)
Product 4 machine 1 [3,4)
Product 4 machine 2 [4,5)
Product 3 machine 0 [3,4)
Product 3 machine 1 [4,5)
Product 3 machine 2 [5,6)
Product 1 machine 0 [4,5)
Product 1 machine 1 [5,6)
Product 1 machine 2 [6,7)
Makespan 7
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

A permutation orders five products, each with three prescribed machine operations.

**Q: What is the objective and how are constraints handled?**

For each operation start=max(previous operation finish,machine ready); makespan=max finish.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Initial product 2 uses M2 [0,5), M0 [5,6), M1 [6,8). Product 0 then starts M0 at 6 because it is busy until 6.

**Q: What is the main limitation?**

Append-only machine scheduling; not all possible gap-insertion schedules are explored.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. For each operation start=max(previous operation finish,machine ready); makespan=max finish.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
