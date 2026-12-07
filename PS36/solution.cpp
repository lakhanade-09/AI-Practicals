// PS 36  ·  Electric fleet delivery

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 30
#define LEVELS 101

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int batteryLimit[10];
static int customers[90];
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
    if(!readValues(batteryLimit, 10, 1, 2000)){
        return 0;
    }
    if(!readValues(customers, 90, 0, 100)){
        return 0;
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
// Decode priority genes into a stable order of customer visits.
void rankKeys(const int a[], int order[]) {
    for(int i=0;i < D;i++){
        int j=i;
        while(j && a[order[j - 1]] > a[i]){
            order[j]=order[j - 1];
            j--;
        }
        order[j]=i;
    }
}
// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int order[D];
    rankKeys(a, order);
    int total=0, excess=0;
    for(int car=0;car < 10;car++){
        int x=0, y=0, e=0;
        if(show){
            printf("EV %d: depot", car);
        }
        for(int s=0;s < 3;s++){
            int k=order[3 * car + s], nx=custom ? customers[3 * k] : 1 + (k * 7) % 12,
                ny=custom ? customers[3 * k + 1] : 1 + (k * 5) % 11;
            e+=abs(nx - x) + abs(ny - y) + (custom ? customers[3 * k + 2] : 1 + k % 3);
            x=nx;
            y=ny;
            if(show){
                printf(" %d", k + 1);
            }
        }
        e+=x + y;
        total+=e;
        int limit=custom ? batteryLimit[car] : 85;
        if(e > limit){
            excess+=e - limit;
        }
        if(show){
            printf(" depot | energy %d\n", e);
        }
    }
    if(show){
        printf("Fleet energy %d battery excess %d\n", total, excess);
    }
    if(show && excess){
        puts("Battery constraint violated: infeasible candidate");
    }
    return total + 1000000.0 * excess;
}

#define POP 16
// Maintain a population and retain the best solution across iterations.
void evolve(int iterations) {
    double x[POP][D], v[POP][D], personal[POP][D], global[D];
    double best[POP], record=1e100;
    for(int a=0;a < POP;a++){
        best[a]=1e100;
        for(int j=0;j < D;j++){
            x[a][j]=unit() * (LEVELS - 1);
            v[a][j]=unit() - .5;
        }
    }
    int gene[D];
    for(int iter=0;iter<=iterations;iter++){
        for(int a=0;a < POP;a++){
            for(int j=0;j < D;j++){
                gene[j]=(int)floor(x[a][j] + .5);
            }
            if(!a && !iter){
                puts("Initial");
                score(gene, 1);
            }
            double loss=score(gene, 0);
            if(loss < best[a]){
                best[a]=loss;
                memcpy(personal[a], x[a], sizeof global);
            }
            if(loss < record){
                record=loss;
                memcpy(global, x[a], sizeof global);
            }
        }

        // Update velocity and position using the personal and global best.
        for(int a=0;a < POP;a++){
            for(int j=0;j < D;j++){
                v[a][j]=.65 * v[a][j] + 1.5 * unit() * (personal[a][j] - x[a][j]) +
                          1.5 * unit() * (global[j] - x[a][j]);
                x[a][j]=fmax(0, fmin(LEVELS - 1, x[a][j] + v[a][j]));
            }
        }
    }
    for(int j=0;j < D;j++){
        gene[j]=(int)floor(global[j] + .5);
    }
    puts("Best found");
    score(gene, 1);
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
