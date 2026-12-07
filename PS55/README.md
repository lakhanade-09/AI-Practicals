# PS 55  ·  Feature selection — Practical study guide

## 1. Original problem statement
A machine learning dataset contains 20 features. Some features are irrelevant or
redundant and increase the complexity of the classification model.
Develop an ACO-based feature selection system to identify an optimal subset of
features.
Requirements:
• Represent features as nodes in a feature selection process.
• Allow each ant to construct a candidate feature subset.
• Define fitness using classification accuracy and number of selected features.
• Update pheromone values based on solution quality.
•  Identify the best feature subset.
•  Compare classification performance using all features and selected features.
Expected output: Optimal feature subset and classification accuracy.

## 2. Understanding the question

Twenty binary choices select features; 1-nearest-neighbor uses selected dimensions.

**What are we trying to achieve?** Loss=12−correct validation predictions+0.02*selected count; empty mask costs 99.

**Model used by the supplied program:** Use 20 binary decisions and 1-nearest-neighbor classification. The editable toy data have one informative feature and 19 nuisance features. Score on held-out rows and penalize each selected feature. This is validation accuracy on a teaching dataset. Toy dataset and reused validation set; no independent test accuracy claim.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: Twenty binary choices select features; 1-nearest-neighbor uses selected dimensions.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. 36 labeled rows. Each row contains 20 integer features (0–100) and a label (0 or 1). Rows 1–24 train the classifier; rows 25–36 validate it.

36 rows, each 20 feature values and one binary class label. First 24 train, last 12 validate.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `rows` | 756 | 0 to 100 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
0 3 5 0 1 4 0 6 4 3 6 0 3 1 3 5 6 5 4 7 0
1 1 1 6 4 2 0 0 6 3 5 2 3 0 3 6 7 1 4 5 1
0 3 2 3 7 4 3 1 7 6 7 5 7 2 2 6 2 3 4 3 0
1 1 7 4 5 3 3 5 2 6 5 5 6 7 2 1 1 4 7 6 1
0 7 3 0 1 0 0 2 5 3 6 1 0 4 2 7 1 6 4 3 0
1 7 5 1 5 4 3 0 5 6 2 7 5 6 7 2 0 6 7 6 1
0 4 3 2 6 2 3 7 5 6 0 7 6 6 6 7 0 4 7 6 0
1 2 3 4 1 6 2 0 2 4 6 7 0 0 4 2 1 6 3 5 1
0 7 7 7 4 0 3 4 1 5 0 0 1 0 0 1 6 0 2 5 0
1 3 3 6 2 6 2 1 0 4 0 0 2 2 2 5 5 4 2 6 1
0 7 6 4 0 0 5 0 4 7 7 0 5 4 6 3 2 0 5 4 0
1 5 7 0 3 3 1 4 1 2 3 0 1 7 2 7 7 4 6 6 1
0 4 7 1 6 4 0 7 3 1 0 3 2 0 7 2 0 4 7 2 0
1 0 0 2 7 7 2 5 4 3 7 5 0 5 4 6 7 1 5 4 1
0 2 4 2 7 1 0 7 7 5 1 4 7 7 2 5 0 3 0 7 0
1 0 6 3 0 6 6 7 0 2 0 6 3 4 1 3 3 6 7 6 1
0 4 4 5 2 2 2 3 4 2 0 5 0 3 4 5 1 7 7 6 0
1 7 6 6 5 6 3 5 6 0 6 2 5 6 7 1 2 3 3 1 1
0 7 5 6 3 5 1 6 5 6 6 2 7 0 0 5 0 0 4 0 0
1 0 6 7 4 0 2 6 7 3 2 4 0 4 0 2 4 0 0 0 1
0 2 2 1 5 2 7 2 1 3 4 0 5 2 4 5 0 6 6 1 0
1 4 7 7 3 4 4 3 0 0 6 7 2 3 2 0 5 0 3 0 1
0 0 3 2 2 7 2 5 0 4 4 6 7 2 3 7 2 0 3 5 0
1 1 1 3 1 5 2 1 0 1 0 6 0 4 1 1 6 5 5 5 1
0 3 6 5 7 7 4 3 3 5 1 0 4 3 2 3 1 3 0 4 0
1 3 4 0 3 5 0 2 2 7 6 0 3 2 0 7 2 0 3 4 1
0 7 4 2 3 0 7 7 1 1 2 3 5 6 2 2 5 6 2 0 0
1 4 5 2 1 0 4 5 3 6 1 5 2 5 7 2 3 0 0 0 1
0 6 5 7 5 3 4 2 6 1 6 5 0 2 2 1 0 6 7 2 0
1 2 4 5 4 2 3 4 6 6 5 2 4 0 2 7 1 5 4 3 1
0 0 5 3 1 6 0 7 0 4 0 1 7 1 2 4 1 4 4 5 0
1 5 3 0 3 4 4 6 3 1 7 6 5 4 3 0 6 1 1 4 1
0 3 3 3 1 5 5 1 7 4 5 6 4 1 1 2 1 1 4 7 0
1 6 4 0 1 1 6 1 1 4 2 7 0 4 0 0 7 1 7 3 1
0 4 5 2 7 5 1 3 3 6 1 6 6 4 2 5 6 3 7 3 0
1 0 6 7 4 7 0 5 5 2 4 5 7 5 4 2 3 3 5 1 1
```

## 5. Step-by-step solution

1. Read iteration count and scenario.
2. Initialize all pheromone values to 1.
3. For each iteration, clear deposits and construct 24 candidates.
4. For each decision dimension, sample an allowed value proportionally to its pheromone; this implementation uses no separate heuristic factor.
5. Evaluate completed candidates and retain the smallest loss/cost.
6. Deposit 1/(1+loss) on selected choices or edges; update tau=0.8*tau+deposit+0.0001.
7. Repeat and print the best candidate; incomplete edge-based candidates do not receive deposits.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define D 20
#define LEVELS 2
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=12−correct validation predictions+0.02*selected count; empty mask costs 99.

```c
double score(const int a[], int show) {

    int n=0, all[D];
    for(int j=0;j < D;j++){
        n+=a[j];
        all[j]=1;
    }
    int hits=correct(a);
    if(show){
        printf("Mask ");
        for(int j=0;j < D;j++){
            printf("%d", a[j]);
        }
        printf(" | features %d | validation %.1f%% | all features %.1f%%\n", n,
               100.0 * hits / 12, 100.0 * correct(all) / 12);
    }
    return n ? 12 - hits + .02 * n : 99;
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

    int n=0, all[D];
    for(int j=0;j < D;j++){
```

The score function converts a candidate into the scenario-specific loss described above. The show flag enables console reporting.

### Best-so-far tracking

```c
            if(loss < record){
                record=loss;
                memcpy(best, a, sizeof best);
            }
```

A strict improvement replaces the recorded solution; equal scores keep the earlier candidate.

### Pheromone update

```c
                tau[j][k]=.8 * tau[j][k] + deposit[j][k] + .0001;
            }
        }
    }
