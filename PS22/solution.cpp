// PS 22  ·  N-Queens

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Compare the candidate queen with every queen in earlier rows.
    for(int value=0;value < variables;value++){
        int ok=1;
        for(int j=0;j < k;j++){
            if(choice[j]==value || abs(choice[j] - value)==k - j){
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
    if(!(cin >> variables)){
        return invalidInput();
    }
    if(variables < 1 || variables > 16){
        return invalidInput();
    }
    // Report the first complete feasible assignment, or report failure.
    if(!search(0)){
        puts("No valid allocation");
    }
    else{
        for(int i=0;i < variables;i++){
            for(int j=0;j < variables;j++){
                putchar(choice[i]==j ? 'Q' : '.');
            }
            puts("");
        }
    }
    return 0;
}
