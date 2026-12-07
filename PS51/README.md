# PS 51  ·  ACO production sequence — Practical study guide

## 1. Original problem statement
A manufacturing company has five machines and ten production jobs. Each job
requires processing on specific machines, and the objective is to minimize the total
production time.
Develop an ACO-based scheduling system to identify an efficient sequence of jobs.
Requirements:
• Represent jobs as nodes.
• Define processing times and job dependencies.
• Initialize pheromone values.
• Define heuristic information based on processing time.
• Implement ant-based job sequence construction.
• Apply pheromone updating.
• Identify the sequence with minimum completion time.
Expected output: Optimized job sequence and minimum production time.

## 2. Understanding the question

Ten jobs each have predecessor and two machine-duration pairs.

**What are we trying to achieve?** Select only unscheduled jobs whose predecessor is scheduled. Heuristic=1/first-operation duration. Start each operation at max(machine ready, previous operation or predecessor finish).

**Model used by the supplied program:** Ten jobs visit two of five machines in a prescribed sequence. Jobs 3–9 also require the job three IDs earlier. Pheromone learns job order; decode each order into earliest machine start and finish times. Append-only machine schedule; best makespan found is not proof of global optimum.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: Ten jobs each have predecessor and two machine-duration pairs.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Ten job records. Each has predecessor ID (−1 for none), then two machine/duration pairs. IDs are zero-based; durations 1–100.

Ten rows: predecessor, machine1,duration1,machine2,duration2. Row 0 is -1 0 1 1 2: no predecessor, M0 for 1 then M1 for 2.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `jobs` | 50 | -1 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
-1 0 1 1 2
-1 1 2 2 3
-1 2 3 3 4
0 3 4 4 1
1 4 1 0 2
2 0 2 1 3
3 1 3 2 4
4 2 4 3 1
5 3 1 4 2
6 4 2 0 3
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

Select only unscheduled jobs whose predecessor is scheduled. Heuristic=1/first-operation duration. Start each operation at max(machine ready, previous operation or predecessor finish).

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

### Dependency scheduling

```c
                    if(finish < ready[m]){
                        finish=ready[m];
                    }
                    finish+=d;
```

Wait until the selected machine is available before adding processing duration.

### Input bounds

```c
    if(!readValues(jobs, 50, -1, 100)){
        return 0;
    }
    for(int j=0;j < 10;j++){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `seen[v]=1;` — Mark the vertex before adding it to the queue, preventing duplicate enqueues.
- `tau[u][v]=1;` — All edge trails start equally strong; initially the heuristic determines relative desirability.
- `weight[src * N + v]=tau[src][v] * eta * eta;` — Flatten the source/destination pair into a roulette-wheel index; illegal transitions retain weight zero.
- `int e=choose(weight, (N + 1) * N);` — Sample an edge proportionally to its positive weight. A negative result means no feasible move remains.
- `deposit[from[k]][to[k]]+=1.0 / (1 + total);` — Reward each edge used by a completed candidate; lower total cost gives a larger deposit.
- `jobEnd[v]=finish;` — Store the job completion time so dependent jobs can wait for it.
- `ready[m]=finish;` — Reserve the machine until this operation completes.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `choose()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Printed order is 0,1,4,3,2,6,5,8,9,7. Job 0 runs M0 [0,1), M1 [1,3). Job 1 starts M1 at 3, then M2 at 5. Continue using ready and jobEnd arrays.

| Job | Predecessor | Operation | Machine | Start | Finish |
|---|---:|---:|---:|---:|---:|
| 0 | -1 | 1 | 0 | 0 | 1 |
| 0 | -1 | 2 | 1 | 1 | 3 |
| 1 | -1 | 1 | 1 | 3 | 5 |
| 1 | -1 | 2 | 2 | 5 | 8 |
| 4 | 1 | 1 | 4 | 8 | 9 |
| 4 | 1 | 2 | 0 | 9 | 11 |
| 3 | 0 | 1 | 3 | 3 | 7 |
| 3 | 0 | 2 | 4 | 9 | 10 |
| 2 | -1 | 1 | 2 | 8 | 11 |
| 2 | -1 | 2 | 3 | 11 | 15 |
| 6 | 3 | 1 | 1 | 10 | 13 |
| 6 | 3 | 2 | 2 | 13 | 17 |
| 5 | 2 | 1 | 0 | 15 | 17 |
| 5 | 2 | 2 | 1 | 17 | 20 |
| 8 | 5 | 1 | 3 | 20 | 21 |
| 8 | 5 | 2 | 4 | 21 | 23 |
| 9 | 6 | 1 | 4 | 23 | 25 |
| 9 | 6 | 2 | 0 | 25 | 28 |
| 7 | 4 | 1 | 2 | 17 | 21 |
| 7 | 4 | 2 | 3 | 21 | 22 |

Maximum job finish = 28. This schedule is reconstructed from the printed order; the program itself prints only order and makespan.

## 8. Exact sample output

```text
Job order 0 1 4 3 2 6 5 8 9 7
Makespan 28
```

## 9. Understanding the output

Printed order is 0,1,4,3,2,6,5,8,9,7. Job 0 runs M0 [0,1), M1 [1,3). Job 1 starts M1 at 3, then M2 at 5. Continue using ready and jobEnd arrays.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
-1 0 1 1 1
```

Output:

```text
Job order 2 8 4 3 7 1 6 0 5 9
Makespan 11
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

Ten jobs each have predecessor and two machine-duration pairs.

**Q: What is the objective and how are constraints handled?**

Select only unscheduled jobs whose predecessor is scheduled. Heuristic=1/first-operation duration. Start each operation at max(machine ready, previous operation or predecessor finish).

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Printed order is 0,1,4,3,2,6,5,8,9,7. Job 0 runs M0 [0,1), M1 [1,3). Job 1 starts M1 at 3, then M2 at 5. Continue using ready and jobEnd arrays.

**Q: What is the main limitation?**

Append-only machine schedule; best makespan found is not proof of global optimum.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Select only unscheduled jobs whose predecessor is scheduled. Heuristic=1/first-operation duration. Start each operation at max(machine ready, previous operation or predecessor finish).

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
