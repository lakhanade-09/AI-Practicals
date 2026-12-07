# PS 49  ·  ACO communication route — Practical study guide

## 1. Original problem statement
A communication network consists of 10 routers connected through multiple
communication links. Each link has a different transmission cost and delay.
Develop an ACO-based network routing system to identify an efficient path between a
source router and a destination router.
Requirements:
• Represent routers as graph nodes.
• Define link costs and connectivity.
• Initialize pheromone levels on network links.
• Define heuristic information based on link cost.
• Implement ant-based route selection.
• Update pheromone levels based on successful paths.
• Identify the path with minimum routing cost.
Expected output: Optimized network path and total routing cost.

## 2. Understanding the question

Ten routers have symmetric cost and delay matrices.

**What are we trying to achieve?** Ants minimize combined cost+delay; the transition heuristic uses inverse link cost alone. Valid links have positive cost.

**Model used by the supplied program:** Ten routers use positive cost and delay. The objective sums the two in normalized units; output reports each component. Cost and delay are combined as teaching-model units, not calibrated real network metrics.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: Ten routers have symmetric cost and delay matrices.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Square undirected cost matrix in row order. Use 0 for absent links and the diagonal. Source/reservoir is 0. For path searches the goal is the last node. Matrix size is 10 × 10. Follow with a symmetric delay matrix of the same size.

10×10 cost matrix followed by 10×10 delay matrix; matching links represent the same router connection.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `matrix` | 100 | 0 to 1000 |
| `delay` | 100 | 0 to 1000 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
0 3 5 0 0 0 0 0 0 0
3 0 1 3 0 0 0 0 0 0
5 1 0 4 1 0 0 0 0 0
0 3 4 0 2 4 0 0 0 0
0 0 1 2 0 5 2 0 0 0
0 0 0 4 5 0 3 5 0 0
0 0 0 0 2 3 0 1 3 0
0 0 0 0 0 5 1 0 4 1
0 0 0 0 0 0 3 4 0 2
0 0 0 0 0 0 0 1 2 0
0 2 3 0 0 0 0 0 0 0
2 0 1 2 0 0 0 0 0 0
3 1 0 3 1 0 0 0 0 0
0 2 3 0 2 3 0 0 0 0
0 0 1 2 0 1 2 0 0 0
0 0 0 3 1 0 3 1 0 0
0 0 0 0 2 3 0 2 3 0
0 0 0 0 0 1 2 0 1 2
0 0 0 0 0 0 3 1 0 3
0 0 0 0 0 0 0 2 3 0
```

## 5. Step-by-step solution

1. Read iteration count and scenario.
2. Initialize all pheromone values to 1.
3. For each iteration, clear deposits and construct 24 candidates.
4. Enumerate legal next edges and use weight=tau*eta²; choose proportionally to weight.
5. Evaluate completed candidates and retain the smallest loss/cost.
6. Deposit 1/(1+loss) on selected choices or edges; update tau=0.8*tau+deposit+0.0001.
7. Repeat and print the best candidate; incomplete edge-based candidates do not receive deposits.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define N 10
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Ants minimize combined cost+delay; the transition heuristic uses inverse link cost alone. Valid links have positive cost.

### Input and validation

```c
    if(!readScenario(&rounds)){
        puts("Invalid input. Use: rounds [custom], followed by the documented scenario data.");
        return 1;
    }
```

Reads the scenario before optimization; invalid data exits instead of entering the solver.

### Pheromone update

```c
                tau[u][v]=.8 * tau[u][v] + deposit[u][v] + .0001;
            }
        }
    }
```

Old trail strength is reduced to 80%, deposits are added, and a small positive floor increment maintains exploration.

### Input bounds

```c
    if(!readValues(matrix, 100, 0, 1000)){
        return 0;
    }
    if(!readValues(delay, 100, 0, 1000)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `seen[v]=1;` — Mark the vertex before adding it to the queue, preventing duplicate enqueues.
- `tau[u][v]=1;` — All edge trails start equally strong; initially the heuristic determines relative desirability.
- `weight[src * N + v]=tau[src][v] * eta * eta;` — Flatten the source/destination pair into a roulette-wheel index; illegal transitions retain weight zero.
- `int e=choose(weight, (N + 1) * N);` — Sample an edge proportionally to its positive weight. A negative result means no feasible move remains.
- `deposit[from[k]][to[k]]+=1.0 / (1 + total);` — Reward each edge used by a completed candidate; lower total cost gives a larger deposit.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `choose()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Route 0–1–2–4–6–7–9 has cost 9 and delay 10, so combined score is 19.

## 8. Exact sample output

```text
Route 0 1 2 4 6 7 9
Cost + delay 19
Cost 9 delay 10
```

## 9. Understanding the output

Route 0–1–2–4–6–7–9 has cost 9 and delay 10, so combined score is 19.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
0 2 0 0 0 0 0 0 0 0
2 0 2 0 0 0 0 0 0 0
0 2 0 2 0 0 0 0 0 0
0 0 2 0 2 0 0 0 0 0
0 0 0 2 0 2 0 0 0 0
0 0 0 0 2 0 2 0 0 0
0 0 0 0 0 2 0 2 0 0
0 0 0 0 0 0 2 0 2 0
0 0 0 0 0 0 0 2 0 2
0 0 0 0 0 0 0 0 2 0
0 1 0 0 0 0 0 0 0 0
1 0 1 0 0 0 0 0 0 0
0 1 0 1 0 0 0 0 0 0
0 0 1 0 1 0 0 0 0 0
0 0 0 1 0 1 0 0 0 0
0 0 0 0 1 0 1 0 0 0
0 0 0 0 0 1 0 1 0 0
0 0 0 0 0 0 1 0 1 0
0 0 0 0 0 0 0 1 0 1
0 0 0 0 0 0 0 0 1 0
```

Output:

```text
Route 0 1 2 3 4 5 6 7 8 9
Cost + delay 27
Cost 18 delay 9
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O(G*A*(K+F)+G*T) time, where A=24 ants, K construction work, F evaluation work and T pheromone entries; O(T+D) working storage plus scenario data.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Ten routers have symmetric cost and delay matrices.

**Q: What is the objective and how are constraints handled?**

Ants minimize combined cost+delay; the transition heuristic uses inverse link cost alone. Valid links have positive cost.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Route 0–1–2–4–6–7–9 has cost 9 and delay 10, so combined score is 19.

**Q: What is the main limitation?**

Cost and delay are combined as teaching-model units, not calibrated real network metrics.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Ants minimize combined cost+delay; the transition heuristic uses inverse link cost alone. Valid links have positive cost.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
