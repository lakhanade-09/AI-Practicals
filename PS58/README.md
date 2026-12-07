# PS 58  ·  Ant-colony exam timetable — Practical study guide

## 1. Original problem statement
A university needs to schedule examinations for multiple subjects across available
time slots. Some subjects have common students and cannot be conducted
simultaneously.
Develop an ACO-based examination timetable optimization system.
Requirements:
• Represent subjects and available time slots.
• Allow ants to construct candidate timetables.
• Define a fitness function based on examination conflicts.
• Penalize simultaneous examinations for subjects having common students.
• Apply pheromone updating.
• Generate a timetable with minimum conflicts.
Expected output: Optimized examination timetable.

## 2. Understanding the question

Six genes choose one of three exam slots.

**What are we trying to achieve?** Count each shared-student pair once if both subjects share a slot.

**Model used by the supplied program:** Assign six subjects to three slots. Shared students create conflicts for adjacent subject IDs and IDs two apart. Penalize each clash once. No room capacity or day preferences.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

The representation is important: Six genes choose one of three exam slots.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Upper triangle of the conflict matrix in row order, omitting the diagonal. 1 = shared students, 0 = no conflict.

15 upper-triangle conflict bits for six subjects; 1 means shared students.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `conflict` | 15 | 0 to 1 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
1 1 0 0 0
1 1 0 0
1 1 0
1 1
1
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
#define D 6
#define LEVELS 3
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Count each shared-student pair once if both subjects share a slot.

```c
double score(const int a[], int show) {

    int conflicts=0;
    for(int j=0;j < D;j++){
        for(int k=0;k < j;k++){
            if((custom ? hasConflict(k, j) : j - k<=2) && a[j]==a[k]){
                conflicts++;
            }
        }
        if(show){
            printf("Subject %d slot %d\n", j, a[j] + 1);
        }
    }
    if(show){
        printf("Conflicts %d\n", conflicts);
    }
    return conflicts;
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

    int conflicts=0;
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
    if(!readValues(conflict, 15, 0, 1)){
        return 0;
    }
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `tau[j][k]=1;` — All decision values start with equal pheromone; no choice is initially preferred.
- `deposit[j][a[j]]+=1 / (1 + loss);` — Reward the particular decision value selected at each dimension, based on the complete candidate loss.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `choose()`, `hasConflict()`, `score()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Printed slots are 1,3,2,1,3,2. Adjacent IDs and IDs two apart have distinct slots in the sample, so conflicts=0.

## 8. Exact sample output

```text
Subject 0 slot 1
Subject 1 slot 3
Subject 2 slot 2
Subject 3 slot 1
Subject 4 slot 3
Subject 5 slot 2
Conflicts 0
```

## 9. Understanding the output

Printed slots are 1,3,2,1,3,2. Adjacent IDs and IDs two apart have distinct slots in the sample, so conflicts=0.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
20 custom
1 1 1 1 1
1 1 1 1
1 1 1
1 1
1
```

Output:

```text
Subject 0 slot 2
Subject 1 slot 3
Subject 2 slot 1
Subject 3 slot 1
Subject 4 slot 3
Subject 5 slot 2
Conflicts 3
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

Six genes choose one of three exam slots.

**Q: What is the objective and how are constraints handled?**

Count each shared-student pair once if both subjects share a slot.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Printed slots are 1,3,2,1,3,2. Adjacent IDs and IDs two apart have distinct slots in the sample, so conflicts=0.

**Q: What is the main limitation?**

No room capacity or day preferences.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Count each shared-student pair once if both subjects share a slot.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
