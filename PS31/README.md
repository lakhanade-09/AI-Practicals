# PS 31  ·  Network routing — Practical study guide

## 1. Original problem statement
A communication network consists of 10 routers interconnected through multiple
links. Each link has a different transmission cost, and the objective is to identify a low-
cost path between a source and destination.
Implement a Genetic Algorithm to optimize network routing.
Requirements:
• Represent a candidate route as a chromosome.
• Define fitness using total routing cost.
• Ensure that routes contain valid connected links.
• Apply selection, crossover and mutation.
• Identify the route with minimum cost.
Expected output: Optimized network path and total routing cost.

## 2. Understanding the question

Binary choices at routers select forward steps of one or two IDs.

**What are we trying to achieve?** Follow legal forward links; accumulate cost and delay. The score returns cost only; delay is reported but not minimized directly.

**Model used by the supplied program:** The sample graph has ten routers. Directed links advance one or two router IDs; both moves carry positive cost and delay. Each router’s gene selects the next valid link. Source is 0 and destination is 9. Only forward one/two-step topology; no arbitrary graph.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

The representation is important: Binary choices at routers select forward steps of one or two IDs.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Source and destination router IDs (0–9, source < destination), then 17 link pairs (cost, delay). Enter links in order 0→1, 0→2, 1→2, 1→3, …, 8→9.

Source and goal IDs followed by cost/delay pairs for forward links, in source order, step 1 then step 2 where available.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `endpoints` | 2 | 0 to 9 |
| `links` | 34 | 1 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
0 9
4 2
1 3
5 4
2 1
6 2
3 3
1 4
4 1
2 2
5 3
3 4
6 1
4 2
1 3
5 4
2 1
6 2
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
#define D 10
#define LEVELS 2
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Follow legal forward links; accumulate cost and delay. The score returns cost only; delay is reported but not minimized directly.

```c
double score(const int a[], int show) {

    int u=custom ? endpoints[0] : 0, goal=custom ? endpoints[1] : 9, cost=0, delay=0;
    if(show){
        printf("Route %d", u);
    }
    while(u < goal){
        int step=(u + 1 < goal && a[u]) ? 2 : 1;
        int k=2 * (2 * u + step - 1);
        cost+=custom ? links[k] : 1 + (u + 3 * step) % 6;
        delay+=custom ? links[k + 1] : 1 + (2 * u + step) % 4;
        u+=step;
        if(show){
            printf(" %d", u);
        }
    }
    if(show){
        printf(" | cost %d delay %d\n", cost, delay);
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

    int u=custom ? endpoints[0] : 0, goal=custom ? endpoints[1] : 9, cost=0, delay=0;
    if(show){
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
    if(!readValues(endpoints, 2, 0, 9)){
        return 0;
    }
    if(!readValues(links, 34, 1, 100)){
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

For route 0–2–4–5–7–9, select the corresponding five link records and sum their costs and delays; sample reports cost 14 and delay 10.

## 8. Exact sample output

```text
Initial
Route 0 1 3 4 6 8 9 | cost 19 delay 15
Best found
Route 0 2 4 5 7 9 | cost 14 delay 10
```

## 9. Understanding the output

For route 0–2–4–5–7–9, select the corresponding five link records and sum their costs and delays; sample reports cost 14 and delay 10.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
1 3
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
2 1
```

Output:

```text
Initial
Route 1 3 | cost 2 delay 1
Best found
Route 1 3 | cost 2 delay 1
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

Binary choices at routers select forward steps of one or two IDs.

**Q: What is the objective and how are constraints handled?**

Follow legal forward links; accumulate cost and delay. The score returns cost only; delay is reported but not minimized directly.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

For route 0–2–4–5–7–9, select the corresponding five link records and sum their costs and delays; sample reports cost 14 and delay 10.

**Q: What is the main limitation?**

Only forward one/two-step topology; no arbitrary graph.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Follow legal forward links; accumulate cost and delay. The score returns cost only; delay is reported but not minimized directly.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
