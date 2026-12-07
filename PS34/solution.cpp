// PS 34  ·  Wireless sensor placement

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 9
#define LEVELS 2

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int radii[2];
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
    if(!readValues(radii, 2, 1, 20)){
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

    int n=0, covered=0, overlap=0, link[D]={0};
    for(int j=0;j < D;j++){
        if(a[j]){
            if(!n){
                link[j]=1;
            }
            n++;
        }
    }
    for(int k=0;k < D;k++){
        for(int i=0;i < D;i++){
            if(link[i]){
                for(int j=0;j < D;j++){
                    if(a[j] && hypot(3 * (i % 3 - j % 3), 3 * (i / 3 - j / 3)) <=
                                   (custom ? radii[1] : 5)){
                        link[j]=1;
                    }
                }
            }
        }
    }
    int disconnected=0;
    for(int j=0;j < D;j++){
        if(a[j] && !link[j]){
            disconnected++;
        }
    }
    for(int x=0;x < 9;x++){
        for(int y=0;y < 9;y++){
            int count=0;
            for(int j=0;j < D;j++){
                if(a[j] && hypot(x - (1 + 3 * (j % 3)), y - (1 + 3 * (j / 3))) <=
                               (custom ? radii[0] : 3)){
                    count++;
                }
            }
            covered+=count > 0;
            if(count > 1){
                overlap+=count - 1;
            }
        }
    }
    if(show){
        printf("Sites");
        for(int j=0;j < D;j++){
            if(a[j]){
                printf(" (%d,%d)", 1 + 3 * (j % 3), 1 + 3 * (j / 3));
            }
        }
        printf(" | coverage %.1f%% | sensors %d\n", 100.0 * covered / 81, n);
    }
    return 81 - covered + .4 * n + .03 * overlap + 100 * disconnected;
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
