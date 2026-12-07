# PS 59  ·  Warehouse grid A* — Practical study guide

## 1. Original problem statement
Real-world scenario: An autonomous robot must transport a package from a storage
location to a dispatch station while avoiding obstacles.
Problem statement
A warehouse is represented as a 6 × 6 grid.
• 0 represents a free cell.
• 1 represents an obstacle.
• S represents the starting position.
• G represents the goal position.
The robot can move in four directions: up, down, left and right.
Implement a A* search-based navigation system to find a path from S to G.

## 2. Understanding the question

A 6×6 board is flattened to index 6*r+c; g and parent arrays track distances and route.

**What are we trying to achieve?** A* uses g plus Manhattan distance; only four-direction free-cell moves of cost 1 are allowed.

**Model used by the supplied program:** Fixed 6×6 grid; no diagonal moves.

## 3. Algorithm understanding

**A* search** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: A 6×6 board is flattened to index 6*r+c; g and parent arrays track distances and route.

## 4. Input: what we take and why

Enter six rows of six symbols. Use exactly one S and G, 0 for free and 1 for blocked. Moves cost one. OPEN and CLOSED use zero-based (row,column).

Six strings of six characters: S start, G goal, 0 free, 1 blocked. Coordinates are zero-based.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
S00G11
011111
000011
111011
111011
111000
```

## 5. Step-by-step solution

1. Read the graph or grid and identify source and goal.
2. Initialize g to a large sentinel, source g=0, parent=-1 and CLOSED flags false.
3. Scan all discovered nonclosed nodes for the smallest priority.
4. Expand legal neighbors and relax g; store the parent and reopen an improved node.
5. Print OPEN and CLOSED after expansion. Stop when goal is selected or no candidate remains.
6. Follow parents backward and reverse the route (or mark grid cells).

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Scenario-specific evaluation

A* uses g plus Manhattan distance; only four-direction free-cell moves of cost 1 are allowed.

### Path relaxation

```c
            if(g[u] + 1 < g[v]){
                g[v]=g[u] + 1;
                p[v]=u;
                closed[v]=0;
```

Compare a proposed route cost with the recorded cost and update the parent when improved.

### Source function index

`invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

S=(0,0), G=(0,3). Expand (0,0), (0,1), (0,2), (0,3). Cell (1,0) remains OPEN. Three moves reach the goal and two intermediate cells become stars.

## 8. Exact sample output

```text
OPEN (0,1) (1,0) | CLOSED (0,0)
OPEN (0,2) (1,0) | CLOSED (0,0) (0,1)
OPEN (0,3) (1,0) | CLOSED (0,0) (0,1) (0,2)
OPEN (1,0) | CLOSED (0,0) (0,1) (0,2) (0,3)
S**G11
011111
000011
111011
111011
111000
Moves 3
```

## 9. Understanding the output

S=(0,0), G=(0,3). Expand (0,0), (0,1), (0,2), (0,3). Cell (1,0) remains OPEN. Three moves reach the goal and two intermediate cells become stars.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
S1111G
111111
111111
111111
111111
111111
```

Output:

```text
OPEN | CLOSED (0,0)
No path
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O(V²) for typical consistent-heuristic runs with one expansion per vertex; reopening can increase work. Space O(V²) for graph matrix, O(V) for grid.

## 12. Viva questions

**Q: What does a candidate solution represent?**

A 6×6 board is flattened to index 6*r+c; g and parent arrays track distances and route.

**Q: What is the objective and how are constraints handled?**

A* uses g plus Manhattan distance; only four-direction free-cell moves of cost 1 are allowed.

**Q: What algorithm is used?**

A* search. Scan all discovered nonclosed nodes for the smallest priority.

**Q: How do you explain the sample result?**

S=(0,0), G=(0,3). Expand (0,0), (0,1), (0,2), (0,3). Cell (1,0) remains OPEN. Three moves reach the goal and two intermediate cells become stars.

**Q: What is the main limitation?**

Fixed 6×6 grid; no diagonal moves.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates A* search on the supplied scenario. A* uses g plus Manhattan distance; only four-direction free-cell moves of cost 1 are allowed.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
