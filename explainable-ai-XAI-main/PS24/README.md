# PS 24  ·  Employee-task matching — Practical study guide

## 1. Original problem statement
An IT company has 8 employees and 8 software development tasks. Each employee
has a different skill level, and each task has a specific skill requirement. The company
wants to assign one task to each employee such that the overall productivity is
maximized.
Develop a Genetic Algorithm to find the optimal employee-task assignment.
Requirements:
• Represent each chromosome as an employee-task assignment.
• Define a fitness function based on employee-task compatibility.
• Apply selection, crossover and mutation.
• Ensure that every task is assigned to exactly one employee.
• Identify the assignment with maximum productivity.
Expected output: Optimal employee-task allocation and total productivity score.

## 2. Understanding the question

A permutation assigns one distinct task to each employee.

**What are we trying to achieve?** Productivity=sum(10−abs(skill−requirement)); loss=80−productivity.

**Model used by the supplied program:** Each employee gets a distinct task. Compatibility = 10 minus the absolute difference between employee skill and task requirement. Maximize the sum. Compatibility is a simplified numeric skill difference.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

The representation is important: A permutation assigns one distinct task to each employee.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Eight employee skills followed by eight task requirements (1–10).

Eight employee skill values followed by eight task requirements, indexed from 0.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `skills` | 8 | 1 to 10 |
| `requirements` | 8 | 1 to 10 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
2 5 8 4 7 1 6 3
4 8 6 1 2 3 7 5
```

## 5. Step-by-step solution

1. Read generation count and scenario data.
2. Initialize 16 shuffled permutations.
3. Evaluate every chromosome with score(); lower loss wins.
4. Select each parent by a two-candidate tournament.
5. Copy the global best unchanged (elitism).
6. Copy a segment from parent 1, fill unused values in parent 2 order; swap two genes with probability 25%.
7. Replace population and repeat; print the best candidate found.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define D 8
#define LEVELS 8
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Productivity=sum(10−abs(skill−requirement)); loss=80−productivity.

```c
double score(const int a[], int show) {

    int skill[]={2, 5, 8, 4, 7, 1, 6, 3}, need[]={4, 8, 6, 1, 2, 3, 7, 5}, sum=0;
    for(int i=0;i < D;i++){
        sum+=10 - abs((custom ? skills[i] : skill[i]) -
                        (custom ? requirements[a[i]] : need[a[i]]));
        if(show){
            printf("Employee %d task %d\n", i, a[i]);
        }
    }
    if(show){
        printf("Productivity %d\n", sum);
    }
    return 80 - sum;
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

    int skill[]={2, 5, 8, 4, 7, 1, 6, 3}, need[]={4, 8, 6, 1, 2, 3, 7, 5}, sum=0;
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
    if(!readValues(skills, 8, 1, 10)){
        return 0;
    }
    if(!readValues(requirements, 8, 1, 10)){
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `loss[a]=score(pop[a], 0);` — Evaluate the current chromosome without printing its details; the resulting loss is used for selection.
- `if(loss[q] < loss[p]){` — The lower-loss contestant wins the first parent tournament.
- `if(unit() < .25){` — A permutation child has a 25% chance of a swap mutation, preserving unique IDs.
- `memcpy(pop, next, sizeof pop);` — Replace the old population with the new one after all offspring have been constructed.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Employee 0 initially gets task 3 (skill 2, requirement 1), contributing 9. A perfect skill match contributes 10. Sum the eight contributions to get productivity.

## 8. Exact sample output

```text
Initial
Employee 0 task 3
Employee 1 task 4
Employee 2 task 0
Employee 3 task 6
Employee 4 task 7
Employee 5 task 2
Employee 6 task 5
Employee 7 task 1
Productivity 54
Best found
Employee 0 task 4
Employee 1 task 7
Employee 2 task 1
Employee 3 task 0
Employee 4 task 6
Employee 5 task 3
Employee 6 task 2
Employee 7 task 5
Productivity 80
```

## 9. Understanding the output

Employee 0 initially gets task 3 (skill 2, requirement 1), contributing 9. A perfect skill match contributes 10. Sum the eight contributions to get productivity.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
1 1 1 1 1 1 1 1
1 1 1 1 1 1 1 1
```

Output:

```text
Initial
Employee 0 task 3
Employee 1 task 4
Employee 2 task 0
Employee 3 task 6
Employee 4 task 7
Employee 5 task 2
Employee 6 task 5
Employee 7 task 1
Productivity 80
Best found
Employee 0 task 3
Employee 1 task 4
Employee 2 task 0
Employee 3 task 6
Employee 4 task 7
Employee 5 task 2
Employee 6 task 5
Employee 7 task 1
Productivity 80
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

A permutation assigns one distinct task to each employee.

**Q: What is the objective and how are constraints handled?**

Productivity=sum(10−abs(skill−requirement)); loss=80−productivity.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate every chromosome with score(); lower loss wins.

**Q: How do you explain the sample result?**

Employee 0 initially gets task 3 (skill 2, requirement 1), contributing 9. A perfect skill match contributes 10. Sum the eight contributions to get productivity.

**Q: What is the main limitation?**

Compatibility is a simplified numeric skill difference.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Productivity=sum(10−abs(skill−requirement)); loss=80−productivity.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
