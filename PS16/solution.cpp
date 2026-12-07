// PS 16  ·  Hospital shifts

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int mask[64], minimum[3];
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Prune assignments if the remaining employees cannot cover missing shifts.
    for(int value=0;value < 3;value++){
        if(!(mask[k] & (1 << value))){
            continue;
        }
        int cnt[3]={0};
        cnt[value]++;
        for(int j=0;j < k;j++){
            cnt[choice[j]]++;
        }
        int missing=0;
        for(int j=0;j < 3;j++){
            if(cnt[j] < minimum[j]){
                missing+=minimum[j] - cnt[j];
            }
        }
        if(missing > variables - k - 1){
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
    if(!(cin >> variables)){
        return invalidInput();
    }
    if(variables < 1 || variables > 64){
        return invalidInput();
    }
    for(int j=0;j < 3;j++){
        if(!(cin >> minimum[j])){
            return invalidInput();
        }
    }
    for(int j=0;j < variables;j++){
        if(!(cin >> mask[j])){
            return invalidInput();
        }
    }
    for(int j=0;j < 3;j++){
        if(minimum[j] < 0 || minimum[j] > 1000000){
            return invalidInput();
        }
    }
    for(int j=0;j < variables;j++){
        if(mask[j] < 0 || mask[j] > 7){
            return invalidInput();
        }
    }
    // Report the first complete feasible assignment, or report failure.
    if(!search(0)){
        puts("No valid allocation");
    }
    else{
        const char *s[]={"morning", "afternoon", "night"};
        for(int j=0;j < variables;j++){
            printf("Employee %d %s\n", j + 1, s[choice[j]]);
        }
    }
    return 0;
}
