// PS 12  ·  Symposium partial-order plan

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
const char *task[]={"Book venue", "Confirm speaker", "Distribute invitations",
                      "Install equipment", "Prepare event"};
int need[]={0, 0, 3, 1, 12}, selected, initial;
// Resolve open preconditions and record producer-to-consumer dependencies.
void support(int goal) {
    if((initial | selected) & (1 << goal)){
        return;
    }
    selected|=1 << goal;
    for(int p=0;p < 5;p++){
        if(need[goal] & (1 << p)){
            support(p);
            printf("%s -> %s\n", initial & (1 << p) ? "Start" : task[p], task[goal]);
        }
    }
}
static int invalidInput(void) {
    fputs("Invalid input: check the format and ranges in README.md.\n", stderr);
    return 1;
}

// Console input and execution for this problem.
int main(void) {
    if(!(cin >> initial)){
        return invalidInput();
    }
    if(initial < 0 || initial > 31){
        return invalidInput();
    }
    support(4);
    if(initial & 16){
        puts("Event already prepared");
    }
    int done=initial;
    // Emit all currently enabled activities as one parallel layer.
    while(selected & ~done){
        int layer=0;
        printf("Ready together:");
        for(int i=0;i < 5;i++){
            if((selected & ~done) & (1 << i)){
                if((need[i] & done)==need[i]){
                    printf(" [%s]", task[i]);
                    layer|=1 << i;
                }
            }
        }
        puts("");
        if(!layer){
            return invalidInput();
        }
        done|=layer;
    }
    return 0;
}
