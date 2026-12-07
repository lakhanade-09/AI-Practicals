# PS 57  ·  Tower placement — Practical study guide

## 1. Original problem statement
A telecom company wants to install communication towers in a city to provide
maximum geographical coverage at minimum installation cost.
Develop an ACO-based tower placement system.
Requirements:
• Represent possible tower locations as nodes.
• Define coverage areas and installation costs.
• Define fitness based on coverage and cost.
• Apply pheromone-based solution construction.
• Update pheromone values based on solution quality.
• Identify suitable tower locations.
Expected output: Optimized tower placement and coverage percentage.

## 2. Understanding the question

Eight binary choices select tower sites at corridor positions 1,3,...,15.

**What are we trying to achieve?** Loss=20*(20−covered cells)+installation cost.

**Model used by the supplied program:** Choose among eight sites along a 20-cell corridor. Each tower covers cells within three positions of its site. Costs vary by site. A missed cell costs 20 score units, so savings can break coverage ties. One-dimensional corridor, not a real city coverage map.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: Eight binary choices select tower sites at corridor positions 1,3,...,15.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Eight tower installation costs in site order, then a common coverage radius in corridor cells.

Eight site costs followed by radius 3. Costs correspond to positions 1,3,5,7,9,11,13,15.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `siteCost` | 8 | 1 to 100 |
| `radius` | 1 | 1 to 20 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
2 3 4 5 2 3 4 5
3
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
#define D 8
#define LEVELS 2
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=20*(20−covered cells)+installation cost.

```c
double score(const int a[], int show) {

    int covered=0, cost=0;
    for(int j=0;j < D;j++){
        if(a[j]){
            cost+=custom ? siteCost[j] : 2 + j % 4;
        }
    }
    for(int t=0;t < 20;t++){
        for(int j=0;j < D;j++){
            if(a[j] && abs(t - (1 + j * 2))<=(custom ? radius[0] : 3)){
                covered++;
                break;
            }
        }
    }
    if(show){
        printf("Tower sites");
        for(int j=0;j < D;j++){
            if(a[j]){
                printf(" %d", 1 + j * 2);
            }
        }
        printf(" | cost %d coverage %.1f%%\n", cost, covered * 5.0);
    }
    return 20 * (20 - covered) + cost;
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

    int covered=0, cost=0;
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
    if(!readValues(siteCost, 8, 1, 100)){
        return 0;
    }
    if(!readValues(radius, 1, 1, 20)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `tau[j][k]=1;` — All decision values start with equal pheromone; no choice is initially preferred.
- `deposit[j][a[j]]+=1 / (1 + loss);` — Reward the particular decision value selected at each dimension, based on the complete candidate loss.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `choose()`, `score()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Sites 3,9,15 with radius 3 cover cells 0–18, leaving cell 19 uncovered. Coverage=19/20=95%; costs 3+2+5=10.

## 8. Exact sample output

```text
Tower sites 3 9 15 | cost 10 coverage 95.0%
```

## 9. Understanding the output

Sites 3,9,15 with radius 3 cover cells 0–18, leaving cell 19 uncovered. Coverage=19/20=95%; costs 3+2+5=10.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
1 1 1 1 1 1 1 1
20
```

Output:

```text
Tower sites 1 | cost 1 coverage 100.0%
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

Eight binary choices select tower sites at corridor positions 1,3,...,15.

**Q: What is the objective and how are constraints handled?**

Loss=20*(20−covered cells)+installation cost.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Sites 3,9,15 with radius 3 cover cells 0–18, leaving cell 19 uncovered. Coverage=19/20=95%; costs 3+2+5=10.

**Q: What is the main limitation?**

One-dimensional corridor, not a real city coverage map.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Loss=20*(20−covered cells)+installation cost.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
