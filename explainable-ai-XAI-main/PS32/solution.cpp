// PS 32  ·  Feature selection

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 20
#define LEVELS 2

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int rows[756];
static int readValues(int values[], int count, int low, int high) {
    for(int j=0;j < count;j++){
        if(!(cin >> values[j])){
            return 0;
        }
        if(values[j] < low || values[j] > high){
            return 0;
        }
    }
    return 1;
}
static int readScenario(int *rounds) {
    char header[128], mode[16], extra;
    if(!fgets(header, sizeof header, stdin)){
        return 0;
    }
    int tokens=sscanf(header, "%d %15s %c", rounds, mode, &extra);
    if(tokens < 1 || *rounds < 1 || *rounds > 500 || tokens > 2){
        return 0;
    }
    if(tokens==1){
        return 1;
    }
    if(strcmp(mode, "custom")!=0){
        return 0;
    }
    custom=1;
    if(!readValues(rows, 756, 0, 100)){
        return 0;
    }
    for(int r=0;r < 36;r++){
        if(rows[21 * r + 20] < 0 || rows[21 * r + 20] > 1){
            return 0;
        }
    }
    return 1;
}
// Fixed seed keeps the console example reproducible.
unsigned seed=17;
double unit(void) {
    seed=1664525u * seed + 1013904223u;
    return (seed >> 8) / 16777216.0;
}
int pick(int n) {
    return (int)(unit() * n);
}

// A fixed synthetic binary classification dataset: 24 train rows, 12 validation.
int feature(int row, int col) {
    if(custom){
        return rows[21 * row + col];
    }
    if(col==0){
        return row % 2;
    }
    unsigned z=(unsigned)(row + 1) * 2654435761u ^ (unsigned)(col + 1) * 2246822519u;
    z ^= z >> 15;
    z*=2246822519u;
    return (z >> 28) & 7;
}
// Predict held-out labels using the closest training row on selected features.
int correct(const int mask[]) {
    int hits=0;
    for(int t=24;t < 36;t++){
        int best=999999, label=0;
        for(int r=0;r < 24;r++){
            int d=0;
            for(int j=0;j < D;j++){
                if(mask[j]){
                    int delta=feature(r, j) - feature(t, j);
                    d+=delta * delta;
                }
            }
            if(d < best){
                best=d;
                label=custom ? rows[21 * r + 20] : r % 2;
            }
        }
        hits+=label==(custom ? rows[21 * t + 20] : t % 2);
    }
    return hits;
}
// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int n=0, all[D];
    for(int j=0;j < D;j++){
        n+=a[j];
        all[j]=1;
    }
    int hits=correct(a);
    if(show){
        printf("Mask ");
        for(int j=0;j < D;j++){
            printf("%d", a[j]);
        }
        printf(" | features %d | validation %.1f%% | all features %.1f%%\n", n,
               100.0 * hits / 12, 100.0 * correct(all) / 12);
    }
    return n ? 12 - hits + .02 * n : 99;
}

#define POP 16
// Maintain a population and retain the best solution across iterations.
void evolve(int generations) {
    int pop[POP][D], next[POP][D], best[D];
    double record=1e100;
    for(int a=0;a < POP;a++){
        for(int j=0;j < D;j++){
            pop[a][j]=pick(LEVELS);
        }
    }
    puts("Initial");
    score(pop[0], 1);
    for(int iter=0;iter<=generations;iter++){
        // Evaluate the current generation before selecting parents.
        double loss[POP];
        for(int a=0;a < POP;a++){
            loss[a]=score(pop[a], 0);
            if(loss[a] < record){
                record=loss[a];
                memcpy(best, pop[a], sizeof best);
            }
        }

        // Keep the strongest candidate unchanged (elitism).
        memcpy(next[0], best, sizeof best);
        for(int a=1;a < POP;a++){
            int p=pick(POP), q=pick(POP), r=pick(POP), s=pick(POP);
            if(loss[q] < loss[p]){
                p=q;
            }
            if(loss[s] < loss[r]){
                r=s;
            }
            int cut=pick(D);
            for(int j=0;j < D;j++){
                next[a][j]=j < cut ? pop[p][j] : pop[r][j];
                if(unit() < .12){
                    next[a][j]=pick(LEVELS);
                }
            }
        }
        memcpy(pop, next, sizeof pop);
    }
    puts("Best found");
    score(best, 1);
}

// Console input and execution for this problem.
int main(void) {
    int rounds;
    if(!readScenario(&rounds)){
        puts("Invalid input. Use: rounds [custom], followed by the documented scenario data.");
        return 1;
    }
    evolve(rounds);
    return 0;
}
