/* Q3 (b)  Rank plants by mean valid reading using one index array.
 * Also covers Q3 (d): the three-record example (A = [5,5], B = [9,9], C = [-1,-1]).
 * Original arrays are never reordered; -1 means a missing reading.
 * Compile: gcc q3b_plant_ranking.c -o q3b_plant_ranking
 */
#include <stdio.h>

#define MAXP 8
#define MAXD 8

/* Q3 (d) example data */
const char *code[MAXP] = {"A", "B", "C"};
double R[MAXP][MAXD] = { {5, 5}, {9, 9}, {-1, -1} };
int P = 3, D = 2;

int validcount(int p) {
    int n = 0;
    for (int d = 0; d < D; d++) if (R[p][d] != -1) n++;
    return n;
}

double mean(int p) {                                /* mean of valid readings only */
    double sum = 0; int n = 0;
    for (int d = 0; d < D; d++)
        if (R[p][d] != -1) { sum += R[p][d]; n++; }
    return sum / n;                                 /* only called when n > 0 */
}

int main(void) {
    int idx[MAXP], n = 0, i, j, k;

    for (int p = 0; p < P; p++) {
        if (validcount(p) > 0) idx[n++] = p;
        else printf("%s: no valid readings\n", code[p]);      /* reported separately */
    }

    for (i = 1; i < n; i++) {                       /* insertion sort of indices, highest mean first */
        k = idx[i]; j = i - 1;
        while (j >= 0 && mean(idx[j]) < mean(k)) { idx[j+1] = idx[j]; j--; }
        idx[j+1] = k;
    }

    for (i = 0; i < n; i++)                         /* code[idx[i]] and R[idx[i]] stay together */
        printf("Rank %d: %s  mean = %.2f\n", i + 1, code[idx[i]], mean(idx[i]));
    return 0;
}
