// PS 25  ·  Exam timetable optimization

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 10
#define LEVELS 15

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int conflict[45];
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
    if(!readValues(conflict, 45, 0, 1)){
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

static int hasConflict(int u, int v) {
    return conflict[u * (2 * D - u - 1) / 2 + v - u - 1];
}

// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int day[5]={0}, conflicts=0;
    for(int i=0;i < D;i++){
        day[a[i] / 3]++;
        for(int j=0;j < i;j++){
            if((custom ? hasConflict(j, i) : (i - j==1 || i - j==3)) && a[i]==a[j]){
                conflicts++;
            }
        }
        if(show){
            printf("Subject %d day %d slot %d\n", i, a[i] / 3 + 1, a[i] % 3 + 1);
        }
    }
    int loss=100 * conflicts;
    for(int i=0;i < 5;i++){
        loss+=abs(day[i] - 2);
    }
    if(show){
        printf("Conflicts %d fitness %.5f\n", conflicts, 1.0 / (1 + loss));
    }
    return loss;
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
