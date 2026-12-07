# PS 17  ·  Map coloring — Practical study guide

## 1. Original problem statement
A government wants to color a map containing seven neighboring states using four
colors: Red, Green, Blue and Yellow.
No two adjacent states should have the same color.
Develop and implement a CSP-based map coloring application.

## 2. Understanding the question

Seven states are variables; four colors are domain values.

**What are we trying to achieve?** Adjacent states cannot share a color.

**Model used by the supplied program:** Finds first valid coloring, not minimum number of colors.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Seven states are variables; four colors are domain values.

## 4. Input: what we take and why

Enter number of adjacent pairs, then zero-based state pairs. All seven states receive a color.

6 adjacency pairs; state IDs 0–6. Each pair creates a symmetric conflict.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
6
0 1
1 2
0 2
2 3
3 4
5 6
```

## 5. Step-by-step solution

1. Read scenario and initialize variables and domain data.
2. Call search(0) to assign the first variable.
3. Try domain values in ascending order.
4. Check the candidate against already assigned variables and local constraints.
5. Store a valid choice and recurse to the next variable; if it fails, try another value.
6. Return success when all variables are assigned; print the first feasible assignment or failure.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Scenario-specific evaluation

Adjacent states cannot share a color.

### Recursive search

```c
        if(search(k + 1)){
            return 1;
        }
    }
```

Advance only after the current choice passes constraints; failure returns control to try another choice.

### Important statements and why they are used

- `choice[k]=value;` — Store the current domain choice before recursively assigning the next variable.
- `if(!ok){` — Reject a candidate that violates one or more constraints; the search proceeds to another value.

### Source function index

`search()`, `invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

States 0,1,2 form a triangle, so they receive Red, Green, Blue. State 3 can use Red, 4 Green; disconnected pair 5,6 uses Red,Green.

## 8. Exact sample output

```text
State 0 Red
State 1 Green
State 2 Blue
State 3 Red
State 4 Green
State 5 Red
State 6 Green
```

## 9. Understanding the output

States 0,1,2 form a triangle, so they receive Red, Green, Blue. State 3 can use Red, 4 Green; disconnected pair 5,6 uses Red,Green.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
0
```

Output:

```text
State 0 Red
State 1 Red
State 2 Red
State 3 Red
State 4 Red
State 5 Red
State 6 Red
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

Worst-case exponential O(B^V * C), where B is domain size, V variables and C constraint-check cost; O(V) recursion/choices plus scenario storage.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Seven states are variables; four colors are domain values.

**Q: What is the objective and how are constraints handled?**

Adjacent states cannot share a color.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

States 0,1,2 form a triangle, so they receive Red, Green, Blue. State 3 can use Red, 4 Green; disconnected pair 5,6 uses Red,Green.

**Q: What is the main limitation?**

Finds first valid coloring, not minimum number of colors.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Adjacent states cannot share a color.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
