# PS 12  ·  Symposium partial-order plan — Practical study guide

## 1. Original problem statement
A university is organizing a technical symposium. Several tasks must be completed,
including venue booking, speaker confirmation, invitation distribution, equipment
installation and final event preparation.
Implement Partial Order Planning to generate an execution plan.

## 2. Understanding the question

Five task bits and prerequisite masks encode a partial order.

**What are we trying to achieve?** support recursively selects producers for missing preconditions; enabled tasks are emitted in parallel layers.

**Model used by the supplied program:** No delete effects or resource conflicts; parallel layers are logical readiness, not durations.

## 3. Algorithm understanding

**Partial Order Planning** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Five task bits and prerequisite masks encode a partial order.

## 4. Input: what we take and why

Enter 0 for no completed tasks or a bit mask of completed tasks. Each action establishes one fact. The planner links producers to consumers by expanding open preconditions backward from final readiness. This domain has no delete effects.

0 means no milestone completed. A nonzero integer encodes already completed facts as bits; bit 0 is the first task.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
0
```

## 5. Step-by-step solution

1. Read completed-task mask.
2. Call support(4) to work backward from final event preparation.
3. Recursively select missing prerequisite producers and print causal links.
4. Scan selected unfinished tasks for those whose prerequisites are all done.
5. Print all enabled tasks in one layer, then mark the layer done.
6. Repeat until all selected tasks are complete.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Scenario-specific evaluation

support recursively selects producers for missing preconditions; enabled tasks are emitted in parallel layers.


### Source function index

`support()`, `invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Venue and speaker have no prerequisites; invitations require both, equipment requires venue; final preparation requires invitations and equipment. Layers are 2,2,1 tasks.

## 8. Exact sample output

```text
Book venue -> Distribute invitations
Confirm speaker -> Distribute invitations
Distribute invitations -> Prepare event
Book venue -> Install equipment
Install equipment -> Prepare event
Ready together: [Book venue] [Confirm speaker]
Ready together: [Distribute invitations] [Install equipment]
Ready together: [Prepare event]
```

## 9. Understanding the output

Venue and speaker have no prerequisites; invitations require both, equipment requires venue; final preparation requires invitations and equipment. Layers are 2,2,1 tasks.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
1
```

Output:

```text
Start -> Distribute invitations
Confirm speaker -> Distribute invitations
Distribute invitations -> Prepare event
Start -> Install equipment
Install equipment -> Prepare event
Ready together: [Confirm speaker] [Install equipment]
Ready together: [Distribute invitations]
Ready together: [Prepare event]
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

For T tasks, O(T²) scans and O(T) recursion/state in this fixed bit-mask model.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Five task bits and prerequisite masks encode a partial order.

**Q: What is the objective and how are constraints handled?**

support recursively selects producers for missing preconditions; enabled tasks are emitted in parallel layers.

**Q: What algorithm is used?**

Partial Order Planning. Recursively select missing prerequisite producers and print causal links.

**Q: How do you explain the sample result?**

Venue and speaker have no prerequisites; invitations require both, equipment requires venue; final preparation requires invitations and equipment. Layers are 2,2,1 tasks.

**Q: What is the main limitation?**

No delete effects or resource conflicts; parallel layers are logical readiness, not durations.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Partial Order Planning on the supplied scenario. support recursively selects producers for missing preconditions; enabled tasks are emitted in parallel layers.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
