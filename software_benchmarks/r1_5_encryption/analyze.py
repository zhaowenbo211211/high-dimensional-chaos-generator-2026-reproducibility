#!/usr/bin/env python3
"""Recalculate recorded statistics without altering historical results."""
import csv, json, statistics
from pathlib import Path
p = Path(__file__).resolve().parent / 'results/timings.csv'
lines = p.read_text().splitlines()
clocks = [int(x.split(',')[1]) for x in lines if x.startswith('# clock_pair_ns,')]
rows = list(csv.DictReader(x for x in lines if not x.startswith('#')))
out = {}
for name in ('initialization','first_usable_word','keystream_16384','block_64','complete_image'):
    r = [x for x in rows if x['metric'] == name and int(x['batch']) >= 0]
    if len(r) != 30: raise ValueError(f'{name}: expected 30 batches, got {len(r)}')
    v = [float(x['ns_per_operation']) for x in r]; q = statistics.quantiles(v,n=4,method='inclusive'); m = statistics.median(v)
    ratio = statistics.median(clocks)/m
    x = dict(batches=30, median_ns=m, q1_ns=q[0], q3_ns=q[2], min_ns=min(v), max_ns=max(v), clock_overhead_fraction=ratio, precision='INSUFFICIENT' if ratio>0.01 else 'PASS')
    if name in ('keystream_16384','complete_image'): x['throughput_Mb_s']=16384*8*1000/m
    out[name]=x
print(json.dumps(out,indent=2))
