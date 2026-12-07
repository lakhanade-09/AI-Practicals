// PS 53  ·  ACO electric vehicle route

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;

// Scenario input. A plain iteration count selects the reference instance.
static int custom;
static int matrix[49];
static int capacity[1];
static int station[7];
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
    if(!readValues(matrix, 49, 0, 1000)){
        return 0;
    }
    if(!readValues(capacity, 1, 1, 1000)){
        return 0;
    }
    if(!readValues(station, 7, 0, 1)){
        return 0;
    }
    for(int u=0;u < 7;u++){
        for(int v=0;v < 7;v++){
            if(matrix[u * 7 + v]!=matrix[v * 7 + u] || (u==v && matrix[u * 7 + v])){
                return 0;
            }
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

#define N 7
double tau[N + 1][N + 1];
int cost[N + 1][N + 1];
// Console input and execution for this problem.
int main(void) {
    int rounds;
    if(!readScenario(&rounds)){
        puts("Invalid input. Use: rounds [custom], followed by the documented scenario data.");
        return 1;
    }
    for(int u=0;u < N;u++){
        for(int v=u + 1;v < N && v<=u + 2;v++){
            cost[u][v]=cost[v][u]=1 + (u + 2 * v) % 5;
        }
    }
    if(custom){
        for(int u=0;u < N;u++){
            for(int v=0;v < N;v++){
                cost[u][v]=matrix[u * N + v];
            }
        }
    }
    for(int u=0;u<=N;u++){
        for(int v=0;v<=N;v++){
            tau[u][v]=1;
        }
    }
    int best=999999, bfrom[N + 1], bto[N + 1], bn=0;
    for(int iter=0;iter < rounds;iter++){
        double deposit[N + 1][N + 1]={0};
        // Construct complete candidates, then reinforce successful choices.
        for(int ant=0;ant < 24;ant++){
            int from[N + 1], to[N + 1], length=0, seen[N]={0}, u=0, total=0;
            seen[0]=1;
            int battery=custom ? capacity[0] : 9;
            while(u!=N - 1){
                double weight[(N + 1) * N]={0};
                for(int src=0;src<=N;src++){
                    for(int v=0;v < N;v++){
                        if(!(src==u && cost[src][v]) || seen[v]){
                            continue;
                        }
                        if(cost[src][v] > battery){
                            continue;
                        }
                        double eta=1.0 / cost[src][v];
                        weight[src * N + v]=tau[src][v] * eta * eta;
                    }
                }
                int e=choose(weight, (N + 1) * N);
                if(e < 0){
                    break;
                }
                int src=e / N, v=e % N;
                from[length]=src;
                to[length++]=v;
                seen[v]=1;
                total+=cost[src][v];
                battery-=cost[src][v];
                if(custom ? station[v] : (v==2 || v==4)){
                    battery=custom ? capacity[0] : 9;
                }
                u=v;
            }
            if(!(u==N - 1)){
                continue;
            }

            if(total < best){
                best=total;
                bn=length;
                memcpy(bfrom, from, length * sizeof(int));
                memcpy(bto, to, length * sizeof(int));
            }
            for(int k=0;k < length;k++){
                deposit[from[k]][to[k]]+=1.0 / (1 + total);
            }
        }
        // Evaporate old trail strength and add this iteration’s deposits.
        for(int u=0;u<=N;u++){
            for(int v=0;v < N;v++){
                tau[u][v]=.8 * tau[u][v] + deposit[u][v] + .0001;
            }
        }
    }
    if(!bn){
        puts("No feasible solution found");
        return 0;
    }
    printf("Route 0");
    for(int k=0;k < bn;k++){
        printf(" %d", bto[k]);
    }
    puts("");
    printf("Distance %d\n", best);
    printf("Recharge at");
    for(int k=0;k < bn;k++){
        if(custom ? station[bto[k]] : (bto[k]==2 || bto[k]==4)){
            printf(" %d", bto[k]);
        }
    }
    puts("");
    return 0;
}
