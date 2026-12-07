# PS 23  ·  Delivery tour — Practical study guide

## 1. Original problem statement
A logistics company has to deliver packages to 10 different customer locations from a
central warehouse. The delivery vehicle must visit every customer exactly once and
return to the warehouse. The objective is to minimize the total travelling distance.
Develop a Genetic Algorithm to determine the optimal delivery route.
Requirements:
• Represent each chromosome as a permutation of customer locations.
• Generate an initial population of random routes.
• Define fitness based on total travelling distance.
• Implement selection, crossover and mutation.
• Use an appropriate permutation-based crossover operator.
• Display the best route and minimum distance.
• Plot the improvement in fitness over generations.
Expected output: Optimized delivery route and total distance.

## 2. Understanding the question

A chromosome is a permutation of customers 1–10; depot 0 is implicit.

**What are we trying to achieve?** Minimize closed-tour distance, including return to depot; permutation operators avoid duplicate customers.

**Model used by the supplied program:** Locations 1–10 and depot 0 use the editable coordinates. Euclidean distances are rounded to whole units. Fitness is 1/(1+distance). C and C++ use different input formats, distances and random engines; use their own samples.

## 3. Algorithm understanding

**Genetic Algorithm** is used here. It improves a population by selecting and combining better candidates.

The representation is important: A chromosome is a permutation of customers 1–10; depot 0 is implicit.

## 4. Input: what we take and why

C: enter eleven integer coordinate pairs directly. C++: First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Eleven (x,y) pairs, depot first, then ten customers.

C: eleven coordinate pairs, depot first; no iteration header. C++: iteration header and optional custom coordinates.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
0 0
1 0
2 0
3 0
4 0
5 0
6 0
7 0
8 0
9 0
10 0
```

## 5. Step-by-step solution

1. Read coordinates and compute route distances.
2. Initialize shuffled permutations of all ten customers.
3. Evaluate closed-tour distance and preserve the best route.
4. Select parents by comparing random candidates.
5. Use order crossover to preserve unique customers and swap mutation to explore alternatives.
6. Repeat generations and print best route plus progress bars.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define N 10
#define POP 50
#define GEN 100
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Minimize closed-tour distance, including return to depot; permutation operators avoid duplicate customers.


### Source function index

`swap()`, `copy()`, `distance()`, `selectParent()`, `crossover()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

In the C sample all sites lie on x=0..10, so a tour reaching 10 and returning to 0 costs at least 20. The printed tour achieves 20; fitness=1/21=0.047619.

## 8. Exact sample output

```text
Best route: 0 -> 6 -> 7 -> 10 -> 9 -> 8 -> 5 -> 4 -> 3 -> 2 -> 1 -> 0
Best distance: 20
Fitness improvement (relative to final fitness):
  0 0.037037 ###############
 20 0.043478 ##################
 40 0.043478 ##################
 60 0.047619 ####################
 80 0.047619 ####################
100 0.047619 ####################
```

## 9. Understanding the output

In the C sample all sites lie on x=0..10, so a tour reaching 10 and returning to 0 costs at least 20. The printed tour achieves 20; fitness=1/21=0.047619.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
0 0
1 4
4 7
6 6
8 7
9 3
8 1
5 2
3 1
1 2
2 5
```

Output:

```text
Best route: 0 -> 9 -> 1 -> 10 -> 2 -> 3 -> 4 -> 5 -> 6 -> 7 -> 8 -> 0
Best distance: 36
Fitness improvement (relative to final fitness):
  0 0.018182 #############
 20 0.022222 ################
 40 0.022222 ################
 60 0.027027 ####################
 80 0.027027 ####################
100 0.027027 ####################
```

### C++ version: important differences

C uses Manhattan distance, 50 routes, 100 generations, seed 42 and 20% swap mutation. C++ uses rounded Euclidean distances, an iteration header, 16 routes and its own deterministic generator. C rand() results can vary across runtimes. Use the following C++ sample instead of the C input.

```text
20 custom
0 0
1 4
4 7
6 6
8 7
9 3
8 1
5 2
3 1
1 2
2 5
```

```text
Initial
Depot 0 6 9 1 7 2 5 10 4 8 3 0 | distance 67
  0 0.02041 ################################
  5 0.02500 ########################################
 10 0.02778 ############################################
 15 0.02778 ############################################
 20 0.02857 #############################################
Best found
Depot 0 1 10 4 3 2 6 5 7 8 9 0 | distance 34
```

### C++ alternate case

```text
20 custom
0 0
1 0
2 0
3 0
4 0
5 0
6 0
7 0
8 0
9 0
10 0
```

```text
Initial
Depot 0 6 9 1 7 2 5 10 4 8 3 0 | distance 54
  0 0.02857 #############################################
  5 0.03030 ################################################
 10 0.04000 ############################################################
 15 0.04000 ############################################################
 20 0.04000 ############################################################
Best found
Depot 0 8 10 9 6 7 5 4 2 3 1 0 | distance 24
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < cpp-samples/input.txt
```

## 11. Complexity

O(G*P*N) for linear route evaluation and order crossover, with G generations, P population, N customers; O(P*N+G) storage.

## 12. Viva questions

**Q: What does a candidate solution represent?**

A chromosome is a permutation of customers 1–10; depot 0 is implicit.

**Q: What is the objective and how are constraints handled?**

Minimize closed-tour distance, including return to depot; permutation operators avoid duplicate customers.

**Q: What algorithm is used?**

Genetic Algorithm. Evaluate closed-tour distance and preserve the best route.

**Q: How do you explain the sample result?**

In the C sample all sites lie on x=0..10, so a tour reaching 10 and returning to 0 costs at least 20. The printed tour achieves 20; fitness=1/21=0.047619.

**Q: What is the main limitation?**

C and C++ use different input formats, distances and random engines; use their own samples.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Genetic Algorithm on the supplied scenario. Minimize closed-tour distance, including return to depot; permutation operators avoid duplicate customers.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
