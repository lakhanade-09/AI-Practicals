# PS 9  ·  Warehouse goal stack — Practical study guide

## 1. Original problem statement
An automated warehouse robot must collect a package from Storage Area A, move it to
the loading area, and place it on a delivery vehicle.
Develop an AI planning system to determine the sequence of actions required to
achieve the goal. Implement Goal stack planning

## 2. Understanding the question

Three milestone bits represent picking, carrying and placing the package.

**What are we trying to achieve?** Goal stack expands missing prerequisites and executes actions only when prerequisites hold.

**Model used by the supplied program:** Milestone model has no physical motion or delete effects.

## 3. Algorithm understanding

**Goal Stack Planning** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Three milestone bits represent picking, carrying and placing the package.

## 4. Input: what we take and why

Initially the robot and package are at A. Each flag records a completed milestone. Enter a bit mask of milestones already achieved (0 means none). Bit 0 is the first listed milestone.

0 means no milestone completed. A nonzero integer encodes already completed facts as bits; bit 0 is the first task.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
0
```

## 5. Step-by-step solution

1. Read initial milestone mask and validate prerequisites of already-set bits.
2. Push goal indices in reverse order.
3. Pop a goal; skip it if already true.
4. Push its action as a negative stack entry and push missing prerequisites above it.
5. When an action is popped, verify prerequisites and set the corresponding state bit.
6. Print each action and final goal status.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Scenario-specific evaluation

Goal stack expands missing prerequisites and executes actions only when prerequisites hold.

### Goal stack

```c
        int g=stack[--top];
        if(g < 0){
            int a=-1 - g;
            if((state & need[a])!=need[a]){
```

Pop the next pending goal or encoded action.

### Important statements and why they are used

- `state|=1 << a;` — Set the action’s milestone bit without clearing other completed milestones.
- `stack[top++]=-1 - g;` — Encode the action as a negative integer so it is distinguishable from a goal index.

### Source function index

`invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

State 0 becomes 1 after picking, 3 after carrying, and 7 after placing. All three bits are set.

## 8. Exact sample output

```text
Pick package at A
Carry package to loading area
Place package on vehicle
Goal achieved
```

## 9. Understanding the output

State 0 becomes 1 after picking, 3 after carrying, and 7 after placing. All three bits are set.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
7
```

Output:

```text
Goal achieved
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

Fixed small domain; for a generalized acyclic milestone graph, work depends on prerequisite expansions; stack and state store pending goals.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Three milestone bits represent picking, carrying and placing the package.

**Q: What is the objective and how are constraints handled?**

Goal stack expands missing prerequisites and executes actions only when prerequisites hold.

**Q: What algorithm is used?**

Goal Stack Planning. Pop a goal; skip it if already true.

**Q: How do you explain the sample result?**

State 0 becomes 1 after picking, 3 after carrying, and 7 after placing. All three bits are set.

**Q: What is the main limitation?**

Milestone model has no physical motion or delete effects.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Goal Stack Planning on the supplied scenario. Goal stack expands missing prerequisites and executes actions only when prerequisites hold.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
