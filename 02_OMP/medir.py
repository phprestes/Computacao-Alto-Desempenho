#!/usr/bin/env python3
"""
Mede speedup de qualquer exercício OpenMP (sequencial.c vs paralelo.c).

Cada programa em C mede só o processamento e imprime "TEMPO=<segundos>" no
stderr. Detalhes e convenções: MEDIR.md.

Uso (dentro da pasta do exercício, ou passando a pasta):
    python3 ../medir.py -n 1e5,1e6,1e7 -t 1,2,4,8 -r 5 --plot
    python3 medir.py Retangulos -n 1e6,1e7 --verificar --print-arg=--print
"""
import argparse
import csv
import hashlib
import os
import re
import shlex
import statistics
import subprocess
import sys
from pathlib import Path


def parse_lista_int(texto):
    return [int(float(x)) for x in texto.split(",") if x.strip()]


def args_cli():
    p = argparse.ArgumentParser(description="Mede speedup sequencial vs paralelo (OpenMP).")
    p.add_argument("pasta", nargs="?", default=".", help="pasta do exercício (padrão: atual)")
    p.add_argument("-n", "--tamanhos", type=parse_lista_int, default=[10**5, 10**6, 10**7],
                   help="tamanhos de entrada separados por vírgula (aceita 1e6)")
    p.add_argument("-t", "--threads", type=parse_lista_int, default=None,
                   help="valores de OMP_NUM_THREADS (padrão: número de CPUs)")
    p.add_argument("-r", "--reps", type=int, default=3, help="repetições por medida")
    p.add_argument("-w", "--aquecimento", type=int, default=1,
                   help="execuções descartadas antes de medir (cache de disco)")
    p.add_argument("--seq", default="sequencial.c")
    p.add_argument("--par", default="paralelo.c")
    p.add_argument("--gerador", default="gerar.py",
                   help="script chamado como: python3 GERADOR N ARQUIVO_SAIDA")
    p.add_argument("--cflags", default="-O2", help="flags extras do gcc")
    p.add_argument("--libs", default="-lm")
    p.add_argument("--args", default="", help="argumentos passados aos binários ao medir")
    p.add_argument("--verificar", action="store_true",
                   help="compara a saída (stdout) de seq e par em cada tamanho")
    p.add_argument("--print-arg", default="",
                   help="argumento extra usado só na verificação (ex.: --print)")
    p.add_argument("--plot", action="store_true", help="salva gráfico em resultados/")
    p.add_argument("--saida", default="resultados",
                   help="pasta de saída do CSV/gráfico, relativa à pasta do exercício")
    p.add_argument("--regerar", action="store_true", help="ignora entradas já geradas")
    return p.parse_args()


def rodar(cmd, **kw):
    print("$", " ".join(shlex.quote(str(c)) for c in cmd))
    return subprocess.run(cmd, check=True, **kw)


def compilar(fonte, saida, openmp, a):
    cmd = ["gcc", *shlex.split(a.cflags)]
    if openmp:
        cmd.append("-fopenmp")
    cmd += [fonte, "-o", saida, *shlex.split(a.libs)]
    rodar(cmd)


def gerar_entrada(n, a, pasta_casos):
    arq = pasta_casos / f"entrada_{n}.txt"
    if arq.exists() and not a.regerar:
        return arq
    rodar([sys.executable, a.gerador, str(n), str(arq)], stdout=subprocess.DEVNULL)
    return arq


RE_TEMPO = re.compile(rb"TEMPO=([0-9.eE+-]+)")


def executar(binario, entrada, args, env, stdout=subprocess.DEVNULL):
    with open(entrada, "rb") as f:
        r = subprocess.run([f"./{binario}", *args], stdin=f, stdout=stdout,
                           stderr=subprocess.PIPE, env=env)
    if r.returncode != 0:
        raise RuntimeError(f"{binario} falhou (código {r.returncode}): {r.stderr.decode()[-500:]}")
    m = RE_TEMPO.search(r.stderr)
    if not m:
        raise RuntimeError(f"{binario} não imprimiu TEMPO=<segundos> no stderr")
    return float(m.group(1)), r


def medir(binario, entrada, a, threads=None):
    env = dict(os.environ)
    if threads is not None:
        env["OMP_NUM_THREADS"] = str(threads)
    args = shlex.split(a.args)
    for _ in range(a.aquecimento):
        executar(binario, entrada, args, env)
    return [executar(binario, entrada, args, env)[0] for _ in range(a.reps)]


def hash_saida(binario, entrada, a, threads=None):
    env = dict(os.environ)
    if threads is not None:
        env["OMP_NUM_THREADS"] = str(threads)
    args = shlex.split(a.args) + shlex.split(a.print_arg)
    _, r = executar(binario, entrada, args, env, stdout=subprocess.PIPE)
    return hashlib.sha256(r.stdout).hexdigest()


