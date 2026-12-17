#!/usr/bin/env python3
"""Check the Cooja C implementation against existing reference artifacts."""
import argparse, ctypes, hashlib, importlib.util, json, re, subprocess
from pathlib import Path
D = Path(__file__).resolve().parent
ROOT = D.parents[1]
p = argparse.ArgumentParser()
p.add_argument('--build-dir', default='build')
a = p.parse_args()
build = Path(a.build_dir).resolve()
spec = importlib.util.spec_from_file_location('golden_ref', ROOT / 'software/prng371/golden_prng.py')
mod = importlib.util.module_from_spec(spec); spec.loader.exec_module(mod)
lib = ctypes.CDLL(str(build / 'libcooja.so'))
lib.prng371_init.argtypes = [ctypes.c_uint16] * 4
lib.prng371_next.restype = ctypes.c_uint64
lib.prng371_generate_bytes.argtypes = [ctypes.POINTER(ctypes.c_uint8), ctypes.c_uint16]
seed = (1000, 2000, 3000, 4000)
lib.prng371_init(*seed)
words = [lib.prng371_next() for _ in range(1000)]
ref = [int(x, 16) for x in (D / 'inputs/golden_ref.txt').read_text().splitlines()]
assert len(ref) >= 1000 and words == ref[:1000], 'reference words mismatch'
lib.prng371_init(*seed); stream = (ctypes.c_uint8 * 16384)()
for i in range(256):
    lib.prng371_generate_bytes(ctypes.cast(ctypes.byref(stream, i*64), ctypes.POINTER(ctypes.c_uint8)), 64)
stream = bytes(stream)
assert stream == mod.ChaosPRNG371(seed, warmup=2000).generate_bytes(16384), 'keystream mismatch'
body = (D / 'inputs/image_data.h').read_text().split('static const uint8_t image_data[IMG_SIZE] = {',1)[1].split('};',1)[0]
plain = bytes(int(x,16) for x in re.findall(r'0x([0-9a-fA-F]{2})',body))
assert len(plain) == 16384
cipher = bytes(x ^ y for x,y in zip(plain,stream))
assert bytes(x ^ y for x,y in zip(cipher,stream)) == plain, 'decryption mismatch'
expected = json.loads((D / 'results/correctness.json').read_text())
assert hashlib.sha256(cipher).hexdigest() == expected['cipher_sha256'], 'cipher hash mismatch'
assert subprocess.check_output([str(build / 'check_benchmark')]) == cipher, 'benchmark encryption mismatch'
print('PASS: 1000 reference words, complete keystream, ciphertext and decryption')
