# PS 8  ·  Greedy tourist route — Practical study guide

## 1. Original problem statement
A tourist wants to visit a destination in a city from their hotel. The city contains multiple
tourist locations connected by roads with different distances.
Develop a route recommendation system using Greedy Best First Search.

## 2. Understanding the question

Locations are vertices with edge costs and estimated distances h.

**What are we trying to achieve?** Greedy search prioritizes h alone; accumulated g is used for path cost and relaxation.

**Model used by the supplied program:** Greedy search does not guarantee minimum cost.

## 3. Algorithm understanding

**Greedy Best First Search** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Locations are vertices with edge costs and estimated distances h.

## 4. Input: what we take and why

Enter n m start goal (IDs 0 to n−1), then n lower-bound distance estimates to the goal, then m undirected edges as u v positive_cost. OPEN entries show selection priority. Equal scores favor smaller IDs.

4 vertices, 4 edges, start 0, goal 3; heuristic row 2 1 2 0 maps to nodes 0–3. Each remaining row is u,v,cost.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
4 4 0 3
2 1 2 0
0 1 2
0 2 1
1 3 2
2 3 5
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

Greedy search prioritizes h alone; accumulated g is used for path cost and relaxation.

### Path relaxation

```c
            if(w[u][v] && g[u] + w[u][v] < g[v]){
                g[v]=g[u] + w[u][v];
                parent[v]=u;
                done[v]=0;
```

Compare a proposed route cost with the recorded cost and update the parent when improved.

### Important statements and why they are used

- `g[s]=0;` — The source has zero accumulated cost before any edge is traversed.
- `parent[v]=u;` — Record the predecessor whenever a better path is discovered; this is what allows route reconstruction.
- `done[v]=0;` — A previously expanded vertex can be reconsidered after an improvement.

### Source function index

`invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Node 1 has h=1 versus node 2 with h=2. Goal has h=0, so it is selected next. Route cost is 2+2=4.

## 8. Exact sample output

```text
Select 0 | OPEN 1(1.0) 2(2.0) | CLOSED 0
Select 1 | OPEN 2(2.0) 3(0.0) | CLOSED 0 1
Select 3 | OPEN 2(2.0) | CLOSED 0 1 3
Path 0 1 3 | cost 4
```

## 9. Understanding the output

Node 1 has h=1 versus node 2 with h=2. Goal has h=0, so it is selected next. Route cost is 2+2=4.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
2 1 0 1
1 0
0 1 7
```

Output:

```text
Select 0 | OPEN 1(0.0) | CLOSED 0
Select 1 | OPEN | CLOSED 0 1
Path 0 1 | cost 7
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

Locations are vertices with edge costs and estimated distances h.

**Q: What is the objective and how are constraints handled?**

Greedy search prioritizes h alone; accumulated g is used for path cost and relaxation.

**Q: What algorithm is used?**

Greedy Best First Search. Scan all discovered nonclosed nodes for the smallest priority.

**Q: How do you explain the sample result?**

Node 1 has h=1 versus node 2 with h=2. Goal has h=0, so it is selected next. Route cost is 2+2=4.

**Q: What is the main limitation?**

Greedy search does not guarantee minimum cost.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Greedy Best First Search on the supplied scenario. Greedy search prioritizes h alone; accumulated g is used for path cost and relaxation.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
