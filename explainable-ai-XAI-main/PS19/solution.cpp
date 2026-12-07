// PS 19  ·  Job-shop scheduling

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int job[64], machine[64], dur[64], horizon;
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Reject machine overlap and preserve the operation order for each job.
    for(int value=0;value < horizon;value++){
        int ok=dur[k]<=horizon - value;
        for(int j=0;j < k;j++){
            int finish=choice[j] + dur[j];
            if(job[k]==job[j] && value < finish){
                ok=0;
            }
            if(machine[k]==machine[j] && value < finish && choice[j] < value + dur[k]){
                ok=0;
            }
        }
        if(!ok){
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
    if(!(cin >> variables >> horizon)){
        return invalidInput();
    }
    if(variables < 1 || variables > 64){
        return invalidInput();
    }
    for(int i=0;i < variables;i++){
        if(!(cin >> job[i] >> machine[i] >> dur[i])){
            return invalidInput();
        }
    }
    if(horizon < 1){
        return invalidInput();
    }
    for(int i=0;i < variables;i++){
        if(job[i] < 0 || machine[i] < 0 || dur[i] < 1){
            return invalidInput();
        }
    }
    // Report the first complete feasible assignment, or report failure.
    if(!search(0)){
        puts("No valid allocation");
    }
    else{
        for(int j=0;j < variables;j++){
            printf("Job %d machine %d [%d,%d)\n", job[j], machine[j], choice[j],
                   choice[j] + dur[j]);
        }
    }
    return 0;
}
