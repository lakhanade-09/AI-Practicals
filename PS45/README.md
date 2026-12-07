# PS 45  ·  Network routing — Practical study guide

## 1. Original problem statement
A computer network consists of 10 routers interconnected through communication
links. Each link has a different transmission cost and delay.
Develop a PSO-based optimization system to find an efficient path between a source
router and destination router.
Requirements:
• Represent particles as candidate network paths.
• Define fitness using transmission cost and delay.
• Ensure that selected paths contain valid network links.
• Implement pBest and gBest.
• Identify the best routing path.
Expected output: Optimized network path with minimum routing cost

## 2. Understanding the question

Binary choices at routers select forward steps of one or two IDs.

**What are we trying to achieve?** Follow forward links and minimize cost+delay (unlike PS31, which minimizes cost alone).

**Model used by the supplied program:** The sample graph has ten routers. Directed links advance one or two router IDs; both moves carry positive cost and delay. Each router’s gene selects the next valid link. Source is 0 and destination is 9. Only forward one/two-step topology; no arbitrary graph.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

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
#define D 10
#define LEVELS 2
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Follow forward links and minimize cost+delay (unlike PS31, which minimizes cost alone).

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
    return cost + delay;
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
    if(!readValues(endpoints, 2, 0, 9)){
        return 0;
    }
    if(!readValues(links, 34, 1, 100)){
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

For route 0–2–4–5–7–9, select the corresponding five link records and sum their costs and delays; sample reports cost 14 and delay 10.

## 8. Exact sample output

```text
Initial
Route 0 1 2 4 5 7 9 | cost 22 delay 13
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
Route 1 2 3 | cost 4 delay 2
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

O((G+1)*P*(D+F)) time; O(P*D) swarm storage plus scenario/evaluation arrays.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Binary choices at routers select forward steps of one or two IDs.

**Q: What is the objective and how are constraints handled?**

Follow forward links and minimize cost+delay (unlike PS31, which minimizes cost alone).

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

For route 0–2–4–5–7–9, select the corresponding five link records and sum their costs and delays; sample reports cost 14 and delay 10.

**Q: What is the main limitation?**

Only forward one/two-step topology; no arbitrary graph.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Follow forward links and minimize cost+delay (unlike PS31, which minimizes cost alone).

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
