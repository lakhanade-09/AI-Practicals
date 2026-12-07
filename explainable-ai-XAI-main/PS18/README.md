# PS 18  ·  Airline crew assignment — Practical study guide

## 1. Original problem statement
Problem 6: Airline Crew Assignment
An airline needs to assign pilots and cabin crew members to different flights. Each crew
member has specific qualifications, availability and duty-hour restrictions.
Develop and implement a CSP-based crew assignment system.
Requirements:
• Define flights as variables.
• Define eligible crew combinations as domains.
• Ensure that crew members are qualified for assigned flights.
• Prevent assignment of the same crew member to overlapping flights.
• Satisfy crew availability and duty-hour constraints.

## 2. Understanding the question

Each flight chooses a pilot/cabin pair encoded as pilot*crew+cabin.

**What are we trying to achieve?** Check role, qualification bit mask, availability, overlap and total duty hours.

**Model used by the supplied program:** One pilot and one cabin member per flight; no travel/rest buffers.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each flight chooses a pilot/cabin pair encoded as pilot*crew+cabin.

## 4. Input: what we take and why

Enter flight count and crew count. For each flight enter start, end, qualification mask. For each crew member enter role (0 pilot, 1 cabin), qualification mask, available start, end and maximum total duty hours. Each flight needs one of each role. Intervals are half-open.

2 flights and 3 crew. Flight rows: start,end,required skill mask. Crew rows: role (0 pilot,1 cabin), skill mask, availability start/end, duty limit.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
2 3
1 3 1
3 5 1
0 1 0 8 5
1 1 0 8 2
1 1 0 8 5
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

Check role, qualification bit mask, availability, overlap and total duty hours.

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

Flight 0 is [1,3), flight 1 [3,5). Pilot 0 works both for 4 hours (limit 5). Cabin 1 has limit 2, so cabin 2 handles flight 1.

## 8. Exact sample output

```text
Flight 0 pilot 0 cabin 1
Flight 1 pilot 0 cabin 2
```

## 9. Understanding the output

Flight 0 is [1,3), flight 1 [3,5). Pilot 0 works both for 4 hours (limit 5). Cabin 1 has limit 2, so cabin 2 handles flight 1.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
1 2
0 4 1
0 1 0 4 2
1 1 0 4 4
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

Each flight chooses a pilot/cabin pair encoded as pilot*crew+cabin.

**Q: What is the objective and how are constraints handled?**

Check role, qualification bit mask, availability, overlap and total duty hours.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

Flight 0 is [1,3), flight 1 [3,5). Pilot 0 works both for 4 hours (limit 5). Cabin 1 has limit 2, so cabin 2 handles flight 1.

**Q: What is the main limitation?**

One pilot and one cabin member per flight; no travel/rest buffers.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Check role, qualification bit mask, availability, overlap and total duty hours.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
