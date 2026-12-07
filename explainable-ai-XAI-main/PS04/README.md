# PS 4  ·  Hospital delivery robot — Practical study guide

## 1. Original problem statement
A delivery robot operates inside a hospital and must transport medicines from the
pharmacy to a patient's room. The hospital consists of interconnected locations such
as wards, corridors, lifts and reception areas.
Implement BFS and DFS to find a route between the pharmacy and the patient's room.
Requirements:
• Model hospital locations as graph nodes.
• Implement BFS and DFS.
• Display the visited locations and final route.
• Compare the number of nodes explored by both algorithms.

## 2. Understanding the question

An undirected adjacency matrix represents buildings, hospital locations or water junctions.

**What are we trying to achieve?** BFS uses a FIFO queue; DFS uses recursive depth-first exploration. Parent links recover a route.

**Model used by the supplied program:** BFS guarantees fewest edges, not weighted travel cost. DFS may stop before exploring every reachable node.

## 3. Algorithm understanding

**BFS and DFS** is used here. It searches or constructs a valid solution by applying the rules of the problem.

The representation is important: An undirected adjacency matrix represents buildings, hospital locations or water junctions.

## 4. Input: what we take and why

Enter n m start goal, then m undirected pairs. IDs represent buildings or junctions. Count a visit when BFS dequeues or DFS enters a node. Scan neighbors in ascending order.

6 vertices, 5 edges, start 0, goal 4. Each pair is a two-way connection; node 5 has no edge.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
6 5 0 4
0 1
1 2
2 4
0 3
3 4
```

## 5. Step-by-step solution

1. Read edges into a symmetric adjacency matrix.
2. Clear visited state and initialize source parent.
3. BFS marks nodes when enqueued and visits them when dequeued.
4. DFS marks a node on entry and recursively visits unvisited neighbors until goal.
5. Recover routes using parent links and count edges; compare traversal results.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Scenario-specific evaluation

BFS uses a FIFO queue; DFS uses recursive depth-first exploration. Parent links recover a route.

### BFS queue

```c
                int u=q[head++];
                printf(" %d", u);
                count++;
                if(u==t){
```

Remove the oldest queued node, ensuring breadth-first traversal.

### Important statements and why they are used

- `parent[v]=u;` — Record the predecessor whenever a better path is discovered; this is what allows route reconstruction.
- `seen[v]=1;` — Mark the vertex before adding it to the queue, preventing duplicate enqueues.

### Source function index

`dfs()`, `route()`, `invalidInput()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

From 0, BFS queues 1 and 3, then discovers 2 and 4. It visits 0,1,3,2,4 and returns 0–3–4. DFS follows 0–1–2–4 first. Node 5 is isolated.

## 8. Exact sample output

```text
BFS visits 0 1 3 2 4 | explored 5 | route 0 3 4 | edges 2
DFS visits 0 1 2 4 | explored 4 | route 0 1 2 4 | edges 3
BFS guarantees the fewest edges.
```

## 9. Understanding the output

From 0, BFS queues 1 and 3, then discovers 2 and 4. It visits 0,1,3,2,4 and returns 0–3–4. DFS follows 0–1–2–4 first. Node 5 is isolated.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
3 1 0 2
0 1
```

Output:

```text
BFS visits 0 1 | explored 2 | No route
DFS visits 0 1 | explored 2 | No route
BFS guarantees the fewest edges.
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O(V²) time and O(V²) space with the adjacency matrix; queue/recursion uses O(V).

## 12. Viva questions

**Q: What does a candidate solution represent?**

An undirected adjacency matrix represents buildings, hospital locations or water junctions.

**Q: What is the objective and how are constraints handled?**

BFS uses a FIFO queue; DFS uses recursive depth-first exploration. Parent links recover a route.

**Q: What algorithm is used?**

BFS and DFS. BFS marks nodes when enqueued and visits them when dequeued.

**Q: How do you explain the sample result?**

From 0, BFS queues 1 and 3, then discovers 2 and 4. It visits 0,1,3,2,4 and returns 0–3–4. DFS follows 0–1–2–4 first. Node 5 is isolated.

**Q: What is the main limitation?**

BFS guarantees fewest edges, not weighted travel cost. DFS may stop before exploring every reachable node.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates BFS and DFS on the supplied scenario. BFS uses a FIFO queue; DFS uses recursive depth-first exploration. Parent links recover a route.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
