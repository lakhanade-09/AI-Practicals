# PS 1  ·  Ambulance dispatch — Practical study guide

## 1. Original problem statement
Problem Title: Emergency Ambulance Dispatch using Heuristic Search
Problem Statement:
A city road network is represented as a weighted, undirected graph G = (V, E), where
vertices represent intersections with 2D GPS coordinates (xi, yi) and edges represent
roads with travel times w(u, v) in minutes. An ambulance stationed at node S must
reach an accident site at node G as quickly as possible. Implement A* Search. Show
open and closed Lists after each iteration

## 2. Understanding the question

Intersections are numbered graph vertices; w is a symmetric travel-time matrix.

**What are we trying to achieve?** Minimize sum of road times. h is Euclidean distance to goal multiplied by the smallest edge time/distance ratio.

**Model used by the supplied program:** Coordinates are planar, not a full geographic road model.

## 3. Algorithm understanding

**A* search** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: Intersections are numbered graph vertices; w is a symmetric travel-time matrix.

## 4. Input: what we take and why

Enter n m start goal (IDs 0 to n−1), then n coordinate pairs, then m undirected edges as u v positive_cost. OPEN entries show selection priority. Equal scores favor smaller IDs.

4 vertices, 4 edges, start 0, goal 3; coordinates are (0,0),(1,0),(0,1),(2,0). Each edge record is endpoint, endpoint, time.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
4 4 0 3
0 0  1 0  0 1  2 0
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

Minimize sum of road times. h is Euclidean distance to goal multiplied by the smallest edge time/distance ratio.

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

The sample scale is 1. Node 1 has g=2,h=1; node 2 has g=1,h=sqrt(5). Expand 1 first, discover goal at cost 4, then expand 2 without improving it.

## 8. Exact sample output

```text
Select 0 | OPEN 1(3.0) 2(3.2) | CLOSED 0
Select 1 | OPEN 2(3.2) 3(4.0) | CLOSED 0 1
Select 2 | OPEN 3(4.0) | CLOSED 0 1 2
Select 3 | OPEN | CLOSED 0 1 2 3
Path 0 1 3 | cost 4
```

## 9. Understanding the output

The sample scale is 1. Node 1 has g=2,h=1; node 2 has g=1,h=sqrt(5). Expand 1 first, discover goal at cost 4, then expand 2 without improving it.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
2 1 0 1
0 0 1 0
0 1 7
```

Output:

```text
Select 0 | OPEN 1(7.0) | CLOSED 0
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

Intersections are numbered graph vertices; w is a symmetric travel-time matrix.

**Q: What is the objective and how are constraints handled?**

Minimize sum of road times. h is Euclidean distance to goal multiplied by the smallest edge time/distance ratio.

**Q: What algorithm is used?**

A* search. Scan all discovered nonclosed nodes for the smallest priority.

**Q: How do you explain the sample result?**

The sample scale is 1. Node 1 has g=2,h=1; node 2 has g=1,h=sqrt(5). Expand 1 first, discover goal at cost 4, then expand 2 without improving it.

**Q: What is the main limitation?**

Coordinates are planar, not a full geographic road model.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates A* search on the supplied scenario. Minimize sum of road times. h is Euclidean distance to goal multiplied by the smallest edge time/distance ratio.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
