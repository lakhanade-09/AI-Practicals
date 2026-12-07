// PS 37  ·  Virtual machine allocation

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 20
#define LEVELS 10

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int capacities[20];
static int demands[40];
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
    if(!readValues(capacities, 20, 1, 100)){
        return 0;
    }
    if(!readValues(demands, 40, 1, 100)){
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

// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int totalCpu=0, totalRam=0, activeCpu=0, activeRam=0;
    int cpu[10]={0}, ram[10]={0}, over=0, active=0, waste=0;
    double imbalance=0;
    for(int j=0;j < D;j++){
        int c=custom ? demands[2 * j] : 1 + j % 4,
            r=custom ? demands[2 * j + 1] : 1 + (j * 3) % 4;
        cpu[a[j]]+=c;
        ram[a[j]]+=r;
        totalCpu+=c;
        totalRam+=r;
        if(show){
            printf("Task %d -> VM %d\n", j, a[j]);
        }
    }
    for(int m=0;m < 10;m++){
        int cc=custom ? capacities[2 * m] : 12, rc=custom ? capacities[2 * m + 1] : 12;
        if(cpu[m] || ram[m]){
            active++;
            activeCpu+=cc;
            activeRam+=rc;
            waste+=(int)(fmax(0, cc - cpu[m]) + fmax(0, rc - ram[m]));
        }
        over+=(int)(fmax(0, cpu[m] - cc) + fmax(0, ram[m] - rc));
        imbalance+=pow(cpu[m] - totalCpu / 10.0, 2) + pow(ram[m] - totalRam / 10.0, 2);
    }
    if(show){
        printf(
            "Active %d | CPU %.1f%% RAM %.1f%% (active pool) | imbalance %.0f | overload %d\n",
            active, 100.0 * totalCpu / activeCpu, 100.0 * totalRam / activeRam, imbalance,
            over);
    }
    if(show && over){
        puts("Capacity exceeded: infeasible candidate");
    }
    return 1e8 * over + imbalance + .1 * waste;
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
