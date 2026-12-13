#!/usr/bin/env python3
"""Roda as variantes alternadas (round-robin) para que ruído térmico afete todas igualmente.

Uso (dentro de Retangulos/): python3 variantes/intercalado.py N REPS CFLAGS [VARIANTES,...]
"""
import os
import re
import statistics
import subprocess
import sys

n, reps, cflags = sys.argv[1], int(sys.argv[2]), sys.argv[3].split()
threads = [1, 2, 4, 8, 16]
variantes = (sys.argv[4].split(",") if len(sys.argv) > 4 else
             ["only_simd", "for_simd", "only_for", "blocos", "usuario", "usuario_pretoque"])
entrada = f"casos/entrada_{int(float(n))}.txt"
re_tempo = re.compile(rb"TEMPO=([0-9.eE+-]+)")

subprocess.run(["gcc", *cflags, "sequencial.c", "-o", "variantes/bin_seq", "-lm"], check=True)
for v in variantes:
    subprocess.run(["gcc", *cflags, "-fopenmp", f"variantes/{v}.c", "-o", f"variantes/bin_{v}", "-lm"], check=True)

casos = [("seq", "bin_seq", 1)] + [(v, f"bin_{v}", t) for v in variantes for t in threads]
tempos = {(nome, t): [] for nome, _, t in casos}
try:
    for _ in range(reps):
        for nome, binario, t in casos:
            env = dict(os.environ, OMP_NUM_THREADS=str(t))
            with open(entrada, "rb") as f:
                r = subprocess.run([f"variantes/{binario}"], stdin=f, stdout=subprocess.DEVNULL,
                                   stderr=subprocess.PIPE, env=env, check=True)
            tempos[(nome, t)].append(float(re_tempo.search(r.stderr).group(1)))
finally:
    for _, binario, _ in casos:
        if os.path.exists(f"variantes/{binario}"):
            os.remove(f"variantes/{binario}")

seq = statistics.median(tempos[("seq", 1)])
print(f"n={n} cflags={' '.join(cflags)} reps={reps} seq={seq*1e3:.2f} ms")
print("variante," + ",".join(f"T{t}" for t in threads))
for v in variantes:
    meds = [statistics.median(tempos[(v, t)]) for t in threads]
    print(v + "," + ",".join(f"{m*1e3:.2f}ms({seq/m:.2f}x)" for m in meds))
