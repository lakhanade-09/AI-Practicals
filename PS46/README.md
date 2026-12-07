# PS 46  ·  Image intensity thresholds — Practical study guide

## 1. Original problem statement
A medical imaging application needs to segment an image into different regions based
on pixel intensity.
Develop a PSO-based image segmentation system to identify optimal intensity
thresholds.
Requirements:
• Represent each particle as a set of image segmentation thresholds.
• Define fitness using Otsu's between-class variance or another suitable
segmentation objective.
• Implement particle position and velocity updates.
• Identify optimal thresholds.
• Compare the original image and segmented image.
Expected output: Segmented image and optimal threshold values.

## 2. Understanding the question

Two threshold genes split sixteen grayscale pixels into three classes.

**What are we trying to achieve?** Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

**Model used by the supplied program:** Use the editable 4 × 4 grayscale matrix. Two ordered thresholds split it into three classes. Maximize between-class variance, rejecting empty classes. Print the original intensities and the segmented class labels. Console prints matrices rather than actual rendered medical images.

## 3. Algorithm understanding

**Particle Swarm Optimization** is used here. It uses personal and swarm experience to move candidate solutions.

The representation is important: Two threshold genes split sixteen grayscale pixels into three classes.

## 4. Input: what we take and why

First line: iterations (1–500), optionally followed on that same line by the word custom. A count alone runs the reference dataset. In custom mode enter the following data on subsequent lines. Sixteen pixel intensities (0–255), in row-major order for the 4 × 4 image. Use at least three different intensities for three segments.

16 intensities in row-major order, each 0–255; these are pixels, not thresholds.

The scenario values are required because the solver must evaluate the actual constraints and objective, rather than assuming every candidate is equally good.

### Numeric input checks in the C source

| Array | Number of values | Inclusive range |
|---|---:|---|
| `pixels` | 16 | 0 to 255 |

Additional structural checks in `readScenario` may also apply.

### Sample input (`input.txt`)

```text
20 custom
8 10 12 18
9 20 87 94
91 99 106 205
210 219 227 235
```

## 5. Step-by-step solution

1. Read iteration count and scenario.
2. Initialize 16 particles, velocities and best losses.
3. Decode positions into integer genes and evaluate score().
4. Update personal best and global best whenever loss decreases.
5. Update v = 0.65*v + 1.5*r1*(pBest−x) + 1.5*r2*(gBest−x).
6. Update x=x+v and clamp to the gene range; round for evaluation.
7. Repeat and decode the global best for final printing.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define D 2
#define LEVELS 256
#define POP 16
```

These constants fix array dimensions, population sizes or iteration budgets as applicable. D is the candidate dimension, LEVELS the number of gene values, POP the population size and N the problem size where defined.

### Scenario-specific evaluation

Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

```c
double score(const int a[], int show) {

    int img[]={8, 10, 12, 18, 9, 20, 87, 94, 91, 99, 106, 205, 210, 219, 227, 235};
    if(custom){
        memcpy(img, pixels, sizeof img);
    }
    int lo=a[0] < a[1] ? a[0] : a[1], hi=a[0] + a[1] - lo, count[3]={0};
    double sum[3]={0}, mean=0, var=0;
    for(int j=0;j < 16;j++){
        int k=(img[j] > lo) + (img[j] > hi);
        count[k]++;
        sum[k]+=img[j];
        mean+=img[j] / 16.0;
    }
    for(int k=0;k < 3;k++){
        if(count[k]){
            var+=count[k] / 16.0 * pow(sum[k] / count[k] - mean, 2);
        }
    }
    if(show && (!count[0] || !count[1] || !count[2])){
        puts("No feasible three-class split found");
        return 1e6;
    }
    if(show){
        printf("Thresholds %d %d variance %.2f\n", lo, hi, var);
        for(int mode=0;mode < 2;mode++){
            puts(mode ? "Segmented" : "Original");
            for(int j=0;j < 16;j++){
                printf("%3d%c", mode ? (img[j] > lo) + (img[j] > hi) : img[j],
                       j % 4==3 ? '\n' : ' ');
            }
        }
    }
    return (!count[0] || !count[1] || !count[2]) ? 1e6 : 65536 - var;
}
```

Read the loop as a decoder: each gene determines a choice, the scenario data determine its contribution, and the return value is the quantity minimized. Printed metrics may differ from the internal loss when penalties or transformations are used.

### Input and validation

```c
    if(!readScenario(&rounds)){
        puts("Invalid input. Use: rounds [custom], followed by the documented scenario data.");
        return 1;
    }
