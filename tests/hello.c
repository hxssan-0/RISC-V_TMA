#include <stdio.h>
#include <stdint.h>

int main(void) {
    printf("Hello from RISC-V on Spike!\n");
    printf("int8=%zu byte, int32=%zu bytes\n", sizeof(int8_t), sizeof(int32_t));
    return 0;
}
