#!/bin/sh
# Ti84 1.9.2 bauen (Normal- und EC-Fassung).
#
# Ablauf: Quellen in den pcgeos-Baum kopieren, Makefile
# mit mkmf neu erzeugen (seit 1.9.1 ist tlogic.goc eine
# eigene Uebersetzungseinheit neben ti84.goc), Objekte
# bauen, Stub-Referenzen in BEIDEN Objekten umbenennen
# (rename_stubs.py, sonst linkt Glue hartcodiert watcomc
# dazu und die eigene Software-Arithmetik laeuft nicht -
# der 1.6-Fehler; die double-Operationen stehen jetzt
# vor allem in tlogic.obj), linken und die Importtabelle
# pruefen (check_imports.py).
#
# Voraussetzung: pcgeos-Checkout mit OpenWatcom, wie in
# README.md beschrieben. Pfade ggf. anpassen:
#   PCGEOS=~/workspace/freegeos-build/pcgeos
#   WATCOM=~/workspace/freegeos-build/watcom
# Die qemu-Wrapper (pmake/mkmf sind i386-Programme)
# liegen hier in ~/workspace/freegeos-build/wrappers.
set -e
cd "$(dirname "$0")/.."
PCGEOS=${PCGEOS:-$HOME/workspace/freegeos-build/pcgeos}
export WATCOM=${WATCOM:-$HOME/workspace/freegeos-build/watcom}
export ROOT_DIR=$PCGEOS
export LOCAL_ROOT=$PCGEOS/Local
export PATH=$HOME/workspace/freegeos-build/wrappers:$WATCOM/binl64:$PCGEOS/bin:$PATH

APP=$PCGEOS/Local/Appl/Ti84
mkdir -p "$APP" fertig
cp Ti84/ti84.goc Ti84/ti84.gp Ti84/ticon.goh Ti84/tlogic.goc \
   Ti84/tlogic.goh Ti84/tlogo.goh Ti84/tsoft.asm \
   Ti84/tsoft.goh "$APP/"
cd "$APP"
mkmf
pmake depend
touch ti84.goc tlogic.goc tsoft.asm
pmake ti84.obj tlogic.obj tsoft.obj
python3 "$OLDPWD/tools/rename_stubs.py" ti84.obj tlogic.obj
pmake ti84.geo
touch ti84.goc tlogic.goc tsoft.asm
pmake ti84.eobj tlogic.eobj tsoft.eobj
python3 "$OLDPWD/tools/rename_stubs.py" ti84.eobj tlogic.eobj
pmake ti84ec.geo
cp ti84.geo ti84ec.geo "$OLDPWD/fertig/"
python3 "$OLDPWD/tools/check_imports.py" \
    "$OLDPWD/fertig/ti84.geo" "$OLDPWD/fertig/ti84ec.geo"
ls -l "$OLDPWD/fertig/ti84.geo" "$OLDPWD/fertig/ti84ec.geo"
