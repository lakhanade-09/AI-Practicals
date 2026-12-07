// PS 11  ·  Hospital admission goal stack

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
static int invalidInput(void) {
    fputs("Invalid input: check the format and ranges in README.md.\n", stderr);
    return 1;
}

// Console input and execution for this problem.
int main(void) {
    const char *action[]={"Register patient", "Perform examination", "Allocate bed",
                            "Confirm admission"};
    int need[]={0, 1, 2, 7}, n=sizeof need / sizeof need[0];
    int state, stack[64], top=0;
    if(!(cin >> state)){
        return invalidInput();
    }
    if(state < 0 || state>=(1 << n)){
        return invalidInput();
    }
    for(int j=0;j < n;j++){
        if((state & (1 << j)) && (state & need[j])!=need[j]){
            return invalidInput();
        }
    }
    // Nonnegative stack entries are goals, negative entries are actions.
    for(int j=n - 1;j>=0;j--){
        stack[top++]=j;
    }
    // Resolve one pending goal or execute its action when its prerequisites hold.
    while(top){
        int g=stack[--top];
        if(g < 0){
            int a=-1 - g;
            if((state & need[a])!=need[a]){
                return invalidInput();
            }
            puts(action[a]);
            state|=1 << a;
        }
        else if(!(state & (1 << g))){
            stack[top++]=-1 - g;
            for(int p=n - 1;p>=0;p--){
                if((need[g] & (1 << p)) && !(state & (1 << p))){
                    stack[top++]=p;
                }
            }
        }
    }
    puts("Goal achieved");
    return 0;
}
