#!/usr/bin/env python3
#
#   exhaustive_tiling_search.py
#   ---------------------------
#   Recherche la combinaison de tailles de pavés la plus rapide
#   parmi les puissances de 2 ∈ [1, 512].
#
#   Usage :
#       python3 exhaustive_tiling_search.py 3 input.c
#       ^                  ^                ^
#       |                  |                |
#       |                  |                Chemin vers le fichier source à passer à Pluto
#       |                  |
#       |                  Profondeur d’imbrication (nb de lignes dans tile.sizes)
#       |
#       Interpréteur Python 3
#
#   Nécessite :
#     - Pluto accessible via la commande `pluto`
#     - gcc (ou votre compilateur) dans le PATH
#     - /usr/bin/time (GNU time) pour la mesure
#
import itertools
import subprocess
import sys
import os
from pathlib import Path

# ------------------ Paramètres utilisateur ------------------
if len(sys.argv) != 3:
    print("Usage : python3 exhaustive_tiling_search.py <profondeur> <source.c>")
    sys.exit(1)

DEPTH     = int(sys.argv[1])            # profondeur d’imbrication
SOURCE    = Path(sys.argv[2]).resolve() # fichier C d’origine
PLUTO_OUT = Path("output.c")         # code généré par Pluto
EXE       = Path("opti_run")                # exécutable compilé
# liste des tailles autorisées (puissances de 2 entre 1 et 512)
TILES     = [2**k for k in range(0, 10)]   # [1,2,4,…,512]
# ------------------------------------------------------------

best_time  = float("inf")
best_combo = None

def banner():
    print(f"Recherche exhaustive sur {len(TILES)}^{DEPTH} combinaisons…")
    print("------------------------------------------------------------")

def run_cmd(cmd, **kw):
    """Exécute une commande, renvoie la sortie brute."""
    return subprocess.run(cmd, check=True, **kw)

def build_tile_file(combo):
    """Écrit le fichier tile.sizes pour la combinaison courante."""
    Path("tile.sizes").write_text("\n".join(map(str, combo)) + "\n")

def call_pluto():
    """Génère PLUTO_OUT à partir du fichier SOURCE."""
    run_cmd(["polycc", "--parallel", "--tile", str(SOURCE), "-o", str(PLUTO_OUT)],
            stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, "-lm")

def compile_code():
    """Compile avec les flags Polybench standards."""
    cmd = [
        "gcc",
        "-O3",
        "-fopt-info-vec",
        "-march=native",
        "-fopenmp",
        "-I", "../../../../utilities",
        "../../../../utilities/polybench.c",
        "-DPOLYBENCH_TIME",
        "-DLARGE_DATASET",
        "-DPOLYBENCH_DUMP_ARRAYS",
        str(PLUTO_OUT),  # optimized.c
        "-o", str(EXE),
        "-lm"
        ]
    run_cmd(cmd)

def exec_and_time():
    """Exécute le programme, écrit stderr dans resultP et affiche stdout."""
    exe_path = EXE.resolve()
    print("Tentative d'exécution de :", exe_path)
    if not exe_path.exists():
        print("Erreur : le binaire n'existe pas à ce chemin :", exe_path)
        sys.exit(1)
    try:
        r = subprocess.run([str(exe_path)],
                          stdout=None,
                          stderr=subprocess.PIPE,
                          universal_newlines=True,
                          check=True)
        with open("resultP", "w") as f:
            f.write(r.stderr)
        return None
    except subprocess.CalledProcessError as e:
        print(f"Erreur lors de l'exécution : {e}")
        return None

def main():
  banner()
       # Produit cartésien des TILES répété DEPTH foi
  for combo in itertools.product(TILES, repeat=DEPTH):
    build_tile_file(combo)
    call_pluto()
    compile_code()
    exec_and_time()  # Exécute, écrit stderr dans resultP et affiche stdout
   
    sizes_str = " x ".join(map(str, combo))
    print(f"{sizes_str} : (sortie standard affichée, erreur dans resultP)")
    print("\n============================================================")
    print(f"Fin de l'exécution.")
    print("============================================================")


if __name__ == "__main__":
    main()
