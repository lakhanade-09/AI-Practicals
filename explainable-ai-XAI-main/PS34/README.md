# PS 34  ·  Wireless sensor placement — Practical study guide

## 1. Original problem statement
A wireless sensor network must cover a geographical area using a limited number of
sensor nodes. Each sensor has a specified communication and sensing range.
Develop a Genetic Algorithm to identify suitable sensor positions that maximize
coverage while minimizing the number of sensors.
Requirements:
• Represent sensor positions as chromosomes.
• Define fitness using coverage percentage and number of sensors.
• Avoid unnecessary overlap between sensor coverage regions.
• Apply selection, crossover and mutation.
• Display the optimized sensor positions.
Expected output: Optimized sensor placement and coverage percentage.

## 2. Understanding the question

Nine binary genes select sensor sites on a 3×3 lattice at coordinates 1,4,7.

**What are we trying to achieve?** Loss=81−covered+0.4*sensor count+0.03*overlap+100*disconnected sensors.

**Model used by the supplied program:** Select from nine candidate sites on a 9 × 9 grid. Sensing radius is 3, communication radius is 5. Require all active sites to connect to the first active site. Reward covered cells, penalize redundant coverage and active sensor count. Discrete sites and sampled coverage, not continuous area.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

The representation is important: Nine binary genes select sensor sites on a 3×3 lattice at coordinates 1,4,7.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Sensing radius followed by communication radius, both in grid units.

Two radii: sensing and communication. Sensing determines covered points; communication determines connectivity.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `radii` | 2 | 1 to 20 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
3 5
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
#define D 9
#define LEVELS 2
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=81−covered+0.4*sensor count+0.03*overlap+100*disconnected sensors.

```c
double score(const int a[], int show) {

    int n=0, covered=0, overlap=0, link[D]={0};
    for(int j=0;j < D;j++){
        if(a[j]){
            if(!n){
                link[j]=1;
            }
            n++;
        }
    }
    for(int k=0;k < D;k++){
        for(int i=0;i < D;i++){
            if(link[i]){
                for(int j=0;j < D;j++){
                    if(a[j] && hypot(3 * (i % 3 - j % 3), 3 * (i / 3 - j / 3)) <=
                                   (custom ? radii[1] : 5)){
                        link[j]=1;
                    }
                }
            }
        }
    }
    int disconnected=0;
    for(int j=0;j < D;j++){
        if(a[j] && !link[j]){
            disconnected++;
        }
    }
    for(int x=0;x < 9;x++){
        for(int y=0;y < 9;y++){
            int count=0;
            for(int j=0;j < D;j++){
                if(a[j] && hypot(x - (1 + 3 * (j % 3)), y - (1 + 3 * (j / 3))) <=
                               (custom ? radii[0] : 3)){
                    count++;
                }
            }
            covered+=count > 0;
            if(count > 1){
                overlap+=count - 1;
            }
        }
    }
    if(show){
        printf("Sites");
        for(int j=0;j < D;j++){
            if(a[j]){
                printf(" (%d,%d)", 1 + 3 * (j % 3), 1 + 3 * (j / 3));
            }
        }
        printf(" | coverage %.1f%% | sensors %d\n", 100.0 * covered / 81, n);
    }
    return 81 - covered + .4 * n + .03 * overlap + 100 * disconnected;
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

    int n=0, covered=0, overlap=0, link[D]={0};
    for(int j=0;j < D;j++){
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
    if(!readValues(radii, 2, 1, 20)){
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

For each of 81 grid points, test Euclidean distance to selected sensors. Count coverage once and extra overlapping sensors separately.

## 8. Exact sample output

```text
Initial
Sites (4,1) (4,4) (1,7) | coverage 64.2% | sensors 3
Best found
Sites (1,1) (4,1) (7,1) (1,4) (7,4) (1,7) (4,7) (7,7) | coverage 100.0% | sensors 8
```

## 9. Understanding the output

For each of 81 grid points, test Euclidean distance to selected sensors. Count coverage once and extra overlapping sensors separately.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
15 15
```

Output:

```text
Initial
Sites (4,1) (4,4) (1,7) | coverage 100.0% | sensors 3
Best found
Sites (4,4) | coverage 100.0% | sensors 1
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

Nine binary genes select sensor sites on a 3×3 lattice at coordinates 1,4,7.

**Q: What is the objective and how are constraints handled?**

Loss=81−covered+0.4*sensor count+0.03*overlap+100*disconnected sensors.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

For each of 81 grid points, test Euclidean distance to selected sensors. Count coverage once and extra overlapping sensors separately.

**Q: What is the main limitation?**

Discrete sites and sampled coverage, not continuous area.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Loss=81−covered+0.4*sensor count+0.03*overlap+100*disconnected sensors.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
