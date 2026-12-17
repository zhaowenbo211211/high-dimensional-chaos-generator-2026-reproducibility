# Reference-seed TestU01 results

Using seed `[1000,2000,3000,4000]`, each battery was independently initialized and run after discarding 2,000 64-bit outputs. Each subsequent 64-bit output supplied its low 32 bits first, then its high 32 bits. TestU01 1.2.3 reported:

| Battery | Statistics not flagged | Flagged |
|---|---:|---:|
| SmallCrush | 15/15 | 0 |
| Crush | 144/144 | 0 |
| BigCrush | 159/160 | 1 |

BigCrush flagged `AppearanceSpacings, r = 27`, p = `0.9996`, outside its displayed `[0.001, 0.9990]` reporting interval. The fixed seed was used in the existing software–FPGA consistency reference, not selected based on these TestU01 results. Full sanitized logs and original/sanitized hashes are provided alongside this file. Results are specific to this initialization and are not a cryptographic security proof.
