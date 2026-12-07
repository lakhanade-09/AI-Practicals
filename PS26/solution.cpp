// PS 26  ·  Electric fleet delivery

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
