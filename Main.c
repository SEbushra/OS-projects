#include <stdio.h>

typedef struct {
    char id[8];
    int arr, burst;
} Proc;

static void sort_copy(Proc src[], Proc dst[], int n) {
    for (int i = 0; i < n; i++) dst[i] = src[i];
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (dst[j].arr < dst[i].arr) {
                Proc tmp = dst[i];
                dst[i] = dst[j];
                dst[j] = tmp;
            }
        }
    }
}

void fcfs(Proc p[], int n) {
    Proc a[n];
    sort_copy(p, a, n);

    int t = 0;
    double sw = 0, st = 0;
    printf("FCFS:\n");
    for (int i = 0; i < n; i++) {
        if (t < a[i].arr) t = a[i].arr;
        t += a[i].burst;
        int tat = t - a[i].arr;
        int wt = tat - a[i].burst;
        sw += wt;
        st += tat;
        printf("  %s WT=%d TAT=%d\n", a[i].id, wt, tat);
    }
    printf("  Avg WT=%.2f Avg TAT=%.2f\n", sw / n, st / n);
}

void rr(Proc p[], int n, int q) {
    Proc a[n];
    sort_copy(p, a, n);

    int rem[n], done = 0, t = 0;
    double sw = 0, st = 0;
    for (int i = 0; i < n; i++) rem[i] = a[i].burst;

    printf("RR (Q=%d):\n", q);
    while (done < n) {
        int idle = 1;
        for (int i = 0; i < n; i++) {
            if (a[i].arr <= t && rem[i] > 0) {
                idle = 0;
                int d = rem[i] < q ? rem[i] : q;
                t += d;
                rem[i] -= d;
                if (rem[i] == 0) {
                    int tat = t - a[i].arr;
                    int wt = tat - a[i].burst;
                    sw += wt;
                    st += tat;
                    printf("  %s WT=%d TAT=%d\n", a[i].id, wt, tat);
                    done++;
                }
            }
        }
        if (idle) t++;
    }
    printf("  Avg WT=%.2f Avg TAT=%.2f\n", sw / n, st / n);
}

int main(void) {
    /* Test 1: 3 processes, close arrival times, Quantum = 2 */
    Proc t1[3] = {
        {"P1", 0, 5},
        {"P2", 1, 3},
        {"P3", 2, 4}
    };
    printf("=== Test 1 ===\n");
    fcfs(t1, 3);
    rr(t1, 3, 2);

    /* Test 2: 4 processes, delayed arrivals, Quantum = 3 */
    Proc t2[4] = {
        {"P1", 0, 6},
        {"P2", 3, 4},
        {"P3", 6, 2},
        {"P4", 8, 5}
    };
    printf("\n=== Test 2 ===\n");
    fcfs(t2, 4);
    rr(t2, 4, 3);

    return 0;
}