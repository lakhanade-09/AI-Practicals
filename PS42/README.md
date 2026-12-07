# PS 42  ·  Solar tilt — Practical study guide

## 1. Original problem statement
A solar power plant wants to maximize electricity generation by selecting suitable tilt
angles for its solar panels.
Develop a PSO-based optimization system to determine the optimal tilt angle under
specified sunlight conditions.
Requirements:
• Represent each particle as a candidate tilt angle.
• Define fitness using estimated solar energy generation.
• Set minimum and maximum tilt angle constraints.
• Implement PSO.
• Compare energy generation at the initial and optimized angles.
Expected output: Optimal solar panel tilt angle and maximum estimated energy
generation.

## 2. Understanding the question

One continuous particle coordinate represents panel tilt in degrees.

**What are we trying to achieve?** Maximize peak*cos((tilt−zenith)*pi/180) within mechanical bounds.

**Model used by the supplied program:** Aligned azimuth and fixed sunlight; no weather or annual generation model.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: One continuous particle coordinate represents panel tilt in degrees.

## 4. Input: what we take and why

On one line enter solar zenith in degrees (0–90). Optionally enter all four additional values: minimum tilt, maximum tilt, peak energy in kWh and PSO iterations (1–500). Defaults: 0°, 90°, 5 kWh and 40 iterations. Zenith is measured from vertical.

A single zenith angle uses default bounds 0–90, peak 5 and 40 iterations; five values override these defaults.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Sample input (`input.txt`)

```text
20
```

## 5. Step-by-step solution

1. Read zenith and optional bounds, peak energy and iteration count.
2. Initialize 20 particles evenly across the allowed tilt interval, with small random velocities.
3. Evaluate energy and initialize personal and global best.
4. Update velocity using inertia 0.65 and attraction coefficients 1.5,1.5.
5. Clamp new tilt to bounds; update personal and global best if energy increases.
6. Print initial and optimized tilt and energy.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Scenario-specific evaluation

Maximize peak*cos((tilt−zenith)*pi/180) within mechanical bounds.


### Source function index

`energy()`, `uniform()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Sample zenith 20°, default peak 5 kWh. Initial best 18.95° gives 4.9992 kWh; optimized 20° gives cos(0)*5=5.0000.

## 8. Exact sample output

```text
Initial best: 18.95 degrees | 4.9992 kWh
Optimized tilt: 20.00 degrees | 5.0000 kWh
```

## 9. Understanding the output

Sample zenith 20°, default peak 5 kWh. Initial best 18.95° gives 4.9992 kWh; optimized 20° gives cos(0)*5=5.0000.

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

### Alternate case

Input:

```text
40 0 30 8 40
```

Output:

```text
Initial best: 30.00 degrees | 7.8785 kWh
Optimized tilt: 30.00 degrees | 7.8785 kWh
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O(P*G) time and O(P) space for P particles and G iterations.

## 12. Viva questions

**Q: What does a candidate solution represent?**

One continuous particle coordinate represents panel tilt in degrees.

**Q: What is the objective and how are constraints handled?**

Maximize peak*cos((tilt−zenith)*pi/180) within mechanical bounds.

**Q: What algorithm is used?**

Particle Swarm Optimization. Evaluate energy and initialize personal and global best.

**Q: How do you explain the sample result?**

Sample zenith 20°, default peak 5 kWh. Initial best 18.95° gives 4.9992 kWh; optimized 20° gives cos(0)*5=5.0000.

**Q: What is the main limitation?**

Aligned azimuth and fixed sunlight; no weather or annual generation model.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Maximize peak*cos((tilt−zenith)*pi/180) within mechanical bounds.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
