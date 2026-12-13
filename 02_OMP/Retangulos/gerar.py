#!/usr/bin/env python3
"""
Gera um caso de teste grande para os programas ret_perimetro/ret_area/ret_diagonal.

Formato do arquivo de saída (mesmo esperado pelo main() original):
    dim
    base[0] altura[0]
    base[1] altura[1]
    ...
"""
import random
import sys

def gerar_teste(dim, caminho_saida, seed=42):
    random.seed(seed)
    with open(caminho_saida, "w") as f:
        f.write(f"{dim}\n")
        bloco = []
        for i in range(dim):
            base = random.randint(1, 1000)
            altura = random.randint(1, 1000)
            bloco.append(f"{base} {altura}")
            if len(bloco) >= 500_000:
                f.write("\n".join(bloco) + "\n")
                bloco = []
        if bloco:
            f.write("\n".join(bloco) + "\n")

if __name__ == "__main__":
    dim = int(sys.argv[1]) if len(sys.argv) > 1 else 20_000_000
    saida = sys.argv[2] if len(sys.argv) > 2 else "teste_grande.txt"
    print(f"Gerando caso de teste com dim={dim} em '{saida}'...")
    gerar_teste(dim, saida)
    print("Concluído.")