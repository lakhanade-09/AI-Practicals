# PS 15  ·  Classroom capacity — Practical study guide

## 1. Original problem statement
A university has five classrooms and six courses that must be conducted during the
same time period. Each classroom has a different seating capacity, and each course
has a specified student strength.
Develop and implement a CSP-based classroom allocation system.
Requirements:
• Define courses as variables.
• Define available classrooms as domains.
• Ensure that each course is allocated a classroom with sufficient capacity.
• Ensure that no classroom is allocated to more than one course simultaneously.
• Generate a valid classroom allocation.

## 2. Understanding the question

Each course is a variable; room IDs are domain values.

**What are we trying to achieve?** Room capacity must cover course size; no room can be reused.

**Model used by the supplied program:** All courses are simultaneous; no rescheduling across time.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each course is a variable; room IDs are domain values.

## 4. Input: what we take and why

Enter course count, room count, course sizes and room capacities. All courses run simultaneously. Six courses require at least six distinct rooms.

6 course sizes followed by 5 room capacities. Sizes and capacities are seat counts.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
6 5
10 12 15 18 20 22
10 15 20 25 30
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

Room capacity must cover course size; no room can be reused.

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

### Source function index

`search()`, `invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Six courses and five rooms are read. The count check fails immediately, regardless of seat capacities.

## 8. Exact sample output

```text
No valid allocation
```

## 9. Understanding the output

Six courses and five rooms are read. The count check fails immediately, regardless of seat capacities.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
2 2
25 10
10 30
```

Output:

```text
Course 1 room 2
Course 2 room 1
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

Each course is a variable; room IDs are domain values.

**Q: What is the objective and how are constraints handled?**

Room capacity must cover course size; no room can be reused.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

Six courses and five rooms are read. The count check fails immediately, regardless of seat capacities.

**Q: What is the main limitation?**

All courses are simultaneous; no rescheduling across time.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Room capacity must cover course size; no room can be reused.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
