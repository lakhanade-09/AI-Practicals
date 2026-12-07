// PS 21  ·  Student project groups

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
int students, need[64], skills[15];
int choice[64], variables;
// Backtracking: try a domain value for this variable, check constraints, then recurse.
int search(int k) {
    if(k==variables){
        return 1;
    }
    // Form the skill union and exclude students already assigned to a project.
    for(int value=0;value < (1 << students);value++){
        int available=0, used=0;
        for(int j=0;j < k;j++){
            used|=choice[j];
        }
        if(!value || (used & value)){
            continue;
        }
        for(int j=0;j < students;j++){
            if(value & (1 << j)){
                available|=skills[j];
            }
        }
        if((available & need[k])!=need[k]){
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
    if(scanf("%d%d", &variables, &students)!=2){
        return invalidInput();
    }
    if(variables < 1 || variables > 64 || students < 1 || students > 15){
        return invalidInput();
    }
    for(int i=0;i < variables;i++){
        if(scanf("%d", &need[i])!=1){
            return invalidInput();
        }
    }
    for(int i=0;i < students;i++){
        if(scanf("%d", &skills[i])!=1){
            return invalidInput();
        }
    }
    for(int i=0;i < variables;i++){
        if(need[i] < 0){
            return invalidInput();
        }
    }
    for(int i=0;i < students;i++){
        if(skills[i] < 0){
            return invalidInput();
        }
    }
    // Report the first complete feasible assignment, or report failure.
    if(!search(0)){
        puts("No valid allocation");
    }
    else{
        for(int i=0;i < variables;i++){
            printf("Project %d students", i);
            for(int j=0;j < students;j++){
                if(choice[i] & (1 << j)){
                    printf(" %d", j);
                }
            }
            puts("");
        }
    }
    return 0;
}
