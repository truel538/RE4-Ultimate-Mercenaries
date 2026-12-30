#!/bin/bash
# Builds the release folder / Arma la carpeta que se publica:  ./armar.sh [python_incluido]
set -e; cd "$(dirname "$0")"; S="salida/RE4 Ultimate Mercenaries"; rm -rf salida; mkdir -p "$S/instalar" "$S/creador/web"
bash mod/build.sh; bash launcher/build.sh; (cd creador; node --expose-internals idioma/generar.js)
cp mod/build/X3DAudio1_7.dll "$S/instalar/"; cp "launcher/build/RE4 Ultimate Mercenaries.exe" "$S/"
cp creador/*.py "$S/creador/"; cp -r creador/web/. "$S/creador/web/"; cp -r mapas personajes "$S/"
mkdir -p "$S/creador/idioma" "$S/creador/zonas"; cp creador/idioma/__init__.py creador/idioma/en_*.txt "$S/creador/idioma/"; cp creador/zonas/*.py creador/zonas/*.json "$S/creador/zonas/"
if [ -n "$1" ]; then cp -r "$1" "$S/creador/python"; else echo "WARNING: without the bundled Python the creators will not open"; fi
for f in LEEME README; do sed 's/$/\r/' paquete/$f.txt | sed '1s/^/\xEF\xBB\xBF/' > "$S/$f.txt"; done
sed 's/$/\r/' LICENSE > "$S/LICENSE.txt"; sed 's/$/\r/' THIRD-PARTY.txt > "$S/THIRD-PARTY.txt"; echo "OK: $S"