```

Reads the scenario before optimization; invalid data exits instead of entering the solver.

### Candidate evaluation

```c
double score(const int a[], int show) {

    int img[]={8, 10, 12, 18, 9, 20, 87, 94, 91, 99, 106, 205, 210, 219, 227, 235};
    if(custom){
```

The score function converts a candidate into the scenario-specific loss described above. The show flag enables console reporting.

### Best-so-far tracking

```c
            if(loss < record){
                record=loss;
                memcpy(global, x[a], sizeof global);
            }
```

A strict improvement replaces the recorded solution; equal scores keep the earlier candidate.

### Velocity update

```c
                v[a][j]=.65 * v[a][j] + 1.5 * unit() * (personal[a][j] - x[a][j]) +
                          1.5 * unit() * (global[j] - x[a][j]);
                x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));
            }
```

Combines inertia, attraction to personal best and attraction to global best.

### Input bounds

```c
    if(!readValues(pixels, 16, 0, 255)){
        return 0;
    }
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `gene[j]=(int)floor(x[a][j] + .5);` — Round the continuous particle coordinate to the nearest integer for the discrete scenario decoder.
- `if(loss < best[a]){` — Update the personal best only when this particle improves its previous record.
- `memcpy(global, x[a], sizeof global);` — Save the position of the best particle found by the entire swarm.
- `x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));` — Clamp the new particle coordinate to its legal range so rounding cannot create an invalid gene.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `score()`, `evolve()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Pixels 8,10,12,18,9,20 fall into class 0 for the shown split; 87,94,91,99,106 into class 1; 205,210,219,227,235 into class 2.

## 8. Exact sample output

```text
Initial
Thresholds 62 117 variance 7286.31
Original
  8  10  12  18
  9  20  87  94
 91  99 106 205
210 219 227 235
Segmented
  0   0   0   0
  0   0   1   1
  1   1   1   2
  2   2   2   2
Best found
Thresholds 62 117 variance 7286.31
Original
  8  10  12  18
  9  20  87  94
 91  99 106 205
210 219 227 235
Segmented
  0   0   0   0
  0   0   1   1
  1   1   1   2
  2   2   2   2
```

## 9. Understanding the output

Pixels 8,10,12,18,9,20 fall into class 0 for the shown split; 87,94,91,99,106 into class 1; 205,210,219,227,235 into class 2.

`Initial` is the first candidate shown, not necessarily the best of the initial population. `Best found` is the lowest-loss candidate encountered, not a mathematical proof of optimality.

### Alternate case

Input:

```text
20 custom
0 0 0 0
0 128 128 128
128 128 255 255
255 255 255 255
```

Output:

```text
Initial
No feasible three-class split found
Best found
Thresholds 40 130 variance 11110.23
Original
  0   0   0   0
  0 128 128 128
128 128 255 255
255 255 255 255
Segmented
  0   0   0   0
  0   1   1   1
  1   1   2   2
  2   2   2   2
```

## 10. Compile and run

```sh
gcc -std=c11 solution.c -lm -o lab_c
./lab_c < input.txt
g++ -std=c++17 solution.cpp -o lab_cpp
./lab_cpp < input.txt
```

## 11. Complexity

O((G+1)*P*(D+F)) time; O(P*D) swarm storage plus scenario/evaluation arrays.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Two threshold genes split sixteen grayscale pixels into three classes.

**Q: What is the objective and how are constraints handled?**

Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

**Q: What algorithm is used?**

Particle Swarm Optimization. Decode positions into integer genes and evaluate score().

**Q: How do you explain the sample result?**

Pixels 8,10,12,18,9,20 fall into class 0 for the shown split; 87,94,91,99,106 into class 1; 205,210,219,227,235 into class 2.

**Q: What is the main limitation?**

Console prints matrices rather than actual rendered medical images.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Particle Swarm Optimization on the supplied scenario. Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
