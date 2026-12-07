// PS 43  ·  Neural network hyperparameters

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define D 4
#define LEVELS 4

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int samples[108];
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
    if(!readValues(samples, 108, -100, 100)){
        return 0;
    }
    for(int r=0;r < 36;r++){
        if(samples[3 * r + 2] < 0 || samples[3 * r + 2] > 1){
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

// Two inputs, one or two tanh hidden layers, and a sigmoid output.
// Train with mini-batches, then evaluate on the separate validation rows.
double validate(double lr, int layers, int width, int batch) {
    double w[3][5][6]={0};
    int sizes[]={2, width, width, 1};
    sizes[layers + 1]=1;
    for(int l=0;l<=layers;l++){
        for(int j=0;j < sizes[l + 1];j++){
            for(int k=0;k<=sizes[l];k++){
                w[l][j][k]=.35 * sin(1 + 7 * l + 3 * j + 5 * k);
            }
        }
    }
    int hits=0;
    double loss=0;
    for(int epoch=0;epoch<=12;epoch++){
        double grad[3][5][6]={0};
        int test=epoch==12, n=test ? 12 : 24;
        for(int row=0;row < n;row++){
            int id=test ? 24 + row : row;
            double z[4][5]={0}, delta[4][5]={0};
            z[0][0]=((id * 7) % 17 - 8) / 8.0;
            z[0][1]=((id * 11) % 19 - 9) / 9.0;
            if(custom){
                z[0][0]=samples[3 * id] / 100.0;
                z[0][1]=samples[3 * id + 1] / 100.0;
            }
            int label=custom ? samples[3 * id + 2] : z[0][0] + .7 * z[0][1] > 0;
            for(int l=0;l<=layers;l++){
                for(int j=0;j < sizes[l + 1];j++){
                    double sum=w[l][j][sizes[l]];
                    for(int k=0;k < sizes[l];k++){
                        sum+=w[l][j][k] * z[l][k];
                    }
                    z[l + 1][j]=l==layers ? 1 / (1 + exp(-sum)) : tanh(sum);
                }
            }
            double pred=z[layers + 1][0];
            if(test){
                hits+=((pred>=.5)==label);
                loss-=log(label ? pred : 1 - pred);
                continue;
            }
            delta[layers + 1][0]=pred - label;
            for(int l=layers;l>=0;l--){
                for(int j=0;j < sizes[l + 1];j++){
                    double d=delta[l + 1][j];
                    grad[l][j][sizes[l]]+=d;
                    for(int k=0;k < sizes[l];k++){
                        grad[l][j][k]+=d * z[l][k];
                        delta[l][k]+=d * w[l][j][k] * (1 - z[l][k] * z[l][k]);
                    }
                }
            }
            if((row + 1) % batch==0){
                for(int l=0;l<=layers;l++){
                    for(int j=0;j < sizes[l + 1];j++){
                        for(int k=0;k<=sizes[l];k++){
                            w[l][j][k]-=lr * grad[l][j][k] / batch;
                            grad[l][j][k]=0;
                        }
                    }
                }
            }
        }
    }
    return (12 - hits) + loss / 1200;
}
// Evaluate one candidate against this scenario. Smaller loss is better.
double score(const int a[], int show) {

    double lr=.04 * (1 + a[0]);
    int layers=1 + a[1] % 2, width=2 + a[2], batch=1 << a[3];
    double error=validate(lr, layers, width, batch);
    if(show){
        printf("LR %.2f | layers %d | neurons %d | batch %d | validation %.1f%%\n", lr, layers,
               width, batch, 100 * (12 - floor(error)) / 12);
    }
    return error;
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
