// PS 56  ·  Image intensity thresholds

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 2
#define LEVELS 256

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int pixels[16];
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
    if(!readValues(pixels, 16, 0, 255)){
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

// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    int img[]={8, 10, 12, 18, 9, 20, 87, 94, 91, 99, 106, 205, 210, 219, 227, 235};
    if(custom){
        memcpy(img, pixels, sizeof img);
    }
    int lo=a[0] < a[1] ? a[0] : a[1], hi=a[0] + a[1] - lo, count[3]={0};
    double sum[3]={0}, mean=0, var=0;
    for(int j=0;j < 16;j++){
        int k=(img[j] > lo) + (img[j] > hi);
        count[k]++;
        sum[k]+=img[j];
        mean+=img[j] / 16.0;
    }
    for(int k=0;k < 3;k++){
        if(count[k]){
            var+=count[k] / 16.0 * pow(sum[k] / count[k] - mean, 2);
        }
    }
    if(show && (!count[0] || !count[1] || !count[2])){
        puts("No feasible three-class split found");
        return 1e6;
    }
    if(show){
        printf("Thresholds %d %d variance %.2f\n", lo, hi, var);
        for(int mode=0;mode < 2;mode++){
            puts(mode ? "Segmented" : "Original");
            for(int j=0;j < 16;j++){
                printf("%3d%c", mode ? (img[j] > lo) + (img[j] > hi) : img[j],
                       j % 4==3 ? '\n' : ' ');
            }
        }
    }
    return (!count[0] || !count[1] || !count[2]) ? 1e6 : 65536 - var;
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
                deposit[j][a[j]]+=1000 / (1 + loss);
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
