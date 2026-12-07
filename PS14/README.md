# PS 14  ·  Examination timetable — Practical study guide

## 1. Original problem statement
A university needs to prepare an examination timetable for five subjects: Artificial
Intelligence, Computer Networks, DBMS, Operating Systems and Machine Learning.
The examinations must be scheduled across three days with four available time slots
per day.
Some students have enrolled in multiple subjects, and therefore examinations for
those subjects must not be scheduled simultaneously.
Implement the CSP problem.

## 2. Understanding the question

Five subjects have domain 0–11 (three days, four slots).

**What are we trying to achieve?** Reject equal slots for shared-student pairs; decode day=value/4+1 and slot=value%4+1.

**Model used by the supplied program:** Finds first feasible timetable, not balanced workload.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Five subjects have domain 0–11 (three days, four slots).

## 4. Input: what we take and why

Enter the number of shared-student subject pairs, followed by their zero-based IDs in the subject order given in the question.

3 conflict pairs: AI/CN, CN/DBMS, OS/ML. IDs 0–4 follow the subject order.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
3
0 1
1 2
3 4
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

Reject equal slots for shared-student pairs; decode day=value/4+1 and slot=value%4+1.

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

AI=0; CN cannot use 0 so uses 1; DBMS can use 0 because only CN conflicts. OS=0 and ML=1.

## 8. Exact sample output

```text
AI day 1 slot 1
CN day 1 slot 2
DBMS day 1 slot 1
OS day 1 slot 1
ML day 1 slot 2
```

## 9. Understanding the output

AI=0; CN cannot use 0 so uses 1; DBMS can use 0 because only CN conflicts. OS=0 and ML=1.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
0
```

Output:

```text
AI day 1 slot 1
CN day 1 slot 1
DBMS day 1 slot 1
OS day 1 slot 1
ML day 1 slot 1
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

Five subjects have domain 0–11 (three days, four slots).

**Q: What is the objective and how are constraints handled?**

Reject equal slots for shared-student pairs; decode day=value/4+1 and slot=value%4+1.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

AI=0; CN cannot use 0 so uses 1; DBMS can use 0 because only CN conflicts. OS=0 and ML=1.

**Q: What is the main limitation?**

Finds first feasible timetable, not balanced workload.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Reject equal slots for shared-student pairs; decode day=value/4+1 and slot=value%4+1.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
