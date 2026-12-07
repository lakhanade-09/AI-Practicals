# PS 56  ·  Image intensity thresholds — Practical study guide

## 1. Original problem statement
A medical imaging application needs to segment an image into multiple regions based
on pixel intensity.
Develop an ACO-based image segmentation system to identify suitable intensity
thresholds.
Requirements:
• Represent candidate threshold combinations as solutions.
• Define fitness using segmentation quality.
• Allow ants to construct threshold combinations.
• Update pheromone values based on segmentation performance.
• Display the original and segmented images.
• Compare segmentation results.
Expected output: Segmented image with optimized threshold values.

## 2. Understanding the question

Two threshold genes split sixteen grayscale pixels into three classes.

**What are we trying to achieve?** Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

**Model used by the supplied program:** Use the editable 4 × 4 grayscale matrix. Two ordered thresholds split it into three classes. Maximize between-class variance, rejecting empty classes. Print the original intensities and the segmented class labels. Console prints matrices rather than actual rendered medical images.

## 3. Algorithm understanding

**Ant Colony Optimization** is used here. It reinforces successful choices using pheromone and probabilistic construction.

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
2. Initialize all pheromone values to 1.
3. For each iteration, clear deposits and construct 24 candidates.
4. For each decision dimension, sample an allowed value proportionally to its pheromone; this implementation uses no separate heuristic factor.
5. Evaluate completed candidates and retain the smallest loss/cost.
6. Deposit 1/(1+loss) on selected choices or edges; update tau=0.8*tau+deposit+0.0001.
7. Repeat and print the best candidate; incomplete edge-based candidates do not receive deposits.

## 6. Detailed code walkthrough

The C and C++ source files are standalone console implementations. The snippets below are from the supplied C file; consult the C++ source for syntax differences.

### Constants

```c
#define D 2
#define LEVELS 256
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
                memcpy(best, a, sizeof best);
            }
```

A strict improvement replaces the recorded solution; equal scores keep the earlier candidate.

### Pheromone update

```c
                tau[j][k]=.8 * tau[j][k] + deposit[j][k] + .0001;
            }
        }
    }
```

Old trail strength is reduced to 80%, deposits are added, and a small positive floor increment maintains exploration.

### Input bounds

```c
    if(!readValues(pixels, 16, 0, 255)){
        return 0;
    }
```

Read the required number of values and enforce the indicated numeric range.

### Important statements and why they are used

- `tau[j][k]=1;` — All decision values start with equal pheromone; no choice is initially preferred.
- `deposit[j][a[j]]+=1000 / (1 + loss);` — Reward the particular decision value selected at each dimension, based on the complete candidate loss.

### Source function index

`readValues()`, `readScenario()`, `unit()`, `pick()`, `choose()`, `score()`, `main()`. The entry point is `main()`; helper functions are called as required by the algorithm above.

## 7. Dry run and calculation

Pixels 8,10,12,18,9,20 fall into class 0 for the shown split; 87,94,91,99,106 into class 1; 205,210,219,227,235 into class 2.

## 8. Exact sample output

```text
Thresholds 76 117 variance 7286.31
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

The output above is the actual supplied sample result. A different valid input can produce a different result; a feasible result does not automatically prove global optimality.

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
Thresholds 62 210 variance 11110.23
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

O(G*A*(K+F)+G*T) time, where A=24 ants, K construction work, F evaluation work and T pheromone entries; O(T+D) working storage plus scenario data.

## 12. Viva questions

**Q: What does a candidate solution represent?**

Two threshold genes split sixteen grayscale pixels into three classes.

**Q: What is the objective and how are constraints handled?**

Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

**Q: What algorithm is used?**

Ant Colony Optimization. For each iteration, clear deposits and construct 24 candidates.

**Q: How do you explain the sample result?**

Pixels 8,10,12,18,9,20 fall into class 0 for the shown split; 87,94,91,99,106 into class 1; 205,210,219,227,235 into class 2.

**Q: What is the main limitation?**

Console prints matrices rather than actual rendered medical images.

**Q: How can you test a different scenario?**

Use the documented input format and compare the new output against the constraints and objective, rather than expecting the same sequence.

## 13. Conclusion

This exercise demonstrates Ant Colony Optimization on the supplied scenario. Sort thresholds; class=(pixel>lo)+(pixel>hi). Maximize between-class variance; empty class receives large loss.

[Source C](solution.c) · [Source C++](solution.cpp) · [Sample input](input.txt) · [Sample output](output.txt) · [Alternate input](input-alternate.txt) · [Alternate output](output-alternate.txt)
