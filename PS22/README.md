# PS 22  ·  N-Queens — Practical study guide

## 1. Original problem statement
Implement N-Queens problem using CSP

## 2. Understanding the question

Each row is a variable; its chosen column is the queen position.

**What are we trying to achieve?** Reject equal columns or equal absolute row/column differences.

**Model used by the supplied program:** Returns first solution, not all solutions.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each row is a variable; its chosen column is the queen position.

## 4. Input: what we take and why

Enter board size 1–16. Put one queen in each row and reject reused columns and diagonals. Print one solution.

4 is the board dimension and number of queens.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
4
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

Reject equal columns or equal absolute row/column differences.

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

For N=4, the solution columns are 1,3,0,2 (zero-based). Each row and column contains one queen and no diagonal conflicts.

## 8. Exact sample output

```text
.Q..
...Q
Q...
..Q.
```

## 9. Understanding the output

For N=4, the solution columns are 1,3,0,2 (zero-based). Each row and column contains one queen and no diagonal conflicts.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
3
```

Output:

```text
No valid allocation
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

Each row is a variable; its chosen column is the queen position.

**Q: What is the objective and how are constraints handled?**

Reject equal columns or equal absolute row/column differences.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

For N=4, the solution columns are 1,3,0,2 (zero-based). Each row and column contains one queen and no diagonal conflicts.

**Q: What is the main limitation?**

Returns first solution, not all solutions.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Reject equal columns or equal absolute row/column differences.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
