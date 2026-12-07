# PS 43  ·  Neural network hyperparameters — Practical study guide

## 1. Original problem statement
A researcher wants to improve the classification accuracy of a neural network by
optimizing its hyperparameters.
The parameters include learning rate, number of hidden neurons, batch size and
number of hidden layers.
Develop a PSO-based hyperparameter optimization system.
Requirements:
• Represent each particle as a hyperparameter combination.
• Define fitness using validation accuracy or validation loss.
• Initialize particle positions and velocities.
• Update pBest and gBest.
• Evaluate different hyperparameter combinations.
• Compare the model performance before and after optimization.
Expected output: Optimized hyperparameter combination and corresponding
classification performance.

## 2. Understanding the question

Four genes decode learning rate=.04*(1+gene0), layers=1+gene1%2, width=2+gene2, batch=2^gene3.

**What are we trying to achieve?** Train/evaluate a small neural network for each candidate; minimize validation error.

**Model used by the supplied program:** Each candidate trains its own small neural network with minibatch gradient descent. The fixed train and validation splits, initialization and epochs make comparisons reproducible. Four genes select learning rate, hidden-layer count, width and batch size. Tiny teaching dataset; not a production neural-network benchmark.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Four genes decode learning rate=.04*(1+gene0), layers=1+gene1%2, width=2+gene2, batch=2^gene3.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Supply 36 rows of integer x, y and binary label. Coordinates −100 to 100 are divided by 100. First 24 rows train; final 12 validate.

36 rows, each two input values and a binary target. Input coordinates are scaled by the network code.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `samples` | 108 | -100 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
-100 -100 0
-12 22 1
75 -67 1
-50 56 0
38 -33 1
-88 89 0
0 0 0
88 -89 1
-38 33 0
50 -56 1
-75 67 0
12 -22 0
100 100 1
-25 11 0
62 -78 1
-62 44 0
25 -44 0
-100 78 0
-12 -11 0
75 -100 1
-50 22 0
38 -67 0
-88 56 0
0 -33 0
88 89 1
-38 0 0
50 -89 0
-75 33 0
12 -56 0
100 67 1
-25 -22 0
62 100 1
-62 11 0
25 -78 0
-100 44 0
-12 -44 0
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
#define D 4
#define LEVELS 4
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Train/evaluate a small neural network for each candidate; minimize validation error.

```c
double score(const int a[], int show) {

    double lr=.04 * (1 + a[0]);
    int layers=1 + a[1] % 2, width=2 + a[2], batch=1 << a[3];
    double error=validate(lr, layers, width, batch);
    if(show){
        printf("LR %.2f | layers %d | neurons %d | batch %d | validation %.1f%%\n", lr, layers,
               width, batch, 100 * (12 - floor(error)) / 12);
    }
    return error;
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

    double lr=.04 * (1 + a[0]);
    int layers=1 + a[1] % 2, width=2 + a[2], batch=1 << a[3];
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
    if(!readValues(samples, 108, -100, 100)){
        return 0;
    }
    for(int r=0;r < 36;r++){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `gene[j]=(int)floor(x[a][j] + .5);` — Round the continuous particle coordinate to the nearest integer for the discrete scenario decoder.
- `if(loss < best[a]){` — Update the personal best only when this particle improves its previous record.
- `memcpy(global, x[a], sizeof global);` — Save the position of the best particle found by the entire swarm.
- `x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));` — Clamp the new particle coordinate to its legal range so rounding cannot create an invalid gene.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `validate()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

For LR 0.08, layers 2, neurons 4, batch 4, encoded genes can be 1,1,2,2. Validation 75% means 9/12 correct.

## 8. Exact sample output

```text
Initial
LR 0.08 | layers 2 | neurons 4 | batch 4 | validation 75.0%
Best found
LR 0.16 | layers 2 | neurons 5 | batch 1 | validation 100.0%
```

## 9. Understanding the output

For LR 0.08, layers 2, neurons 4, batch 4, encoded genes can be 1,1,2,2. Validation 75% means 9/12 correct.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
0 0 0
100 0 1
```

Output:

```text
Initial
LR 0.08 | layers 2 | neurons 4 | batch 4 | validation 100.0%
Best found
LR 0.16 | layers 2 | neurons 5 | batch 1 | validation 100.0%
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

Four genes decode learning rate=.04*(1+gene0), layers=1+gene1%2, width=2+gene2, batch=2^gene3.

**Q: What is the objective and how are constraints handled?**

Train/evaluate a small neural network for each candidate; minimize validation error.

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

For LR 0.08, layers 2, neurons 4, batch 4, encoded genes can be 1,1,2,2. Validation 75% means 9/12 correct.

**Q: What is the main limitation?**

Tiny teaching dataset; not a production neural-network benchmark.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Train/evaluate a small neural network for each candidate; minimize validation error.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
