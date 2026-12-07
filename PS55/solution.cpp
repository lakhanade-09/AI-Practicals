// PS 55  ·  Feature selection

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

// Draw the next move in proportion to its pheromone-weighted desirability.
int choose(const double weight[], int n) {
    double total=0;
    int last=-1;
    for(int i=0;i < n;i++){
        if(weight[i] > 0){
            total+=weight[i];
            last=i;
        }
    }
    double ticket=unit() * total;
    for(int i=0;i < n;i++){
        if(weight[i] > 0){
            ticket-=weight[i];
            if(ticket < 0){
                return i;
            }
        }
    }
    return last;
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

// Console input and execution for this problem.
int main(void) {
    int rounds, best[D];
    double record=1e100, tau[D][LEVELS];
    if(!readScenario(&rounds)){
        puts("Invalid input. Use: rounds [custom], followed by the documented scenario data.");
        return 1;
    }
    for(int j=0;j < D;j++){
        for(int k=0;k < LEVELS;k++){
            tau[j][k]=1;
        }
    }
    for(int iter=0;iter < rounds;iter++){
        double deposit[D][LEVELS]={0};
        // Construct complete candidates, then reinforce successful choices.
        for(int ant=0;ant < 24;ant++){
            int a[D];
            for(int j=0;j < D;j++){
                a[j]=choose(tau[j], LEVELS);
            }
            double loss=score(a, 0);
            if(loss < record){
                record=loss;
                memcpy(best, a, sizeof best);
            }
            for(int j=0;j < D;j++){
                deposit[j][a[j]]+=1 / (1 + loss);
            }
        }
        for(int j=0;j < D;j++){
            for(int k=0;k < LEVELS;k++){
                tau[j][k]=.8 * tau[j][k] + deposit[j][k] + .0001;
            }
        }
    }
    score(best, 1);
    return 0;
}
