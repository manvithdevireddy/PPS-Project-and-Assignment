/* Q4 (b)  Bounded "station / status" line in a 32-byte buffer.
 * Also covers Q4 (d): tests around the 31/32 character limit.
 * The line needs strlen(station) + 3 (" / ") + strlen(status) + 1 (null) <= 32 bytes.
 * Compile: gcc q4b_bounded_join.c -o q4b_bounded_join
 */
#include <stdio.h>
#include <string.h>

#define SIZE 32

/* Returns 1 on success. On failure returns 0 and does not touch dst. */
int join(char *dst, const char *st, const char *status) {
    if (strlen(st) + 3 + strlen(status) > SIZE - 1) return 0;     /* check before writing */
    strcpy(dst, st);
    strcat(dst, " / ");
    strcat(dst, status);
    return 1;
}

static void test(const char *label, const char *st, const char *status) {
    char line[SIZE] = "unchanged";
    int ok = join(line, st, status);
    printf("%-34s -> %s  \"%s\"\n", label, ok ? "accepted" : "REJECTED", line);
}

int main(void) {
    char station[SIZE];

    /* labels with spaces are read with fgets (uncomment to try):
       fgets(station, sizeof station, stdin); station[strcspn(station, "\n")] = '\0'; */
    strcpy(station, "");

    /* Q4 (d): line length = 0 + 3 + status length, so the smallest line is 3 characters */
    test("line of  3 chars (status empty)", station, "");
    test("line of  4 chars (status 1)",     station, "A");
    test("line of 31 chars (status 28)",    station, "1234567890123456789012345678");
    test("line of 32 chars (status 29)",    station, "12345678901234567890123456789");

    /* status text changing in length between readings: each call starts fresh */
    test("short status",                    "Station 1", "OK");
    test("longer status",                   "Station 1", "ALERT: LOW PRESSURE");
    test("too long status",                 "Station 1", "ALERT: LOW PRESSURE ON LINE 2");
    return 0;
}
