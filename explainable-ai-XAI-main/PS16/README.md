# PS 16  ·  Hospital shifts — Practical study guide

## 1. Original problem statement
A hospital needs to assign employees to morning, afternoon and night shifts for a
particular day.
Each employee has availability constraints, and every shift requires a minimum
number of employees.
Develop and implement a CSP-based employee scheduling system.
Requirements:
• Define employees as variables.
• Define available shifts as domains.
• Ensure that employees are assigned only to available shifts.
• Ensure minimum staffing requirements are satisfied.
• Generate a valid shift schedule.

## 2. Understanding the question

Each employee chooses one of three shifts; bit masks encode availability.

**What are we trying to achieve?** Respect availability and minimum staffing; prune if missing staff exceeds remaining employees.

**Model used by the supplied program:** No maximum staffing or multi-day rotation.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each employee chooses one of three shifts; bit masks encode availability.

## 4. Input: what we take and why

Enter employee count, three minimum staffing counts, then one mask per employee. Morning=1, afternoon=2, night=4. Add allowed values (7 allows all). Each employee works one shift.

4 employees; minimum counts 1,1,1; availability masks 3,1,6,4.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
4
1 1 1
3 1 6 4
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

Respect availability and minimum staffing; prune if missing staff exceeds remaining employees.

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

Masks 3,1,6,4 mean morning/afternoon, morning, afternoon/night, night. Assign morning,morning,afternoon,night; counts 2,1,1 satisfy minima.

## 8. Exact sample output

```text
Employee 1 morning
Employee 2 morning
Employee 3 afternoon
Employee 4 night
```

## 9. Understanding the output

Masks 3,1,6,4 mean morning/afternoon, morning, afternoon/night, night. Assign morning,morning,afternoon,night; counts 2,1,1 satisfy minima.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
1
1 1 1
7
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

Each employee chooses one of three shifts; bit masks encode availability.

**Q: What is the objective and how are constraints handled?**

Respect availability and minimum staffing; prune if missing staff exceeds remaining employees.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

Masks 3,1,6,4 mean morning/afternoon, morning, afternoon/night, night. Assign morning,morning,afternoon,night; counts 2,1,1 satisfy minima.

**Q: What is the main limitation?**

No maximum staffing or multi-day rotation.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Respect availability and minimum staffing; prune if missing staff exceeds remaining employees.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
