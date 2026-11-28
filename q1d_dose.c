/* Q1 (d)  Quadratic dose calibration: 2x^2 - 7x + 3 = 0, dose x in [0, 3]
 * Also covers Q1 (e): metamorphic test (scaling a, b, c by k > 0).
 * Compile: gcc q1d_dose.c -o q1d_dose -lm
 */
#include <stdio.h>
#include <math.h>

#define DMIN 0.0
#define DMAX 3.0

/* Returns 1 and sets *x to the smallest feasible root, else returns 0 (*x unchanged). */
int dose(double a, double b, double c, double *x) {
    if (a == 0) {                                   /* linear case */
        if (b == 0) return 0;
        double r = -c / b;
        if (r >= DMIN && r <= DMAX) { *x = r; return 1; }
        return 0;
    }
    double d = b*b - 4*a*c;                         /* double, so no int overflow */
    if (d < 0) return 0;
    double s = sqrt(d);
    double q = -0.5 * (b + (b >= 0 ? s : -s));      /* no subtraction of close values */
    double r1 = q / a;
    double r2 = (q != 0) ? c / q : r1;

    int ok = 0;
    double best = 0;
    if (r1 >= DMIN && r1 <= DMAX) { best = r1; ok = 1; }
    if (r2 >= DMIN && r2 <= DMAX && (!ok || r2 < best)) { best = r2; ok = 1; }  /* smaller dose rule */
    if (ok) *x = best;                              /* output unchanged on failure */
    return ok;
}

int main(void) {
    double x;

    /* sample calibration: roots are 3 and 0.5 -> expect 0.5 */
    if (dose(2, -7, 3, &x)) printf("2x^2 - 7x + 3   -> dose = %g\n", x);

    /* Q1 (e) metamorphic test: same roots after scaling by k = 2 */
    if (dose(4, -14, 6, &x)) printf("4x^2 - 14x + 6  -> dose = %g\n", x);

    /* large b: roots are about 1e-8 and 1e8, so only the small one is feasible */
    if (dose(1, -1e8, 1, &x)) printf("large b         -> dose = %g\n", x);

    /* no feasible root: both roots (5 and 6) are outside [0, 3] */
    x = -1;
    if (!dose(1, -11, 30, &x)) printf("x^2 - 11x + 30  -> no feasible dose (x unchanged = %g)\n", x);
    return 0;
}
