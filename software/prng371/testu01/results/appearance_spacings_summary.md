# AppearanceSpacings follow-up

The reference-seed BigCrush log reports `N=1, Q=10000000, K=1000000000, r=27, s=3, L=15`, normal statistic `-3.36`, p-value `0.9996`. A separate follow-up initialized the same seed once, discarded 2,000 64-bit words and executed that test three times on consecutive, non-overlapping sections of the subsequent stream.

| Segment | 32-bit callback offsets, half-open | Statistic | p-value |
|---|---|---:|---:|
| 1 | [0, 5050000000) | 0.900133418843011 | 0.184024626692009 |
| 2 | [5050000000, 10100000000) | -0.226677686302178 | 0.589662810375171 |
| 3 | [10100000000, 15150000000) | -0.627793469161197 | 0.734930377523479 |

None of these three follow-up values is flagged at `[0.001, 0.9990]`. This did not replay the original BigCrush call's stream position, does not establish that the original result was necessarily accidental, and does not rule out statistical defects. Other seeds and their results are outside this reference-only package.
