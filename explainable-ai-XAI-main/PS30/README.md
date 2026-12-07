# PS 30  ·  Generator dispatch — Practical study guide

## 1. Original problem statement
A power generation company operates five generators with different generation
capacities and operating costs.
The objective is to determine the generation output of each generator to satisfy a
specified electricity demand while minimizing the total generation cost.
Develop a Genetic Algorithm for economic load dispatch.
Requirements:
• Represent generator outputs as chromosomes.
• Define fitness based on total generation cost.
• Ensure that total generation meets the required demand.
• Consider generator capacity constraints.
• Generate the minimum-cost generation schedule.
Expected output: Optimal generator output and total generation cost.

## 2. Understanding the question

Five genes request generator outputs; clamp to individual limits then repair total demand.

**What are we trying to achieve?** Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

**Model used by the supplied program:** The five output genes request integer MW. Clamp to unit ranges, then repair the sum to the required 90 MW. Minimize quadratic operating cost. Simplified quadratic cost, no transmission losses or ramp limits.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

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
    if(!readValues(demandMW, 1, 30, 149)){
        return 0;
    }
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

Demand is 90 MW. Add printed generator outputs to verify 90; for generator 0 at 5 MW cost=2*5+0.04*25=11.

## 8. Exact sample output

```text
Initial
Generator 0: 5 MW
Generator 1: 23 MW
Generator 2: 18 MW
Generator 3: 15 MW
Generator 4: 29 MW
Total 90 MW | cost 299.46
Best found
Generator 0: 22 MW
Generator 1: 9 MW
Generator 2: 19 MW
Generator 3: 24 MW
Generator 4: 16 MW
Total 90 MW | cost 270.12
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

O((G+1)*P*(D+F)) time, where F is one score evaluation cost; O(P*D) optimizer storage plus scenario/evaluation arrays.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Five genes request generator outputs; clamp to individual limits then repair total demand.

**Q: What is the objective and how are constraints handled?**

Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Demand is 90 MW. Add printed generator outputs to verify 90; for generator 0 at 5 MW cost=2*5+0.04*25=11.

**Q: What is the main limitation?**

Simplified quadratic cost, no transmission losses or ramp limits.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Cost=sum(rate[i]*MW[i]+0.04*MW[i]²). Limits low=[5,8,4,6,7], high=[32,28,34,25,30].

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
