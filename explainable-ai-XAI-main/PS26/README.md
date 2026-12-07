# PS 26  ·  Electric fleet delivery — Practical study guide

## 1. Original problem statement
A delivery company operates 10 electric vehicles to deliver packages to 30 customers.
Each vehicle has a limited battery capacity, and the delivery locations have different
energy requirements.
Develop a Genetic Algorithm to minimize the total energy consumption while satisfying
delivery requirements.
Requirements:
• Represent vehicle routes as chromosomes.
• Define fitness based on total energy consumption.
• Include vehicle capacity and battery constraints.
• Apply crossover and mutation.
• Ensure all customers are assigned to vehicles.
• Display the optimized delivery routes and energy consumption.
Expected output: Energy-efficient vehicle allocation and delivery routes.

## 2. Understanding the question

Thirty priority keys are sorted; each consecutive group of three customers belongs to one EV.

**What are we trying to achieve?** Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

**Model used by the supplied program:** Ten depot vehicles have three package slots each. Each customer needs one package plus a location-specific service energy. Sort customer priority keys and give three successive stops to each vehicle. Distance is Manhattan distance; return to depot. Exceeding 85 energy units incurs a penalty. Fixed three customers per vehicle; no charging or time windows.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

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
    if(!readValues(batteryLimit, 10, 1, 2000)){
        return 0;
    }
    if(!readValues(customers, 90, 0, 100)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `loss[a]=score(pop[a], 0);` — Evaluate the current chromosome without printing its details; the resulting loss is used for selection.
- `if(loss[q] < loss[p]){` — The lower-loss contestant wins the first parent tournament.
- `int cut=pick(D);` — Choose the boundary between genes inherited from the first and second parent.
- `if(unit() < .12){` — Each offspring gene independently has a 12% chance of being replaced with a random legal value.
- `memcpy(pop, next, sizeof pop);` — Replace the old population with the new one after all offspring have been constructed.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `rankKeys()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Each printed route has three distinct customer IDs. Add the ten per-vehicle energy values to obtain fleet energy; battery excess is the sum above each vehicle limit.

## 8. Exact sample output

```text
Initial
EV 0: depot 25 14 22 depot | energy 42
EV 1: depot 9 27 8 depot | energy 46
EV 2: depot 13 29 1 depot | energy 32
EV 3: depot 21 4 17 depot | energy 36
EV 4: depot 6 12 16 depot | energy 65
EV 5: depot 3 19 24 depot | energy 49
EV 6: depot 11 10 18 depot | energy 72
EV 7: depot 30 28 7 depot | energy 47
EV 8: depot 5 20 26 depot | energy 48
EV 9: depot 23 2 15 depot | energy 41
Fleet energy 478 battery excess 0
Best found
EV 0: depot 19 15 10 depot | energy 31
EV 1: depot 28 30 16 depot | energy 51
EV 2: depot 26 23 1 depot | energy 37
EV 3: depot 4 27 25 depot | energy 47
EV 4: depot 5 29 8 depot | energy 36
EV 5: depot 17 24 12 depot | energy 32
EV 6: depot 7 9 21 depot | energy 43
EV 7: depot 13 2 6 depot | energy 42
EV 8: depot 20 3 14 depot | energy 45
EV 9: depot 22 11 18 depot | energy 48
Fleet energy 412 battery excess 0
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
EV 0: depot 25 14 22 depot | energy 7
EV 1: depot 9 27 8 depot | energy 7
EV 2: depot 13 29 1 depot | energy 7
EV 3: depot 21 4 17 depot | energy 7
EV 4: depot 6 12 16 depot | energy 7
EV 5: depot 3 19 24 depot | energy 7
EV 6: depot 11 10 18 depot | energy 7
EV 7: depot 30 28 7 depot | energy 7
EV 8: depot 5 20 26 depot | energy 7
EV 9: depot 23 2 15 depot | energy 7
Fleet energy 70 battery excess 0
Best found
EV 0: depot 25 14 22 depot | energy 7
EV 1: depot 9 27 8 depot | energy 7
EV 2: depot 13 29 1 depot | energy 7
EV 3: depot 21 4 17 depot | energy 7
EV 4: depot 6 12 16 depot | energy 7
EV 5: depot 3 19 24 depot | energy 7
EV 6: depot 11 10 18 depot | energy 7
EV 7: depot 30 28 7 depot | energy 7
EV 8: depot 5 20 26 depot | energy 7
EV 9: depot 23 2 15 depot | energy 7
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

O((G+1)*P*(D+F)) time, where F is one score evaluation cost; O(P*D) optimizer storage plus scenario/evaluation arrays.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Thirty priority keys are sorted; each consecutive group of three customers belongs to one EV.

**Q: What is the objective and how are constraints handled?**

Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Each printed route has three distinct customer IDs. Add the ten per-vehicle energy values to obtain fleet energy; battery excess is the sum above each vehicle limit.

**Q: What is the main limitation?**

Fixed three customers per vehicle; no charging or time windows.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Energy is Manhattan travel plus customer service energy and return to depot; loss=energy+1000000*battery excess.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
