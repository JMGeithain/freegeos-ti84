#!/bin/sh
# Ti84 1.9 bauen (Normal- und EC-Fassung).
#
# Ablauf: Quellen in den pcgeos-Baum kopieren, Objekte bauen,
# Stub-Referenzen umbenennen (rename_stubs.py, sonst linkt
# Glue hartcodiert watcomc dazu und die eigene Software-
# Arithmetik laeuft nicht - der 1.6-Fehler), linken und die
# Importtabelle pruefen (check_imports.py).
#
# Voraussetzung: pcgeos-Checkout mit OpenWatcom, wie in
# README.md beschrieben. Pfade ggf. anpassen:
#   PCGEOS=~/workspace/freegeos-build/pcgeos
#   WATCOM=~/workspace/freegeos-build/watcom
set -e
cd "$(dirname "$0")/.."
PCGEOS=${PCGEOS:-$HOME/workspace/freegeos-build/pcgeos}
export WATCOM=${WATCOM:-$HOME/workspace/freegeos-build/watcom}
export ROOT_DIR=$PCGEOS
export LOCAL_ROOT=$PCGEOS/Local
export PATH=$WATCOM/binl64:$PCGEOS/bin:$PATH

APP=$PCGEOS/Local/Appl/Ti84
mkdir -p "$APP" fertig
cp Ti84/ti84.goc Ti84/ti84.gp Ti84/ticon.goh Ti84/tlogic.goh \
   Ti84/tlogo.goh Ti84/tsoft.asm Ti84/tsoft.goh "$APP/"
cd "$APP"
touch ti84.goc tsoft.asm
pmake ti84.obj tsoft.obj
python3 "$OLDPWD/tools/rename_stubs.py" ti84.obj
pmake ti84.geo
touch ti84.goc tsoft.asm
pmake ti84.eobj tsoft.eobj
python3 "$OLDPWD/tools/rename_stubs.py" ti84.eobj
pmake ti84ec.geo
cp ti84.geo ti84ec.geo "$OLDPWD/fertig/"
python3 "$OLDPWD/tools/check_imports.py" \
    "$OLDPWD/fertig/ti84.geo" "$OLDPWD/fertig/ti84ec.geo"
ls -l "$OLDPWD/fertig/ti84.geo" "$OLDPWD/fertig/ti84ec.geo"
