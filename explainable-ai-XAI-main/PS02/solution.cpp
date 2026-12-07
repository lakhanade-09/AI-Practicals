// PS 2  ·  Connect-3

#include <iostream>
#include <iomanip>
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <cstring>
using namespace std;
#define N 4
char b[N * N];
// Check each possible line of three pieces.
int winner(char side) {
    int dr[]={0, 1, 1, 1}, dc[]={1, 0, 1, -1};
    for(int r=0;r < N;r++){
        for(int c=0;c < N;c++){
            for(int d=0;d < 4;d++){
                int a=r + 2 * dr[d], z=c + 2 * dc[d];
                if(a < 0 || a>=N || z < 0 || z>=N){
                    continue;
                }
                if(b[r * N + c]==side && b[(r + dr[d]) * N + c + dc[d]]==side &&
                   b[a * N + z]==side){
                    return 1;
                }
            }
        }
    }
    return 0;
}
int cell(int move) {
    for(int r=N - 1;r>=0;r--){
        if(b[r * N + move] == '.'){
            return r * N + move;
        }
    }
    return -1;
}
// Score legal continuations and prune branches using alpha and beta.
int minimax(char side, int depth, int alpha, int beta) {
    if(winner('X')){
        return 30 - depth;
    }
    if(winner('O')){
        return depth - 30;
    }
    int best=side == 'X' ? -99 : 99, legal=0;
    for(int m=0;m < N;m++){
        int k=cell(m);
        if(k < 0){
            continue;
        }
        legal=1;
        b[k]=side;
        int value=minimax(side == 'X' ? 'O' : 'X', depth + 1, alpha, beta);
        b[k] = '.';
        if(side == 'X'){
            if(value > best){
                best=value;
            }
            if(best > alpha){
                alpha=best;
            }
        }
        else{
            if(value < best){
                best=value;
            }
            if(best < beta){
                beta=best;
            }
        }
        if(alpha>=beta){
            break;
        }
    }
    return legal ? best : 0;
}
// Console input and execution for this problem.
int main(void) {
    memset(b, '.', sizeof b);
    // Alternate legal human and AI moves until the game terminates.
    for(int turn=0;turn < N * N;){
        int move, k=-1;
        char side=turn % 2 ? 'O' : 'X';
        if(side == 'X'){
            if(!(cin >> move)){
                return 0;
            }
            if(move>=1 && move<=N){
                k=cell(move - 1);
            }
            if(k < 0){
                puts("Invalid move");
                continue;
            }
        }
        else{
            int best=100;
            for(int m=0;m < N;m++){
                int j=cell(m);
                if(j < 0){
                    continue;
                }
                b[j] = 'O';
                int v=minimax('X', 1, -99, 99);
                b[j] = '.';
                if(v < best){
                    best=v;
                    k=j;
                }
            }
        }
        b[k]=side;
        turn++;
        printf("%c plays (%d,%d)\n", side, k / N + 1, k % N + 1);
        for(int r=0;r < N;r++){
            printf("%.*s\n", N, b + r * N);
        }
        if(winner(side)){
            printf("%c wins\n", side);
            return 0;
        }
    }
    puts("Draw");
    return 0;
}
