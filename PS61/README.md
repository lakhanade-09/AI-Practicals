# PS 61  ·  College timetable search — Practical study guide

## 1. Original problem statement
Real-world scenario: A college timetable generator must assign courses to available
time slots without violating scheduling constraints.
Problem statement
A department must schedule five courses:
Course Faculty Student group
AI      Faculty A Group 1
CN      Faculty B Group 1
DBMS Faculty A Group 2
OS      Faculty C Group 2
ML      Faculty B Group 3
There are four available time slots and three classrooms.
The same faculty member or student group cannot attend two courses simultaneously.
Tasks
Implement a search algorithm to generate a valid timetable.

## 2. Understanding the question

Each course chooses slot*rooms+room; faculty and group arrays are fixed.

**What are we trying to achieve?** Reject same-slot room, faculty or student-group clashes.

**Model used by the supplied program:** Both versions use backtracking over the same CSP; no preference optimization.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each course chooses slot*rooms+room; faculty and group arrays are fixed.

## 4. Input: what we take and why

Enter number of available slots and rooms (4 3 for the sheet). The five course, faculty and group records are preloaded. Search assigns each course a slot-room pair.

4 slots and 3 rooms; course, faculty and group records are built into the code.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
4 3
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

Reject same-slot room, faculty or student-group clashes.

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

AI takes slot 1 room 1. CN shares group 1 and moves to slot 2 room 1. DBMS shares faculty A with AI and takes slot 2 room 2. OS and ML fit slot 1 rooms 2 and 3.

## 8. Exact sample output

```text
AI slot 1 room 1
CN slot 2 room 1
DBMS slot 2 room 2
OS slot 1 room 2
ML slot 1 room 3
```

## 9. Understanding the output

AI takes slot 1 room 1. CN shares group 1 and moves to slot 2 room 1. DBMS shares faculty A with AI and takes slot 2 room 2. OS and ML fit slot 1 rooms 2 and 3.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
1 1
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

Each course chooses slot*rooms+room; faculty and group arrays are fixed.

**Q: What is the objective and how are constraints handled?**

Reject same-slot room, faculty or student-group clashes.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

AI takes slot 1 room 1. CN shares group 1 and moves to slot 2 room 1. DBMS shares faculty A with AI and takes slot 2 room 2. OS and ML fit slot 1 rooms 2 and 3.

**Q: What is the main limitation?**

Both versions use backtracking over the same CSP; no preference optimization.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Reject same-slot room, faculty or student-group clashes.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
