#include <stdio.h>
#include <stdlib.h>

#define N 10
#define POP 50
#define GEN 100

int x[N + 1], y[N + 1];
int pop[POP][N], next[POP][N];

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

void copy(int dest[], int src[]) {
    for (int i = 0; i < N; i++) {
        dest[i] = src[i];
    }
}

// Manhattan distance, including return to warehouse.
int distance(int route[]) {
    int total = 0, prev = 0;

    for (int i = 0; i < N; i++) {
        int c = route[i];
        total += abs(x[prev] - x[c]) + abs(y[prev] - y[c]);
        prev = c;
    }

    return total + abs(x[prev] - x[0]) + abs(y[prev] - y[0]);
}

int selectParent(void) {
    int a = rand() % POP, b = rand() % POP;
    return distance(pop[a]) < distance(pop[b]) ? a : b;
}

// Order crossover preserves the customer permutation.
void crossover(int a[], int b[], int child[]) {
    int used[N + 1] = {0};
    int l = rand() % N, r = rand() % N;

    if (l > r) {
        swap(&l, &r);
    }

    for (int i = l; i <= r; i++) {
        child[i] = a[i];
        used[a[i]] = 1;
    }

    int pos = (r + 1) % N;

    for (int k = 1; k <= N; k++) {
        int c = b[(r + k) % N];

        if (!used[c]) {
            child[pos] = c;
            pos = (pos + 1) % N;
        }
    }
}

int main(void) {
    srand(42);

    for (int i = 0; i <= N; i++) {
        if (scanf("%d%d", &x[i], &y[i]) != 2 ||
            x[i] < -10000 || x[i] > 10000 ||
            y[i] < -10000 || y[i] > 10000) {
            return 1;
        }
    }

    // Initialize random routes.
    for (int p = 0; p < POP; p++) {
        for (int i = 0; i < N; i++) {
            pop[p][i] = i + 1;
        }

        for (int i = N - 1; i > 0; i--) {
            swap(&pop[p][i], &pop[p][rand() % (i + 1)]);
        }
    }

    int best[N], history[GEN + 1];
    copy(best, pop[0]);

    for (int g = 0; g <= GEN; g++) {
        for (int p = 0; p < POP; p++) {
            if (distance(pop[p]) < distance(best)) {
                copy(best, pop[p]);
            }
        }

        history[g] = distance(best);

        if (g == GEN) {
            break;
        }

        // Elitism, selection, crossover and mutation.
        copy(next[0], best);

        for (int p = 1; p < POP; p++) {
            int a = selectParent(), b = selectParent();
            crossover(pop[a], pop[b], next[p]);

            if (rand() % 100 < 20) {
                swap(&next[p][rand() % N], &next[p][rand() % N]);
            }
        }

        for (int p = 0; p < POP; p++) {
            copy(pop[p], next[p]);
        }
    }

    printf("Best route: 0");

    for (int i = 0; i < N; i++) {
        printf(" -> %d", best[i]);
    }

    printf(" -> 0\nBest distance: %d\n", distance(best));
    printf("Fitness improvement (relative to final fitness):\n");

    for (int g = 0; g <= GEN; g += 20) {
        double f = 1.0 / (1 + history[g]);
        int bars = 20 * (1 + history[GEN]) / (1 + history[g]);
        printf("%3d %.6f ", g, f);

        for (int j = 0; j < bars; j++) {
            printf("#");
        }

        printf("\n");
    }

    return 0;
}
