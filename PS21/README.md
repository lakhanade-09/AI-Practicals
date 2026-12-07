# PS 21  ·  Student project groups — Practical study guide

## 1. Original problem statement
A university needs to form student project groups based on students' skills and project
requirements.
Each project requires specific skills, and students can participate in only one project.
Develop a CSP-based project allocation system.
Requirements:
• Define projects as variables.
• Define eligible student groups as domains.
• Ensure that every project receives the required skills.
• Ensure that no student is assigned to multiple projects.
• Generate a valid project allocation.

## 2. Understanding the question

Each project chooses a nonempty student subset represented by a bit mask.

**What are we trying to achieve?** OR student skill masks to cover project needs; reject reuse of students.

**Model used by the supplied program:** No team-size preference or optimization; exponential subset domain.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each project chooses a nonempty student subset represented by a bit mask.

## 4. Input: what we take and why

Enter project count, student count (at most 15), then project skill masks and student skill masks. Each set bit represents a skill. A group covers the union of its members’ skills.

2 projects, 3 students; project skill masks 3,4; student masks 1,2,4.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
2 3
3 4
1 2 4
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

OR student skill masks to cover project needs; reject reuse of students.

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

Project 0 needs mask 3 (bits 1 and 2), so students 0 and 1 combine skills 1|2=3. Project 1 needs mask 4, met by student 2.

## 8. Exact sample output

```text
Project 0 students 0 1
Project 1 students 2
```

## 9. Understanding the output

Project 0 needs mask 3 (bits 1 and 2), so students 0 and 1 combine skills 1|2=3. Project 1 needs mask 4, met by student 2.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
1 1
3
1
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

Each project chooses a nonempty student subset represented by a bit mask.

**Q: What is the objective and how are constraints handled?**

OR student skill masks to cover project needs; reject reuse of students.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

Project 0 needs mask 3 (bits 1 and 2), so students 0 and 1 combine skills 1|2=3. Project 1 needs mask 4, met by student 2.

**Q: What is the main limitation?**

No team-size preference or optimization; exponential subset domain.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. OR student skill masks to cover project needs; reject reuse of students.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
