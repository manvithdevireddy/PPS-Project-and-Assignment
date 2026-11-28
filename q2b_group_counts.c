/* Q2 (b)  Count hazard / caution / missing samples for each group.
 * Also covers Q2 (d): the test input with unequal groups and a missing value.
 *   hazard : pH < 6.5 or pH > 8.5 or turbidity > 5
 *   caution: pH < 7 or turbidity > 3
 *   -1     : missing measurement (never treated as zero)
 * Compile: gcc q2b_group_counts.c -o q2b_group_counts
 */
#include <stdio.h>

#define G 3
#define MAXLEN 3

/* Q2 (d) test input: group lengths 2, 2 and 3 */
int len[G] = {2, 2, 3};
double P[G][MAXLEN] = { {6.0, 7.5},       {-1, 6.8},      {7.5, 7.2, 9.0} };
double T[G][MAXLEN] = { {2.0, 1.0},       { 2, 2.0},      {1.0, 2.0, 2.0} };

int main(void) {
    int total = 0;                                  /* global counter: never reset */
    for (int g = 0; g < G; g++) {
        int hz = 0, ca = 0, miss = 0;               /* group-local counters: reset here only */
        for (int i = 0; i < len[g]; i++) {
            if (P[g][i] == -1 || T[g][i] == -1) { miss++; continue; }   /* not treated as 0 */
            if (P[g][i] < 6.5 || P[g][i] > 8.5 || T[g][i] > 5) hz++;
            else if (P[g][i] < 7 || T[g][i] > 3) ca++;
        }
        total += hz;
        printf("Group %d: hazard = %d, caution = %d, missing = %d\n", g + 1, hz, ca, miss);
    }
    printf("Total hazards = %d\n", total);          /* expected: 1/0/0, 0/1/1, 1/0/0 and total 2 */
    return 0;
}
