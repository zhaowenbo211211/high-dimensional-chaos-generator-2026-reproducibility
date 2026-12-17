# PRNG-371 reference-seed TestU01 reproduction

This package tests the fixed 4D Mode I PRNG-371 instance, using its verified 16-bit C port. The software reference is the adjacent Python wrapper and prebuilt `golden_371.so`; the shared library's original C source has not been recovered. The port was checked against that reference; it is not the recovered library source. See [results](results/reference_seed_summary.md) and [log provenance](results/SHA256SUMS.md).

The reference seed `[1000,2000,3000,4000]` comes from the existing software–FPGA consistency configuration. Each battery independently initializes this seed, discards 2,000 64-bit outputs and continuously supplies low32 then high32 from each subsequent word. The all-zero seed follows the original fallback to this reference seed. The separate AppearanceSpacings program initializes once and applies the same test to three consecutive stream sections; it does not replay the original BigCrush position.

## Build and quick check

Requirements: a C11 compiler with `uint32_t`, `uint64_t` and a 32-bit `unsigned int`; GNU make; and TestU01 1.2.3 installed separately. Consult the [official TestU01 site](https://simul.iro.umontreal.ca/testu01/tu01.html) for source and terms. For example, after downloading and reviewing the official 1.2.3 archive, build it in a user-owned directory with `./configure --prefix="$HOME/opt/testu01-1.2.3"`, `make`, and `make install`; no TestU01 source or binaries are included here. Follow the distribution's own prerequisites and licensing terms.

From this directory, choose a writable build directory outside the checkout:

```sh
export TESTU01_PREFIX="$HOME/opt/testu01-1.2.3"
export LD_LIBRARY_PATH="$TESTU01_PREFIX/lib${LD_LIBRARY_PATH:+:$LD_LIBRARY_PATH}"
make TESTU01_PREFIX="$TESTU01_PREFIX" BUILD_DIR=/tmp/prng371-testu01 all
make TESTU01_PREFIX="$TESTU01_PREFIX" BUILD_DIR=/tmp/prng371-testu01 check-vectors
```

The quick check compares all 1,000 existing reference words after warmup and does not run a statistical battery. The existing precompiled Python backend is Linux x86-64 specific; the vector comparison does not require that binary. Source provenance SHA-256: `prng371.c` `83459fe195a98ec8adae1d91b67a600f0a9f63d3e81145089576032674e1d1d7`; `prng371.h` `b2245fad1db5f608a8776896c90a831de04654b997a04f2c2842de4cae4c14a2`; `run_batteries.c` `8f07e44646bd459d93f356c0a8810c3c21af90b2af82d800d43ff5892cbefb76`; `appearance_spacings.c` `482b5e68f2e2ee14c3b82c9d1b25680fa0aa8f3141282d6d34eea016353e2706`.

## Optional full reproduction

The commands below run real, long statistical tests; each starts a new process and initializes the reference seed independently. Run only when desired and retain complete logs:

```sh
/tmp/prng371-testu01/run_batteries SmallCrush 1000 2000 3000 4000 > smallcrush.log
/tmp/prng371-testu01/run_batteries Crush 1000 2000 3000 4000 > crush.log
/tmp/prng371-testu01/run_batteries BigCrush 1000 2000 3000 4000 > bigcrush.log
/tmp/prng371-testu01/appearance_spacings > appearance.log
```

On the historical x86-64 server the reference runs took approximately 7 seconds, 26.5 minutes, 3 hours 10 minutes and 2 minutes 54 seconds respectively; performance varies. Inspect the final TestU01 summary and completion marker: a process exit code of zero means execution completed, not that every statistic was unflagged. Log formatting and last digits may vary across environments.

[Reference battery results](results/reference_seed_summary.md) include a BigCrush p-value `0.9996` flagged for AppearanceSpacings. [Three-segment follow-up](results/appearance_spacings_summary.md) records the separate follow-up results. This package covers the reference seed only; outcomes for other seeds must not be inferred from it. These tests are empirical and do not establish cryptographic security.
