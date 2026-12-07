// PS 58  ·  Ant-colony exam timetable

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 6
#define LEVELS 3

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int conflict[15];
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
    if(!readValues(conflict, 15, 0, 1)){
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

static int hasConflict(int u, int v) {
    return conflict[u * (2 * D - u - 1) / 2 + v - u - 1];
}

// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int conflicts=0;
    for(int j=0;j < D;j++){
        for(int k=0;k < j;k++){
            if((custom ? hasConflict(k, j) : j - k<=2) && a[j]==a[k]){
                conflicts++;
            }
        }
        if(show){
            printf("Subject %d slot %d\n", j, a[j] + 1);
        }
    }
    if(show){
        printf("Conflicts %d\n", conflicts);
    }
    return conflicts;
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
