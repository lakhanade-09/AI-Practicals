# PS 11  ·  Hospital admission goal stack — Practical study guide

## 1. Original problem statement
A hospital needs to plan the admission of a patient. The patient must undergo
registration, medical examination, bed allocation and admission confirmation.
Design and implement a planning system using Goal Stack Planning to generate a valid
sequence of activities.

## 2. Understanding the question

Four milestone bits represent registration, examination, bed allocation and confirmation.

**What are we trying to achieve?** Goal stack enforces the prerequisite chain before setting each fact.

**Model used by the supplied program:** Simplified monotonic workflow; no actual bed availability model.

## 3. Algorithm understanding

**Goal Stack Planning** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Four milestone bits represent registration, examination, bed allocation and confirmation.

## 4. Input: what we take and why

The prerequisites enforce registration before examination, then bed allocation before confirmation. Enter a bit mask of milestones already achieved (0 means none). Bit 0 is the first listed milestone.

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

Goal stack enforces the prerequisite chain before setting each fact.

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

Mask 0 becomes 1,3,7,15. Confirmation is last because bed allocation depends on examination and registration.

## 8. Exact sample output

```text
Register patient
Perform examination
Allocate bed
Confirm admission
Goal achieved
```

## 9. Understanding the output

Mask 0 becomes 1,3,7,15. Confirmation is last because bed allocation depends on examination and registration.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
15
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

Four milestone bits represent registration, examination, bed allocation and confirmation.

**Q: What is the objective and how are constraints handled?**

Goal stack enforces the prerequisite chain before setting each fact.

**Q: What algorithm is used?**

Goal Stack Planning. Pop a goal; skip it if already true.

**Q: How do you explain the sample result?**

Mask 0 becomes 1,3,7,15. Confirmation is last because bed allocation depends on examination and registration.

**Q: What is the main limitation?**

Simplified monotonic workflow; no actual bed availability model.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Goal Stack Planning on the supplied scenario. Goal stack enforces the prerequisite chain before setting each fact.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
