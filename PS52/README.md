# PS 52  ·  ACO warehouse navigation — Practical study guide

## 1. Original problem statement
An automated robot operates in a warehouse and must transport packages between
storage locations while avoiding obstacles.
Develop an ACO-based pathfinding system to identify an efficient collision-free path.
Requirements:
• Represent the warehouse as a 2D grid.
• Define free cells and blocked cells.
• Initialize pheromone values on possible movements.
• Use distance to destination as heuristic information.
• Implement ant movement and pheromone updating.
• Identify the shortest feasible path.
• Display the path on the warehouse grid.
Expected output: Optimized robot navigation path.

## 2. Understanding the question

A 4×4 grid is flattened to IDs 0–15; start 0, goal 15.

**What are we trying to achieve?** Choose unvisited free four-neighbor cells using pheromone and distance-to-goal heuristic.

**Model used by the supplied program:** The editable 4 × 4 grid starts at cell 0 and ends at cell 15. Cells 5, 6 and 9 are blocked. Four-direction unit moves use Manhattan distance to the goal. Fixed grid; no guarantee that ants discover a feasible path.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: A 4×4 grid is flattened to IDs 0–15; start 0, goal 15.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Sixteen cells in row order. 0 means free and 1 means blocked. Keep the upper-left start and lower-right goal free.

Sixteen 0/1 cells, row-major; 1 is blocked, 0 free. Start and goal must be free.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `blocked` | 16 | 0 to 1 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
0 0 0 0
0 1 1 0
0 1 0 0
0 0 0 0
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
#define N 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Choose unvisited free four-neighbor cells using pheromone and distance-to-goal heuristic.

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
    if(!readValues(blocked, 16, 0, 1)){
        return 0;
    }
    if(blocked[0] || blocked[15]){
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

Route 0,1,2,3,7,11,15 corresponds to three right moves and three down moves; six moves, no blocked cells.

## 8. Exact sample output

```text
Route 0 1 2 3 7 11 15
Distance 6
S***
011*
010*
000G
```

## 9. Understanding the output

Route 0,1,2,3,7,11,15 corresponds to three right moves and three down moves; six moves, no blocked cells.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
0 0 0 0
1 1 1 0
1 1 1 0
1 1 1 0
```

Output:

```text
Route 0 1 2 3 7 11 15
Distance 6
S***
111*
111*
111G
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

A 4×4 grid is flattened to IDs 0–15; start 0, goal 15.

**Q: What is the objective and how are constraints handled?**

Choose unvisited free four-neighbor cells using pheromone and distance-to-goal heuristic.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Route 0,1,2,3,7,11,15 corresponds to three right moves and three down moves; six moves, no blocked cells.

**Q: What is the main limitation?**

Fixed grid; no guarantee that ants discover a feasible path.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Choose unvisited free four-neighbor cells using pheromone and distance-to-goal heuristic.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