```

Old trail strength is reduced to 80%, deposits are added, and a small positive floor increment maintains exploration.

### Input bounds

```c
    if(!readValues(rows, 756, 0, 100)){
        return 0;
    }
    for(int r=0;r < 36;r++){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `tau[j][k]=1;` — All decision values start with equal pheromone; no choice is initially preferred.
- `deposit[j][a[j]]+=1 / (1 + loss);` — Reward the particular decision value selected at each dimension, based on the complete candidate loss.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `choose()`, `feature()`, `correct()`, `score()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Rows 0–23 train, 24–35 validate. A reported 91.7% means 11 of 12 correct; 66.7% means 8 of 12. Count ones in the printed mask.

## 8. Exact sample output

```text
Mask 10001101010100001100 | features 8 | validation 91.7% | all features 66.7%
```

## 9. Understanding the output

Rows 0–23 train, 24–35 validate. A reported 91.7% means 11 of 12 correct; 66.7% means 8 of 12. Count ones in the printed mask.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0 0
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
```

Output:

```text
Mask 11001001000000000001 | features 5 | validation 100.0% | all features 100.0%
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

Twenty binary choices select features; 1-nearest-neighbor uses selected dimensions.

**Q: What is the objective and how are constraints handled?**

Loss=12−correct validation predictions+0.02*selected count; empty mask costs 99.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Rows 0–23 train, 24–35 validate. A reported 91.7% means 11 of 12 correct; 66.7% means 8 of 12. Count ones in the printed mask.

**Q: What is the main limitation?**

Toy dataset and reused validation set; no independent test accuracy claim.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Loss=12−correct validation predictions+0.02*selected count; empty mask costs 99.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
