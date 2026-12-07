# PS 29  ·  Traffic signal timing — Practical study guide

## 1. Original problem statement
A city has four interconnected traffic signals. Each signal controls traffic movement in
different directions, and each direction experiences different traffic volumes.
Develop a Genetic Algorithm to optimize the green signal duration to minimize the
average waiting time of vehicles.
Requirements:
• Represent signal durations as chromosomes.
• Define fitness based on average vehicle waiting time.
• Set minimum and maximum green signal duration constraints.
• Apply crossover and mutation.
• Compare optimized and initial signal timings.
Expected output: Optimized traffic signal timings and reduced waiting time.

## 2. Understanding the question

Four genes 0–40 decode to main-road green=10+gene; cross-road green=60−main green.

**What are we trying to achieve?** Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

**Model used by the supplied program:** Each of four signals has a fixed 60-second cycle with two opposing phases. Choose a main green of 10–50 seconds. Uniform arrivals give mean delay red²/(2 × cycle); weight both approaches by volume. This simplified model omits queues and offsets. Uniform arrivals, fixed 60-second cycle; no queue spillback or offsets.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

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
    if(!readValues(mainVolume, 4, 1, 1000)){
        return 0;
    }
    if(!readValues(crossVolume, 4, 1, 1000)){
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

### GA terminology and example

A chromosome contains four genes, one per signal. For example stored genes [9,33,18,12] decode to [19,43,28,22] seconds. In a single-point crossover at index 2, parents [30,10,25,15] and [20,35,15,25] produce [30,10,15,25]. Mutation may replace one gene with another integer from 0–40. These parent values are illustrative, not an execution trace.

## 7. Dry run and calculation

Sample has 41 vehicles. For GA initial signal 1 green 19, red 41: (8*41²+3*19²)/120=121.0917 vehicle-seconds. Divide the sum over four signals by 41.

| Stage | Signal | Green | Red | Weighted wait |
|---|---:|---:|---:|---:|
| Initial | 1 | 19 | 41 | 121.091667 |
| Initial | 2 | 43 | 17 | 115.083333 |
| Initial | 3 | 28 | 32 | 77.333333 |
| Initial | 4 | 22 | 38 | 72.333333 |
| Best | 1 | 43 | 17 | 65.491667 |
| Best | 2 | 23 | 37 | 65.083333 |
| Best | 3 | 37 | 23 | 72.083333 |
| Best | 4 | 22 | 38 | 72.333333 |

Divide each stage total by 41: 9.410772 and 6.707114 seconds. Improvement = 28.73% (derived, not printed).

## 8. Exact sample output

```text
Initial
Signal 1 green 19 s
Signal 2 green 43 s
Signal 3 green 28 s
Signal 4 green 22 s
Average wait 9.411 s
Best found
Signal 1 green 43 s
Signal 2 green 23 s
Signal 3 green 37 s
Signal 4 green 22 s
Average wait 6.707 s
```

## 9. Understanding the output

Sample has 41 vehicles. For GA initial signal 1 green 19, red 41: (8*41²+3*19²)/120=121.0917 vehicle-seconds. Divide the sum over four signals by 41.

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
Signal 1 green 19 s
Signal 2 green 43 s
Signal 3 green 28 s
Signal 4 green 22 s
Average wait 9.046 s
Best found
Signal 1 green 50 s
Signal 2 green 45 s
Signal 3 green 49 s
Signal 4 green 49 s
Average wait 3.006 s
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

Four genes 0–40 decode to main-road green=10+gene; cross-road green=60−main green.

**Q: What is the objective and how are constraints handled?**

Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Sample has 41 vehicles. For GA initial signal 1 green 19, red 41: (8*41²+3*19²)/120=121.0917 vehicle-seconds. Divide the sum over four signals by 41.

**Q: What is the main limitation?**

Uniform arrivals, fixed 60-second cycle; no queue spillback or offsets.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Minimize sum(mainVolume*red²+crossVolume*green²)/(120*total vehicles).

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
