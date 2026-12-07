# PS 50  ·  ACO tourist itinerary — Practical study guide

## 1. Original problem statement
A tourist wants to visit eight tourist attractions in a city, starting and ending at the hotel.
The distances between tourist locations are different.
Develop an ACO-based tourist route recommendation system to minimize the total
travelling distance.
Requirements:
• Represent tourist locations as graph nodes.
• Define a distance matrix.
• Implement pheromone-based route selection.
• Apply pheromone evaporation and deposition.
• Find the shortest visiting sequence.
• Display the optimized tourist itinerary.
Expected output: Shortest tourist route and total distance.

## 2. Understanding the question

Nodes are depot/hotel and customers/attractions; edge cost is ceiling of Euclidean distance.

**What are we trying to achieve?** Construct a tour visiting every other node once, then return to 0; minimize sum of edge costs.

**Model used by the supplied program:** Hotel 0 and eight attractions use a complete distance matrix. Every tour returns to the hotel. Complete geometric graph, no traffic or road restrictions.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: Nodes are depot/hotel and customers/attractions; edge cost is ceiling of Euclidean distance.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Enter depot/hotel coordinates first, then each customer/attraction as an integer (x,y) pair. Distinct sites required.

Nine coordinate pairs, hotel first, then eight attractions.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `coordinates` | 18 | -1000 to 1000 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
0 0
1 4
4 7
6 6
8 7
9 3
8 1
5 2
3 1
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
#define N 9
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Construct a tour visiting every other node once, then return to 0; minimize sum of edge costs.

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
    if(!readValues(coordinates, 18, -1000, 1000)){
        return 0;
    }
    for(int i=0;i < 9;i++){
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

Read the printed route and add ceil(hypot(dx,dy)) for every adjacent pair including final return. The sample distance is 35.

## 8. Exact sample output

```text
Route 0 8 7 6 5 4 3 2 1 0
Distance 35
```

## 9. Understanding the output

Read the printed route and add ceil(hypot(dx,dy)) for every adjacent pair including final return. The sample distance is 35.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
0 0
1 0
2 0
3 0
4 0
5 0
6 0
7 0
8 0
```

Output:

```text
Route 0 1 3 4 5 6 7 8 2 0
Distance 16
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

Nodes are depot/hotel and customers/attractions; edge cost is ceiling of Euclidean distance.

**Q: What is the objective and how are constraints handled?**

Construct a tour visiting every other node once, then return to 0; minimize sum of edge costs.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Read the printed route and add ceil(hypot(dx,dy)) for every adjacent pair including final return. The sample distance is 35.

**Q: What is the main limitation?**

Complete geometric graph, no traffic or road restrictions.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Construct a tour visiting every other node once, then return to 0; minimize sum of edge costs.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
