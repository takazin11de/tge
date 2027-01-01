#include <stdint.h>
#include <stdio.h>

enum State : uint8_t { IDLE, RUNNING = 42, STOPPED };
static_assert(sizeof(enum State) == 1);

int main(void) {
    enum State state = RUNNING;
    if (state != 42) return 1;
    printf("TGE enum test OK\n");
    return 0;
}
