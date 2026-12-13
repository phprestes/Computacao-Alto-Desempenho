# Uso: make EX=Retangulos   (detalhes em MEDIR.md)
EX      ?=
N       ?= 1e5,1e6,1e7
T       ?= 1,2,4,8,16
R       ?= 5
OUT     ?= resultados
EXTRA   ?=
PYTHON  ?= python3
CFLAGS  ?= -O3
# fixa uma thread por núcleo físico antes de usar SMT
export OMP_PROC_BIND ?= close
export OMP_PLACES ?= cores

.PHONY: medir verificar limpar

medir:
	@test -n "$(EX)" || { echo "Informe a pasta: make EX=<pasta>"; exit 1; }
	$(PYTHON) medir.py $(EX) -n $(N) -t $(T) -r $(R) --plot --saida $(OUT) --cflags="$(CFLAGS)" $(EXTRA)

verificar:
	@test -n "$(EX)" || { echo "Informe a pasta: make verificar EX=<pasta>"; exit 1; }
	$(PYTHON) medir.py $(EX) -n $(N) -t $(T) -r 1 --verificar --print-arg=--print --saida $(OUT) --cflags="$(CFLAGS)" $(EXTRA)

limpar:
	@test -n "$(EX)" || { echo "Informe a pasta: make limpar EX=<pasta>"; exit 1; }
	rm -f $(EX)/sequencial $(EX)/paralelo
