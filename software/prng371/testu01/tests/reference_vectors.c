#include "prng371.h"
#include <inttypes.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>

_Static_assert(UINT_MAX == UINT32_MAX, "TestU01 adapter requires 32-bit unsigned int");

int main(int argc, char **argv) {
    if (argc != 2) { fprintf(stderr, "usage: %s reference-vectors.txt\n", argv[0]); return 2; }
    FILE *f = fopen(argv[1], "r");
    if (!f) { perror(argv[1]); return 2; }
    prng371_state state;
    prng371_init(&state, 1000, 2000, 3000, 4000);
    for (unsigned i = 0; i < 2000; ++i) (void)prng371_next(&state);
    for (unsigned i = 0; i < 1000; ++i) {
        uint64_t expected;
        if (fscanf(f, "%" SCNx64, &expected) != 1) { fprintf(stderr, "missing vector %u\n", i); fclose(f); return 1; }
        uint64_t actual = prng371_next(&state);
        if (actual != expected) { fprintf(stderr, "vector %u mismatch: %016" PRIx64 " != %016" PRIx64 "\n", i, actual, expected); fclose(f); return 1; }
    }
    uint64_t extra;
    if (fscanf(f, "%" SCNx64, &extra) == 1) { fputs("unexpected extra vector\n", stderr); fclose(f); return 1; }
    fclose(f);
    puts("PASS: 1000 consecutive 64-bit words after 2000-word warmup");
    return 0;
}
