#!/bin/bash
# Construit et lance tous les tests de regles/, en Debug puis en Release.
# Code de sortie : 0 si tout passe, 1 sinon.

cd "$(dirname "$0")/.."
echec=0

for cfg in Debug Release; do
    echo "=== $cfg ==="
    journal="${TMPDIR:-/tmp}/foot_build_$cfg.log"
    if ! jenga build --config "$cfg" --target TestRegles > "$journal" 2>&1; then
        echo "ECHEC de la construction en $cfg :"
        cat "$journal"
        exit 1
    fi
    "./Build/Bin/$cfg-Windows/TestRegles/TestRegles.exe"
    code=$?
    if [ $code -eq 0 ]; then
        echo "OK : tous les tests passent en $cfg"
    else
        echo "ECHEC : $code verification(s) en echec en $cfg"
        echec=1
    fi
done

exit $echec
