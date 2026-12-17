# R1-5 PRNG-371 software encryption benchmark

This directory preserves the historical Intel Core i5-10400 x86-64 host benchmark of the Cooja C implementation. It is not a measurement of FPGA, an IoT mote, network communication or cryptographic security. The 64-byte block timing failed the predeclared clock-overhead threshold and is not a formal performance result.

## Protocol and recorded findings

Seed `[1000, 2000, 3000, 4000]`; initialization includes 2,000 discarded 64-bit outputs. The original 128 × 128 grayscale image contains 16,384 bytes. The original sensor-side calculation alternates keystream generation and XOR for 256 consecutive 64-byte chunks using little-endian serialization and continuous PRNG state. Full-image timing starts before each independent initialization and ends after the final XOR; it excludes image file I/O, network, Cooja scheduling and rendering.

For GCC 12.3.0 `-O2`, without LTO, the 30 recorded batches gave median batch-mean initialization 14.802 µs; 16,384-byte keystream generation 26.365 µs / 4971.38 Mb/s (initialization excluded); and complete encryption 48.514 µs / 2701.76 Mb/s (initialization and warmup included). Throughput equals processed bytes × 8 / seconds / 10⁶. Values are specific to the recorded environment; current execution time will differ.

`results/timings.csv` is the unmodified historical batch data, including five warmup batches and 10,000 timer-overhead measurements. `results/summary.json` is the historical statistics, `results/correctness.json` contains the historical verification outcome with its local reference path redacted, and `R1-5_SOFTWARE_BENCHMARK_REPORT.md` is the original experiment report. Original image BMPs are not required by the benchmark; the input header contains the original image payload.

## Build and verification

Linux x86-64 with GCC and Python 3 is required for the existing `../../software/prng371/golden_371.so` software reference. From this directory:

```sh
make BUILD=/tmp/prng371-r1-5-build all
make BUILD=/tmp/prng371-r1-5-build verify
python3 analyze.py
```

Verification compares the 1,000 recorded reference words, the full 16,384-byte stream against the existing Golden wrapper/library, and the benchmark encryption output and full decryption. It is a correctness check, not a timing run. `analyze.py` reads saved historical timing data and prints recomputed statistics without overwriting them.

To conduct a **new** benchmark, run `/tmp/prng371-r1-5-build/benchmark > new-timings.csv 2> new-calibration.log` from this directory and retain the output separately. This does not reproduce the prior execution times or overwrite the recorded measurements. It runs calibration, five warmup batches and 30 measured batches. Timer resolution and individual clock-call overheads appear as CSV comments. Each block timing includes clock calls; the prior block result exceeded the 1% overhead limit.

## Provenance and disclosure

The four C sources and `inputs/image_data.h` are byte-for-byte copies from the historical experiment; `inputs/golden_ref.txt` is the existing 2,000-word-warmup validation reference. `results/source_manifest.json` redacts author-machine paths while retaining original SHA-256 values. The released verification program, Makefile, statistics reader and this README adapt paths and output handling; they do not alter the PRNG or the benchmark calculation. Historical capture of 1,000 matching hardware words is a separate existing result, not a measurement made by this benchmark.
