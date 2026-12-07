# PS 19  ·  Job-shop scheduling — Practical study guide

## 1. Original problem statement
manufacturing company has multiple machines and several jobs. Each job consists of
a sequence of operations, and each operation requires a specific machine and
processing time.
Develop and implement a CSP-based job scheduling system.
Requirements:
• Define job operations as variables.
• Define possible starting times as domains.
• Ensure that two operations do not use the same machine simultaneously.
• Maintain the precedence order of operations.
• Generate a valid schedule.

## 2. Understanding the question

Each operation chooses an integer start time before the horizon.

**What are we trying to achieve?** Operations of the same job follow input order; same-machine half-open intervals cannot overlap.

**Model used by the supplied program:** First feasible schedule, not makespan optimization.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each operation chooses an integer start time before the horizon.

## 4. Input: what we take and why

Enter number of operations and horizon, followed by job ID, machine ID and positive duration per operation. List operations in job precedence order. Units are whole time slots.

4 operations, horizon 8; each row is job ID, machine ID, duration. Input order defines precedence.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
4 8
0 0 2
0 1 3
1 1 2
1 0 1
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

Operations of the same job follow input order; same-machine half-open intervals cannot overlap.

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

J0 M0 runs [0,2), J0 M1 [2,5). J1 M1 fits [0,2), then J1 M0 [2,3). The schedule finishes at 5 within horizon 8.

## 8. Exact sample output

```text
Job 0 machine 0 [0,2)
Job 0 machine 1 [2,5)
Job 1 machine 1 [0,2)
Job 1 machine 0 [2,3)
```

## 9. Understanding the output

J0 M0 runs [0,2), J0 M1 [2,5). J1 M1 fits [0,2), then J1 M0 [2,3). The schedule finishes at 5 within horizon 8.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
1 1
0 0 2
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

Each operation chooses an integer start time before the horizon.

**Q: What is the objective and how are constraints handled?**

Operations of the same job follow input order; same-machine half-open intervals cannot overlap.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

J0 M0 runs [0,2), J0 M1 [2,5). J1 M1 fits [0,2), then J1 M0 [2,3). The schedule finishes at 5 within horizon 8.

**Q: What is the main limitation?**

First feasible schedule, not makespan optimization.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Operations of the same job follow input order; same-machine half-open intervals cannot overlap.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
