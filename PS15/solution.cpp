// PS 15  ·  Classroom capacity

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int sizes[64], cap[64], rooms;
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Check seats first, then reserve each room for at most one course.
    for(int value=0;value < rooms;value++){
        if(sizes[k] > cap[value]){
            continue;
        }
        int used=0;
        for(int j=0;j < k;j++){
            if(choice[j]==value){
                used=1;
            }
        }
        if(used){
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
    if(!(cin >> variables >> rooms)){
        return invalidInput();
    }
    if(variables < 1 || variables > 64 || rooms < 1 || rooms > 64){
        return invalidInput();
    }
    for(int i=0;i < variables;i++){
        if(!(cin >> sizes[i])){
            return invalidInput();
        }
    }
    for(int i=0;i < rooms;i++){
        if(!(cin >> cap[i])){
            return invalidInput();
        }
    }
    for(int i=0;i < variables;i++){
        if(sizes[i]<=0){
            return invalidInput();
        }
    }
    for(int i=0;i < rooms;i++){
        if(cap[i]<=0){
            return invalidInput();
        }
    }
    if(variables > rooms || !search(0)){
        puts("No valid allocation");
    }
    else{
        for(int i=0;i < variables;i++){
            printf("Course %d room %d\n", i + 1, choice[i] + 1);
        }
    }
    return 0;
}
