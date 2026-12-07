# PS 36  ·  Electric fleet delivery — Practical study guide

## 1. Original problem statement
A logistics company operates 10 electric vehicles to deliver packages to 30 customers.
Each vehicle has a limited battery capacity, and different routes consume different
amounts of energy.
Develop a PSO-based optimization system to minimize the total energy consumption of
the delivery fleet.
Requirements:
• Represent each particle as a candidate delivery solution.
• Define a fitness function based on total energy consumption.
• Consider vehicle battery capacity and delivery constraints.
• Implement pBest and gBest updates.
• Identify the optimal delivery solution.
• Compare energy consumption before and after optimization.
Expected output: Energy-efficient delivery solution and total energy consumption.

## 2. Understanding the question

Thirty priority keys are sorted; each consecutive group of three customers belongs to one EV.

**What are we trying to achieve?** Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

**Model used by the supplied program:** Ten depot vehicles have three package slots each. Each customer needs one package plus a location-specific service energy. Sort customer priority keys and give three successive stops to each vehicle. Distance is Manhattan distance; return to depot. Exceeding 85 energy units incurs a penalty. Fixed three customers per vehicle; no charging or time windows.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Thirty priority keys are sorted; each consecutive group of three customers belongs to one EV.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Battery capacity for each of the ten vans, followed by 30 customer triples (x, y, service energy). The depot is (0,0); one package per stop and three per vehicle.

Ten battery limits, then 30 records x,y,service energy; customer IDs printed as 1–30.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `batteryLimit` | 10 | 1 to 2000 |
| `customers` | 90 | 0 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
85 85 85 85 85 85 85 85 85 85
1 1 1
8 6 2
3 11 3
10 5 1
5 10 2
12 4 3
7 9 1
2 3 2
9 8 3
4 2 1
11 7 2
6 1 3
1 6 1
8 11 2
3 5 3
10 10 1
5 4 2
12 9 3
7 3 1
2 8 2
9 2 3
4 7 1
11 1 2
6 6 3
1 11 1
8 5 2
3 10 3
10 4 1
5 9 2
12 3 3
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
#define D 30
#define LEVELS 101
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

```c
double score(const int a[], int show) {

    int order[D];
    rankKeys(a, order);
    int total=0, excess=0;
    for(int car=0;car < 10;car++){
        int x=0, y=0, e=0;
        if(show){
            printf("EV %d: depot", car);
        }
        for(int s=0;s < 3;s++){
            int k=order[3 * car + s], nx=custom ? customers[3 * k] : 1 + (k * 7) % 12,
                ny=custom ? customers[3 * k + 1] : 1 + (k * 5) % 11;
            e+=abs(nx - x) + abs(ny - y) + (custom ? customers[3 * k + 2] : 1 + k % 3);
            x=nx;
            y=ny;
            if(show){
                printf(" %d", k + 1);
            }
        }
        e+=x + y;
        total+=e;
        int limit=custom ? batteryLimit[car] : 85;
        if(e > limit){
            excess+=e - limit;
        }
        if(show){
            printf(" depot | energy %d\n", e);
        }
    }
    if(show){
        printf("Fleet energy %d battery excess %d\n", total, excess);
    }
    if(show && excess){
        puts("Battery constraint violated: infeasible candidate");
    }
    return total + 1000000.0 * excess;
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

    int order[D];
    rankKeys(a, order);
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
    if(!readValues(batteryLimit, 10, 1, 2000)){
        return 0;
    }
    if(!readValues(customers, 90, 0, 100)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `gene[j]=(int)floor(x[a][j] + .5);` — Round the continuous particle coordinate to the nearest integer for the discrete scenario decoder.
- `if(loss < best[a]){` — Update the personal best only when this particle improves its previous record.
- `memcpy(global, x[a], sizeof global);` — Save the position of the best particle found by the entire swarm.
- `x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));` — Clamp the new particle coordinate to its legal range so rounding cannot create an invalid gene.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `rankKeys()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Each printed route has three distinct customer IDs. Add the ten per-vehicle energy values to obtain fleet energy; battery excess is the sum above each vehicle limit.

## 8. Exact sample output

```text
Initial
EV 0: depot 13 22 5 depot | energy 34
EV 1: depot 14 19 7 depot | energy 54
EV 2: depot 15 30 1 depot | energy 41
EV 3: depot 20 11 9 depot | energy 47
EV 4: depot 16 23 25 depot | energy 66
EV 5: depot 26 2 10 depot | energy 33
EV 6: depot 6 28 4 depot | energy 39
EV 7: depot 21 3 17 depot | energy 52
EV 8: depot 18 27 12 depot | energy 59
EV 9: depot 29 24 8 depot | energy 37
Fleet energy 462 battery excess 0
Best found
EV 0: depot 13 20 12 depot | energy 34
EV 1: depot 8 5 27 depot | energy 37
EV 2: depot 18 9 2 depot | energy 50
EV 3: depot 15 7 3 depot | energy 43
EV 4: depot 14 16 1 depot | energy 46
EV 5: depot 23 28 21 depot | energy 36
EV 6: depot 22 24 25 depot | energy 41
EV 7: depot 29 19 10 depot | energy 36
EV 8: depot 30 6 17 depot | energy 40
EV 9: depot 4 11 26 depot | energy 41
Fleet energy 404 battery excess 0
```

## 9. Understanding the output

Each printed route has three distinct customer IDs. Add the ten per-vehicle energy values to obtain fleet energy; battery excess is the sum above each vehicle limit.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
100 100 100 100 100 100 100 100 100 100
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
1 1 1
```

Output:

```text
Initial
EV 0: depot 13 22 5 depot | energy 7
EV 1: depot 14 19 7 depot | energy 7
EV 2: depot 15 30 1 depot | energy 7
EV 3: depot 20 11 9 depot | energy 7
EV 4: depot 16 23 25 depot | energy 7
EV 5: depot 26 2 10 depot | energy 7
EV 6: depot 6 28 4 depot | energy 7
EV 7: depot 21 3 17 depot | energy 7
EV 8: depot 18 27 12 depot | energy 7
EV 9: depot 29 24 8 depot | energy 7
Fleet energy 70 battery excess 0
Best found
EV 0: depot 13 22 5 depot | energy 7
EV 1: depot 14 19 7 depot | energy 7
EV 2: depot 15 30 1 depot | energy 7
EV 3: depot 20 11 9 depot | energy 7
EV 4: depot 16 23 25 depot | energy 7
EV 5: depot 26 2 10 depot | energy 7
EV 6: depot 6 28 4 depot | energy 7
EV 7: depot 21 3 17 depot | energy 7
EV 8: depot 18 27 12 depot | energy 7
EV 9: depot 29 24 8 depot | energy 7
Fleet energy 70 battery excess 0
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

Thirty priority keys are sorted; each consecutive group of three customers belongs to one EV.

**Q: What is the objective and how are constraints handled?**

Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

Each printed route has three distinct customer IDs. Add the ten per-vehicle energy values to obtain fleet energy; battery excess is the sum above each vehicle limit.

**Q: What is the main limitation?**

Fixed three customers per vehicle; no charging or time windows.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
