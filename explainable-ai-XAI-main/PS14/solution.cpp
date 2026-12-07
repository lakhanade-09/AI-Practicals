// PS 14  ·  Examination timetable

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
int clash[16][16];
const char *name[]={"AI", "CN", "DBMS", "OS", "ML"};
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Reject a slot shared with an already scheduled conflicting subject.
    for(int value=0;value < 12;value++){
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
    variables=5;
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
        for(int j=0;j < 5;j++){
            printf("%s day %d slot %d\n", name[j], choice[j] / 4 + 1, choice[j] % 4 + 1);
        }
    }
    return 0;
}
