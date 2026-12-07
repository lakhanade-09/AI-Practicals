// PS 27  ·  Production makespan

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 5
#define LEVELS 5

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int release[3];
static int operations[30];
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
    if(!readValues(release, 3, 0, 100)){
        return 0;
    }
    if(!readValues(operations, 30, 0, 100)){
        return 0;
    }
    for(int j=0;j < 30;j+=2){
        if(operations[j] > 2 || operations[j + 1] < 1){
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

// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int ready[]={0, 1, 0}, end=0;
    if(custom){
        memcpy(ready, release, sizeof ready);
    }
    for(int j=0;j < D;j++){
        int k=a[j], t=0;
        for(int op=0;op < 3;op++){
            int idx=2 * (3 * k + op);
            int m=custom ? operations[idx] : (k + op) % 3,
                d=custom ? operations[idx + 1] : 1 + (k * 2 + op) % 5;
            if(t < ready[m]){
                t=ready[m];
            }
            if(show){
                printf("Product %d machine %d [%d,%d)\n", k, m, t, t + d);
            }
            t+=d;
            ready[m]=t;
            if(t > end){
                end=t;
            }
        }
    }
    if(show){
        printf("Makespan %d\n", end);
    }
    return end;
}

#define POP 16
// Maintain a population and retain the best solution across iterations.
void evolve(int generations) {
    int pop[POP][D], next[POP][D], best[D];
    double record=1e100;
    for(int a=0;a < POP;a++){
        for(int j=0;j < D;j++){
            pop[a][j]=j;
        }
        for(int j=D - 1;j > 0;j--){
            int k=pick(j + 1), v=pop[a][j];
            pop[a][j]=pop[a][k];
            pop[a][k]=v;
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
            // Order crossover: retain a segment and fill gaps in parent order.
            int lo=pick(D), hi=pick(D), used[D]={0};
            if(lo > hi){
                int tmp=lo;
                lo=hi;
                hi=tmp;
            }
            for(int j=lo;j<=hi;j++){
                next[a][j]=pop[p][j];
                used[pop[p][j]]=1;
            }
            int out=(hi + 1) % D;
            for(int j=0;j < D;j++){
                int z=pop[r][(hi + 1 + j) % D];
                if(!used[z]){
                    next[a][out]=z;
                    out=(out + 1) % D;
                }
            }
            if(unit() < .25){
                int j=pick(D), k=pick(D), z=next[a][j];
                next[a][j]=next[a][k];
                next[a][k]=z;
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
