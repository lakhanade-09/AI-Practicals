# PS 20  ·  Delivery assignment — Practical study guide

## 1. Original problem statement
A logistics company has five delivery vehicles and ten delivery locations. Each vehicle
has a limited carrying capacity, and certain delivery locations have time restrictions.
Develop and implement CSP-based delivery assignment system.
Requirements:
• Define delivery locations as variables.
• Define vehicles as domains.
• Ensure vehicle capacity constraints are satisfied.
• Ensure delivery time restrictions are followed.
• Generate a valid vehicle-to-delivery assignment.

## 2. Understanding the question

Each delivery chooses vehicle*10+time, with five vehicles and ten slots.

**What are we trying to achieve?** Check inclusive time window, total vehicle load and unique vehicle/time pair.

**Model used by the supplied program:** No travel distance or routing between locations.

## 3. Algorithm understanding

**Constraint satisfaction / backtracking** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Each delivery chooses vehicle*10+time, with five vehicles and ten slots.

## 4. Input: what we take and why

Enter five vehicle capacities, then ten deliveries as load earliest latest. Demo uses unit service time, zero transit time and one vehicle visit per integer time. Each domain value encodes a vehicle and a visit time; allowed times are 0–9.

Five capacities of 2; ten records each give load 1, earliest 0, latest 2.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
2 2 2 2 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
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

Check inclusive time window, total vehicle load and unique vehicle/time pair.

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

All loads are 1 and all capacities 2. Vehicle 0 takes deliveries 0,1 at times 0,1; the pattern repeats for vehicles 1–4.

## 8. Exact sample output

```text
Delivery 0 vehicle 0 time 0
Delivery 1 vehicle 0 time 1
Delivery 2 vehicle 1 time 0
Delivery 3 vehicle 1 time 1
Delivery 4 vehicle 2 time 0
Delivery 5 vehicle 2 time 1
Delivery 6 vehicle 3 time 0
Delivery 7 vehicle 3 time 1
Delivery 8 vehicle 4 time 0
Delivery 9 vehicle 4 time 1
```

## 9. Understanding the output

All loads are 1 and all capacities 2. Vehicle 0 takes deliveries 0,1 at times 0,1; the pattern repeats for vehicles 1–4.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
0 0 0 0 0
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
1 0 2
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

Each delivery chooses vehicle*10+time, with five vehicles and ten slots.

**Q: What is the objective and how are constraints handled?**

Check inclusive time window, total vehicle load and unique vehicle/time pair.

**Q: What algorithm is used?**

Constraint satisfaction / backtracking. Try domain values in ascending order.

**Q: How do you explain the sample result?**

All loads are 1 and all capacities 2. Vehicle 0 takes deliveries 0,1 at times 0,1; the pattern repeats for vehicles 1–4.

**Q: What is the main limitation?**

No travel distance or routing between locations.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Constraint satisfaction / backtracking on the supplied scenario. Check inclusive time window, total vehicle load and unique vehicle/time pair.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
