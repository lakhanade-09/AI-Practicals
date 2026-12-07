# PS 13  ·  Tic-tac-toe — Practical study guide

## 1. Original problem statement
Develop an intelligent Tic-Tac-Toe game in which a human player competes against an
AI agent. The AI agent must use the Minimax algorithm to select the best possible
move. Implement.

## 2. Understanding the question

A 3×3 board stores X, O and empty cells; input cells 1–9 are row-major.

**What are we trying to achieve?** Minimax with alpha-beta pruning chooses O moves while checking three-in-a-row wins.

**Model used by the supplied program:** Fixed 3×3 board; the supplied human moves lose to O.

## 3. Algorithm understanding

**Minimax with alpha-beta pruning** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: A 3×3 board stores X, O and empty cells; input cells 1–9 are row-major.

## 4. Input: what we take and why

Play X against minimax O. Enter cells 1–9 in row-major order. Invalid or occupied choices can be retried. Equal AI scores favor the first legal move.

Each integer is a human cell choice: 1–3 top row, 4–6 middle, 7–9 bottom.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
1 2 4 7 9
```

## 5. Step-by-step solution

1. Initialize an empty board.
2. Read a legal human move and apply it.
3. Check terminal win/draw.
4. For each legal AI move, recursively evaluate possible replies, undoing temporary moves.
5. Use alpha and beta bounds to skip branches that cannot change the decision.
6. Play the best AI move, print board and repeat.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define N 3
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Minimax with alpha-beta pruning chooses O moves while checking three-in-a-row wins.

### Minimax

```c
int minimax(char side, int depth, int alpha, int beta) {
    if(winner('X')){
        return 30 - depth;
    }
```

Recursively evaluate the game tree using terminal outcomes and alpha-beta bounds.

### Important statements and why they are used

- `if(alpha>=beta){` — Stop evaluating remaining siblings because the current bounds prove they cannot improve the ancestor decision.

### Minimax scoring

X is MAX: a win scores 30−depth. O is MIN: a win scores depth−30. A draw scores 0. This favors quicker wins and delays unavoidable losses. The recursive search restores each temporary move before trying the next.

### Source function index

`winner()`, `cell()`, `minimax()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

X chooses cell 1; O chooses center cell 5. X next chooses cell 2. The final O diagonal is (1,3),(2,2),(3,1).

## 8. Exact sample output

```text
X plays (1,1)
X..
...
...
O plays (2,2)
X..
.O.
...
X plays (1,2)
XX.
.O.
...
O plays (1,3)
XXO
.O.
...
X plays (2,1)
XXO
XO.
...
O plays (3,1)
XXO
XO.
O..
O wins
```

## 9. Understanding the output

X chooses cell 1; O chooses center cell 5. X next chooses cell 2. The final O diagonal is (1,3),(2,2),(3,1).

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
5 1 2 3 4 6 7 8 9
```

Output:

```text
X plays (2,2)
...
.X.
...
O plays (1,1)
O..
.X.
...
Invalid move
X plays (1,2)
OX.
.X.
...
O plays (3,2)
OX.
.X.
.O.
X plays (1,3)
OXX
.X.
.O.
O plays (3,1)
OXX
.X.
OO.
X plays (2,1)
OXX
XX.
OO.
O plays (3,3)
OXX
XX.
OOO
O wins
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

Worst-case O(b^d) time for branching factor b and remaining depth d; O(d) recursion plus board.

## 12. Viva questions

**Q: What does a candidate solution represent?**

A 3×3 board stores X, O and empty cells; input cells 1–9 are row-major.

**Q: What is the objective and how are constraints handled?**

Minimax with alpha-beta pruning chooses O moves while checking three-in-a-row wins.

**Q: What algorithm is used?**

Minimax with alpha-beta pruning. Check terminal win/draw.

**Q: How do you explain the sample result?**

X chooses cell 1; O chooses center cell 5. X next chooses cell 2. The final O diagonal is (1,3),(2,2),(3,1).

**Q: What is the main limitation?**

Fixed 3×3 board; the supplied human moves lose to O.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Minimax with alpha-beta pruning on the supplied scenario. Minimax with alpha-beta pruning chooses O moves while checking three-in-a-row wins.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
