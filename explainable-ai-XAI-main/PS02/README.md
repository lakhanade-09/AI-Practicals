# PS 2  ·  Connect-3 — Practical study guide

## 1. Original problem statement
Connect-3 is a two-player deterministic, zero-sum, turn-based game played on a 4 × 4
vertical grid. Player 1 (MAX, symbol 'X') and Player 2 (MIN, symbol 'O') take turns dropping
their pieces into one of the 4 columns. A piece falls to the lowest available empty row in
the chosen column. The first player to align 3 of their pieces horizontally, vertically, or
diagonally wins. If all 16 cells are filled with no winner, the game is a draw.

## 2. Understanding the question

A 4×4 character board stores X, O and empty cells. A move is a column, with gravity.

**What are we trying to achieve?** Minimax with alpha-beta pruning evaluates wins, losses and draws; X is human and O is AI.

**Model used by the supplied program:** Fixed board and deterministic tie-breaking; no GUI.

## 3. Algorithm understanding

**Minimax with alpha-beta pruning** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: A 4×4 character board stores X, O and empty cells. A move is a column, with gravity.

## 4. Input: what we take and why

Play X against minimax O. Enter columns 1–4. Pieces fall under gravity. Invalid or occupied choices can be retried. Equal AI scores favor the first legal move.

Each integer is a human column choice, not a complete board. The AI inserts its own moves between human inputs.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
1 1 1 2 2 3 4 4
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
#define N 4
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Minimax with alpha-beta pruning evaluates wins, losses and draws; X is human and O is AI.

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

X first chooses column 1, landing at row 4. O replies in column 3. At the end O occupies bottom-row columns 2,3,4, forming three in a row.

## 8. Exact sample output

```text
X plays (4,1)
....
....
....
X...
O plays (4,3)
....
....
....
X.O.
X plays (3,1)
....
....
X...
X.O.
O plays (2,1)
....
O...
X...
X.O.
X plays (1,1)
X...
O...
X...
X.O.
O plays (4,2)
X...
O...
X...
XOO.
X plays (3,2)
X...
O...
XX..
XOO.
O plays (4,4)
X...
O...
XX..
XOOO
O wins
```

## 9. Understanding the output

X first chooses column 1, landing at row 4. O replies in column 3. At the end O occupies bottom-row columns 2,3,4, forming three in a row.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
4 4 4 3 3 2 1 1 2 3 4
```

Output:

```text
X plays (4,4)
....
....
....
...X
O plays (4,2)
....
....
....
.O.X
X plays (3,4)
....
....
...X
.O.X
O plays (2,4)
....
...O
...X
.O.X
X plays (1,4)
...X
...O
...X
.O.X
O plays (4,1)
...X
...O
...X
OO.X
X plays (4,3)
...X
...O
...X
OOXX
O plays (3,3)
...X
...O
..OX
OOXX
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

A 4×4 character board stores X, O and empty cells. A move is a column, with gravity.

**Q: What is the objective and how are constraints handled?**

Minimax with alpha-beta pruning evaluates wins, losses and draws; X is human and O is AI.

**Q: What algorithm is used?**

Minimax with alpha-beta pruning. Check terminal win/draw.

**Q: How do you explain the sample result?**

X first chooses column 1, landing at row 4. O replies in column 3. At the end O occupies bottom-row columns 2,3,4, forming three in a row.

**Q: What is the main limitation?**

Fixed board and deterministic tie-breaking; no GUI.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Minimax with alpha-beta pruning on the supplied scenario. Minimax with alpha-beta pruning evaluates wins, losses and draws; X is human and O is AI.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
