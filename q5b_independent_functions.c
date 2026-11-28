/* Q5 (b)  Independent functions: no static or global state.
 * Also covers Q5 (d): call-order test for leaking state.
 * Outputs are written only on success (failure is shown by the return value).
 * The dose formula is only an example.
 * Compile: gcc q5b_independent_functions.c -o q5b_independent_functions -lm
 */
#include <stdio.h>
#include <math.h>

int validate(double ph, double turb) { return ph >= 0 && ph <= 14 && turb >= 0; }

int compute_dose(double ph, double turb, double *dose) {
    if (!validate(ph, turb)) return 0;              /* output unchanged on failure */
    *dose = 0.5 * turb + fabs(7 - ph);              /* example formula */
    return 1;
}

int status(double dose, int *code) { *code = (dose > 5); return 1; }

int main(void) {
    double d1 = -1, d2 = -1, alone = -1;

    /* Q5 (d): record 1 (invalid), then record 2 (valid) */
    int ok1 = compute_dose(-3, 8, &d1);             /* fails, d1 stays -1 */
    int ok2 = compute_dose(7, 1, &d2);              /* record 2 after record 1 */
    compute_dose(7, 1, &alone);                     /* record 2 called alone */

    printf("record 1 ok = %d, dose = %g\n", ok1, d1);
    printf("record 2 after record 1: %g, record 2 alone: %g -> %s\n",
           d2, alone, (ok2 && d2 == alone) ? "independent (PASS)" : "state leaked (FAIL)");

    int code = -1;
    status(d2, &code);
    printf("status code = %d\n", code);
    return 0;
}
