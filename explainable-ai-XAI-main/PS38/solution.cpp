// PS 38  ·  Sensor coordinates

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 8
#define LEVELS 10

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int radius[1];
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
    if(!readValues(radius, 1, 1, 20)){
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

    int covered=0;
    for(int x=0;x < 10;x++){
        for(int y=0;y < 10;y++){
            for(int j=0;j < D;j+=2){
                if(hypot(x - a[j], y - a[j + 1])<=(custom ? radius[0] : 3)){
                    covered++;
                    break;
                }
            }
        }
    }
    if(show){
        printf("Sensors");
        for(int j=0;j < D;j+=2){
            printf(" (%d,%d)", a[j], a[j + 1]);
        }
        printf(" | covered %d/100 = %d%%\n", covered, covered);
    }
    return 100 - covered;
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
