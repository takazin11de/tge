#include <threads.h>
#include <stdio.h>

static int twice(void *arg) {
    return 2 * *(int *)arg;
}

int main(void) {
    int input = 21, result;
    thrd_t worker;
    if (thrd_create(&worker, twice, &input) != thrd_success) return 1;
    if (thrd_join(worker, &result) != thrd_success) return 2;
    printf("%d\n", result);
    return 0;
}
