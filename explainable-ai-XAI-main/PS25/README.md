# PS 25  ·  Exam timetable optimization — Practical study guide

## 1. Original problem statement
A university needs to schedule examinations for 10 subjects across five days with three
available time slots per day.
Some subjects have common students, and therefore they cannot be scheduled
simultaneously. The objective is to minimize examination conflicts and distribute
examinations efficiently.
Develop a Genetic Algorithm for examination timetable optimization.
Requirements:
• Represent each chromosome as a timetable.
• Define a fitness function that penalizes examination conflicts.
• Apply selection, crossover and mutation.
• Ensure that conflicting subjects are not scheduled simultaneously.
• Display the optimized timetable and fitness score.
Expected output: Conflict-free or minimum-conflict examination timetable.

## 2. Understanding the question

Ten genes assign subjects to slots 0–14; day=slot/3.

**What are we trying to achieve?** Loss=100*conflicts+sum(abs(daily_count−2)); displayed fitness=1/(1+loss).

**Model used by the supplied program:** Ten subjects use slots 0–14. Adjacent subject IDs and IDs three apart share students. Minimize conflicts first and uneven counts per day second. Conflicts are penalized rather than prohibited during search.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

The representation is important: Ten genes assign subjects to slots 0–14; day=slot/3.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Upper triangle of the conflict matrix in row order, omitting the diagonal. 1 = shared students, 0 = no conflict.

45 upper-triangle bits for ten subjects; row i contains conflicts with subjects i+1 through 9.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `conflict` | 45 | 0 to 1 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
1 0 1 0 0 0 0 0 0
1 0 1 0 0 0 0 0
1 0 1 0 0 0 0
1 0 1 0 0 0
1 0 1 0 0
1 0 1 0
1 0 1
1 0
1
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
#define D 10
#define LEVELS 15
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Loss=100*conflicts+sum(abs(daily_count−2)); displayed fitness=1/(1+loss).

```c
double score(const int a[], int show) {

    int day[5]={0}, conflicts=0;
    for(int i=0;i < D;i++){
        day[a[i] / 3]++;
        for(int j=0;j < i;j++){
            if((custom ? hasConflict(j, i) : (i - j==1 || i - j==3)) && a[i]==a[j]){
                conflicts++;
            }
        }
        if(show){
            printf("Subject %d day %d slot %d\n", i, a[i] / 3 + 1, a[i] % 3 + 1);
        }
    }
    int loss=100 * conflicts;
    for(int i=0;i < 5;i++){
        loss+=abs(day[i] - 2);
    }
    if(show){
        printf("Conflicts %d fitness %.5f\n", conflicts, 1.0 / (1 + loss));
    }
    return loss;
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

    int day[5]={0}, conflicts=0;
    for(int i=0;i < D;i++){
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
    if(!readValues(conflict, 45, 0, 1)){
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

`readValues()`, `readScenario()`, `unit()`, `pick()`, `hasConflict()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Initial day counts are 1,4,2,2,1, giving imbalance 4 and zero conflicts; fitness=1/5=0.2.

## 8. Exact sample output

```text
Initial
Subject 0 day 2 slot 1
Subject 1 day 5 slot 1
Subject 2 day 3 slot 1
Subject 3 day 2 slot 2
Subject 4 day 4 slot 2
Subject 5 day 2 slot 2
Subject 6 day 4 slot 2
Subject 7 day 2 slot 1
Subject 8 day 1 slot 3
Subject 9 day 3 slot 3
Conflicts 0 fitness 0.20000
Best found
Subject 0 day 1 slot 3
Subject 1 day 2 slot 1
Subject 2 day 5 slot 3
Subject 3 day 4 slot 3
Subject 4 day 5 slot 3
Subject 5 day 3 slot 1
Subject 6 day 1 slot 3
Subject 7 day 4 slot 2
Subject 8 day 2 slot 3
Subject 9 day 3 slot 3
Conflicts 0 fitness 1.00000
```

## 9. Understanding the output

Initial day counts are 1,4,2,2,1, giving imbalance 4 and zero conflicts; fitness=1/5=0.2.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
1 1 1 1 1 1 1 1 1
1 1 1 1 1 1 1 1
1 1 1 1 1 1 1
1 1 1 1 1 1
1 1 1 1 1
1 1 1 1
1 1 1
1 1
1
```

Output:

```text
Initial
Subject 0 day 2 slot 1
Subject 1 day 5 slot 1
Subject 2 day 3 slot 1
Subject 3 day 2 slot 2
Subject 4 day 4 slot 2
Subject 5 day 2 slot 2
Subject 6 day 4 slot 2
Subject 7 day 2 slot 1
Subject 8 day 1 slot 3
Subject 9 day 3 slot 3
Conflicts 3 fitness 0.00328
Best found
Subject 0 day 3 slot 2
Subject 1 day 5 slot 2
Subject 2 day 1 slot 2
Subject 3 day 1 slot 1
Subject 4 day 4 slot 1
Subject 5 day 4 slot 3
Subject 6 day 2 slot 1
Subject 7 day 5 slot 3
Subject 8 day 3 slot 3
Subject 9 day 2 slot 2
Conflicts 0 fitness 1.00000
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

Ten genes assign subjects to slots 0–14; day=slot/3.

**Q: What is the objective and how are constraints handled?**

Loss=100*conflicts+sum(abs(daily_count−2)); displayed fitness=1/(1+loss).

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Initial day counts are 1,4,2,2,1, giving imbalance 4 and zero conflicts; fitness=1/5=0.2.

**Q: What is the main limitation?**

Conflicts are penalized rather than prohibited during search.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Loss=100*conflicts+sum(abs(daily_count−2)); displayed fitness=1/(1+loss).

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