def plotar(linhas, threads, destino):
    import matplotlib
    matplotlib.use("Agg")
    import matplotlib.pyplot as plt

    cores = ["#2a78d6", "#eb6834", "#1baf7a", "#eda100",
             "#e87ba4", "#008300", "#4a3aa7", "#e34948"]
    tinta, tinta2, grade = "#1f1f1e", "#6b6a64", "#e6e5e0"
    tamanhos = sorted({l["n"] for l in linhas})

    fig, (ax_t, ax_s) = plt.subplots(1, 2, figsize=(12, 4.8))
    for ax in (ax_t, ax_s):
        ax.set_xscale("log")
        ax.grid(True, color=grade, linewidth=0.8)
        ax.set_axisbelow(True)
        for lado in ("top", "right"):
            ax.spines[lado].set_visible(False)
        for lado in ("left", "bottom"):
            ax.spines[lado].set_color(tinta2)
        ax.tick_params(colors=tinta2)
        ax.set_xlabel("tamanho da entrada (n)", color=tinta)

    seq = [statistics.median(l["seq"]) for l in linhas if l["t"] == threads[0]]
    ax_t.plot(tamanhos, seq, color=tinta2, linewidth=2, linestyle="--",
              marker="o", markersize=5, label="sequencial")
    for i, t in enumerate(threads):
        cor = cores[i % len(cores)]
        par = [statistics.median(l["par"]) for l in linhas if l["t"] == t]
        sp = [l["speedup"] for l in linhas if l["t"] == t]
        ax_t.plot(tamanhos, par, color=cor, linewidth=2, marker="o", markersize=5,
                  label=f"paralelo {t} thr")
        ax_s.plot(tamanhos, sp, color=cor, linewidth=2, marker="o", markersize=5,
                  label=f"{t} thr")
        if len(threads) <= 4:
            ax_s.annotate(f"{t} thr  {sp[-1]:.2f}x", (tamanhos[-1], sp[-1]),
                          xytext=(6, 0), textcoords="offset points",
                          va="center", fontsize=9, color=tinta)

    ax_t.set_yscale("log")
    ax_t.set_ylabel("tempo de processamento (s, mediana)", color=tinta)
    ax_t.set_title("Tempo de execução", color=tinta, loc="left")
    ax_s.axhline(1, color=tinta2, linewidth=1, linestyle=":")
    ax_s.set_ylabel("speedup (seq / par)", color=tinta)
    ax_s.set_title("Speedup por tamanho de entrada", color=tinta, loc="left")
    for ax in (ax_t, ax_s):
        ax.legend(frameon=False, labelcolor=tinta, fontsize=9)
    fig.tight_layout()
    fig.savefig(destino, dpi=150)
    print(f"Gráfico salvo em {destino}")


def main():
    a = args_cli()
    os.chdir(a.pasta)
    threads = a.threads or [os.cpu_count()]
    pasta_casos = Path("casos")
    pasta_res = Path(a.saida)
    pasta_casos.mkdir(exist_ok=True)
    pasta_res.mkdir(parents=True, exist_ok=True)

    print(f"Exercício: {Path.cwd().name}  |  n={a.tamanhos}  |  threads={threads}  |  reps={a.reps}")
    try:
        compilar(a.seq, "sequencial", False, a)
        compilar(a.par, "paralelo", True, a)
        linhas = medir_todos(a, threads, pasta_casos)
    finally:
        for binario in ("sequencial", "paralelo"):
            Path(binario).unlink(missing_ok=True)

    salvar(linhas, threads, a, pasta_res)


def medir_todos(a, threads, pasta_casos):
    linhas = []
    for n in a.tamanhos:
        entrada = gerar_entrada(n, a, pasta_casos)
        print(f"\n--- n = {n:,} ---")
        tempos_seq = medir("sequencial", entrada, a)
        med_seq = statistics.median(tempos_seq)
        print(f"  sequencial        : {med_seq:.4f} s (min {min(tempos_seq):.4f})")
        if a.verificar:
            ref = hash_saida("sequencial", entrada, a)
        for t in threads:
            tempos_par = medir("paralelo", entrada, a, t)
            med_par = statistics.median(tempos_par)
            sp = med_seq / med_par
            extra = ""
            if a.verificar:
                extra = "  saída OK" if hash_saida("paralelo", entrada, a, t) == ref else "  SAÍDA DIFERENTE!"
            print(f"  paralelo {t:>3} thr  : {med_par:.4f} s (min {min(tempos_par):.4f})"
                  f"  speedup {sp:.2f}x  eficiência {sp / t:.2f}{extra}")
            linhas.append({"n": n, "t": t, "seq": tempos_seq, "par": tempos_par, "speedup": sp})
    return linhas


def salvar(linhas, threads, a, pasta_res):
    csv_path = pasta_res / "medidas.csv"
    with open(csv_path, "w", newline="") as f:
        w = csv.writer(f)
        w.writerow(["n", "threads", "seq_mediana_s", "par_mediana_s", "speedup", "eficiencia"])
        for l in linhas:
            ms, mp = statistics.median(l["seq"]), statistics.median(l["par"])
            w.writerow([l["n"], l["t"], f"{ms:.6f}", f"{mp:.6f}",
                        f"{l['speedup']:.4f}", f"{l['speedup'] / l['t']:.4f}"])
    print(f"\nCSV salvo em {csv_path}")

    if a.plot:
        plotar(linhas, threads, pasta_res / "speedup.png")


if __name__ == "__main__":
    main()
