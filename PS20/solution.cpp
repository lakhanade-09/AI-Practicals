// PS 20  ·  Delivery assignment

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int cap[5], load[10], lo[10], hi[10];
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Decode a vehicle and time slot; check the delivery window and total load.
    for(int value=0;value < 50;value++){
        int v=value / 10, t=value % 10, ok=t>=lo[k] && t<=hi[k];
        long long sum=load[k];
        for(int j=0;j < k;j++){
            if(choice[j] / 10==v){
                sum+=load[j];
                if(choice[j]==value){
                    ok=0;
                }
            }
        }
        if(!ok || sum > cap[v]){
            continue;
        }
        choice[k]=value;
        if(search(k + 1)){
            return 1;
        }
    }
    return 0;
}
static int invalidInput(void) {
    fputs("Invalid input: check the format and ranges in README.md.\n", stderr);
    return 1;
}

// Console input and execution for this problem.
int main(void) {
    variables=10;
    for(int i=0;i < 5;i++){
        if(!(cin >> cap[i])){
            return invalidInput();
        }
    }
    for(int i=0;i < 10;i++){
        if(!(cin >> load[i] >> lo[i] >> hi[i])){
            return invalidInput();
        }
    }
    for(int i=0;i < 5;i++){
        if(cap[i] < 0){
            return invalidInput();
        }
    }
    for(int i=0;i < 10;i++){
        if(load[i] < 0 || lo[i] < 0 || hi[i] > 9 || lo[i] > hi[i]){
            return invalidInput();
        }
    }
    // Report the first complete feasible assignment, or report failure.
    if(!search(0)){
        puts("No valid allocation");
    }
    else{
        for(int j=0;j < 10;j++){
            printf("Delivery %d vehicle %d time %d\n", j, choice[j] / 10, choice[j] % 10);
        }
    }
    return 0;
}
