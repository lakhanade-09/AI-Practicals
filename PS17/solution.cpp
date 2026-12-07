// PS 17  ·  Map coloring

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int clash[16][16];
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Check the proposed color against already colored neighboring states.
    for(int value=0;value < 4;value++){
        int ok=1;
        for(int j=0;j < k;j++){
            if(clash[k][j] && choice[j]==value){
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
    variables=7;
    int m;
    if(!(cin >> m)){
        return invalidInput();
    }
    if(m < 0){
        return invalidInput();
    }
    while(m--){
        int a, b;
        if(!(cin >> a >> b)){
            return invalidInput();
        }
        if(a < 0 || b < 0 || a>=variables || b>=variables || a==b){
            return invalidInput();
        }
        clash[a][b]=clash[b][a]=1;
    }
    // Report the first complete feasible assignment, or report failure.
    if(!search(0)){
        puts("No valid allocation");
    }
    else{
        const char *color[]={"Red", "Green", "Blue", "Yellow"};
        for(int j=0;j < 7;j++){
            printf("State %d %s\n", j, color[choice[j]]);
        }
    }
    return 0;
}
